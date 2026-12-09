# IronDawn — Mech Animation Feel Spec (procedural baseline)

Phạm vi: thông số cảm giác chung cho mech nặng, chân bám đất và thân trên xoay độc lập. Đây là baseline nội bộ, không sao chép clip hay thông số của game cụ thể. Phòng Gameplay C++ triển khai; tài liệu này không thay đổi API hay C++.

## 1. Hiện trạng theo lớp chuyển động

| Lớp | Hiện trạng đã đọc | Điểm neo source | Khoảng trống cần triển khai |
|---|---|---|---|
| Bước chân/IK | Có hai chân, FABRIK 16 vòng; luân phiên một chân swing; raycast sàn và xoay đế theo normal | `Source/IronDawn/IDWalkingMesh.cpp:90-125 (SolveLeg), 127-220 (UpdateWalking), 53-75 (GroundedHome)` | Chưa phát footfall event; swing đang nâng 18 cm, swing duration động 0.10–0.32 s; body lift chỉ −3 cm |
| Chân bám stance | Có giữ `Feet[Side].Position` và solve theo target | `IDWalkingMesh.cpp:127-220` | Chưa có telemetry/độ trượt nghiệm thu; cần giữ target đứng yên trong stance |
| Pelvis/body | Có xoay pelvis theo `LegYaw`, lift nội suy | `IDWalkingMesh.cpp:201-212` | Chưa có bob theo footfall, sway, lean gia tốc/phanh |
| Hull yaw | Có tốc độ theo hạng, actor quay theo `HullYaw` | `IDRobot.cpp:761-769`; `GetStats` `:140-149` | Chưa có overshoot dừng hay phản hồi thân |
| Turret/torso yaw | Hardpoint quay theo `TurretRelativeYaw`, giới hạn theo stats | `IDRobot.cpp:770-772` | Chưa có bone/component torso twist có trễ lò xo |
| Camera bob | Sin/cos cố định: pha 9 rad/s khi đi, 2 rad/s idle; biên độ 1.5/1.2 cm; shake bắn/trúng | `IDRobot.cpp:778-780` | Thay bob bước cố định bằng footfall impulse; giữ ShotShake/HitShake làm lớp ưu tiên thấp hơn |
| Combat/death | Có timer shot/hit shake; health/death state và collision xử lý ở damage/death path | `IDRobot.cpp:547-554` (FireWeapon), `:657-665` (OnRep_Health), `:668-698` (TakeDamage), `:773-780` (shake) | Chưa có recoil/flinch/collapse animation contract |

## 2. Mô hình nhịp bước theo hạng

Đơn vị là cm và giây. `speed` lấy trực tiếp từ `AIDRobot::GetStats(LoadoutIndex).Speed`: Light index 1 = 800, Medium default = 650, Heavy index 2 = 430, Titan index 3 = 330 cm/s. Ở runtime dùng vận tốc phẳng thực đo `v = GetVelocity().Size2D()` sau gia tốc, build multiplier và slow. Bảng dưới là chạy đều tại speed gốc; không dùng speed tối đa thay cho vận tốc thực.

Cadence ở đây là **số lần footfall của cả hai chân mỗi giây** (alternating footfalls). Vì vậy khoảng thời gian giữa hai footfall liên tiếp là `1/cadence`, còn chu kỳ lặp lại của một chân là `T_leg = 2/cadence`. Chọn sải mỗi footfall `S = 300/320/300/285 cm` theo Light/Medium/Heavy/Titan, rồi dùng `cadence = v/S` và `stride = S`; không dùng công thức tỉ lệ thuận chung `stride = k*speed`, vì công thức đó triệt tiêu khác biệt hạng cân.

| Hạng | Index | Speed gốc | Cadence (Hz) | Stride = speed/cadence | `T_leg = 2/cadence` | Swing duration | Stance ratio = 1 − swing/`T_leg` | Đỉnh nâng chân |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Light | 1 | 800 | 2.67 | 300 cm | 0.75 s | 0.18 s | 0.76 | 12 cm |
| Medium | 0/default | 650 | 2.03 | 320 cm | 0.98 s | 0.22 s | 0.78 | 15 cm |
| Heavy | 2 | 430 | 1.43 | 300 cm | 1.40 s | 0.28 s | 0.80 | 18 cm |
| Titan | 3 | 330 | 1.16 | 285 cm | 1.73 s | 0.32 s | 0.81 | 22 cm |

Các số cadence là baseline chủ ý: mỗi hạng nặng hơn có ít footfall hơn; stride vẫn nằm trong khoảng 285–320 cm để chân không phải chạy quá ngắn. Ví dụ Heavy: `430/300 = 1.4333 Hz`, `T_leg = 600/430 = 1.3953 s`, stance `1.40−0.28 = 1.12 s`, ratio `1.12/1.40 = 0.80`. Bảng làm tròn cadence/chu kỳ/ratio đến hai chữ số; tính runtime từ S nguyên, không dùng số cadence đã làm tròn để tính ngược. Stride ở đây là quãng thân đi giữa hai footfall khác chân, không phải độ dịch chuyển một đế chân trong swing (quãng tiến cùng chân qua một chu kỳ là `2*S`). Đây là mục tiêu cần kiểm tra reach thực của rig; nếu không đạt reach, giảm speed hoặc duyệt lại cặp S/cadence, không âm thầm clamp S rồi tuyên bố đạt cadence. Swing phải nằm trong clamp solver hiện tại 0.10–0.32 s; khi v thay đổi, giữ swing theo hạng và tính lại `T_leg = 2*S/v`, stance `T_leg−swing`, ratio `1−swing/T_leg`; cần `swing ≤ 1/cadence` để không có hai chân swing cùng lúc. Ở speed cao vi phạm điều kiện này, giảm swing trong clamp hoặc báo profile không khả thi. Bắt đầu swing trước contact dự kiến đúng swing duration, giữ chân trong world space suốt phần stance; scheduler không được lập tức swing chân kia ngay sau contact mà bỏ thời gian double support. Ở speed dưới 5 cm/s, không tạo bước mới; chỉ cho recovery step tối đa 0.8 Hz khi sai lệch home ≥12 cm, rồi giữ chân.

## 3. Các lớp thân

| Lớp | Công thức/tham số baseline | Light / Medium / Heavy / Titan | Chỗ gắn |
|---|---|---|---|
| Pelvis bob | Mỗi footfall tạo impulse `A*sin(pi*t)` trong 0.18 s; cộng dồn tối đa 1 impulse support | A = 1.5 / 2.0 / 2.8 / 3.5 cm, đỉnh trùng contact; body lift hiện tại −3 cm là giới hạn cũ cần thay | `UIDWalkingMesh::UpdateWalking`, pelvis bone `B`; event từ bước dùng cùng timestamp |
| Lateral sway | `sway = sin(2π*cadence*t + phase)*A`, giảm 50% khi đứng | A = 0.8 / 1.0 / 1.3 / 1.6 cm | pelvis `B` translation Y; hoặc component visual trước solve |
| Lean gia tốc/phanh | `lean_deg = clamp(atan2(accel, 980)*K, ±max)`; lọc tau 0.10/0.14/0.18/0.22 s | K = 0.55/0.50/0.45/0.40; max = 5/4/3.5/3°; phanh dùng accel âm | `AIDRobot::Tick` lấy velocity delta; áp hull/pelvis rotation |
| Overshoot dừng | Khi speed < 5, spring critically damped tới 0: `x''+2ωx'+ω²x=0`; biên 20% lean cuối, settle ≤0.28/0.34/0.40/0.46 s | ω tương ứng 18/16/14/12 rad/s | cùng lớp lean, trạng thái dừng trong `Tick` |
| Torso twist theo turret | Target = `TurretRelativeYaw`; critically damped spring `ω=14/12/10/8 rad/s`, damping ζ=1; giới hạn 18/16/13/10°; trễ 90/110/140/180 ms (10–90% step) | Light / Medium / Heavy / Titan theo thứ tự | Hardpoint/torso component hoặc head/spine bone; cập nhật sau hull yaw, trước weapon mount trong `AIDRobot::Tick` |
| Idle micro-motion | Hai sin không đồng pha: yaw ±0.35/0.28/0.20/0.14°, pitch ±0.25/0.20/0.15/0.10°, 0.17/0.14/0.11/0.08 Hz; tắt khi dead | Biên độ giảm theo khối lượng | torso/head visual, không cộng vào gameplay yaw |

Các lớp cộng theo thứ tự: IK/pelvis → sway/lean → torso spring → weapon mount → camera. Giới hạn tổng translation visual ±6 cm để tránh phá stance.

## 4. Footfall event và người dùng

Định nghĩa event `Footfall(side, location, normal, weightClass, speed, timestamp)`. `side` là L/R; `location` là contact world position; `normal` là raycast `Hit.ImpactNormal`; `weightClass` là Light/Medium/Heavy/Titan từ `LoadoutIndex`; `speed` là velocity 2D tại contact. Phát đúng một lần khi `Foot.bSwing` chuyển true→false trong `UIDWalkingMesh::UpdateWalking` (ngay cạnh nhánh `if (T >= 1.f)`). Event nên là delegate/component callback để gameplay và camera dùng chung.

- Camera: chỉ local player; impulse spring arm theo khoảng cách `d`: `I = A_class * clamp(1 - d/1800, 0, 1)` với A = 0.8/1.0/1.3/1.6 cm, decay 0.16/0.19/0.23/0.28 s. Bỏ `StepPhase` bob cố định 9 rad/s; giữ ShotShake/HitShake cộng sau impulse.
- Bụi: spawn `SM_FX_SmokePuff` + `M_FX_Smoke` trong `/Game/CombatFX` nếu asset tồn tại theo tài liệu combat-fx-assets; scale 0.6/0.8/1.0/1.3, lifetime 0.35/0.45/0.55/0.65 s, align theo normal.
- Âm: phát asset `SFX_Step_*` do codex-9 tạo trong `Scripts/MechAnim`; volume 0.55/0.70/0.85/1.0, pitch 1.08/1.0/0.92/0.84, spatial attenuation theo location.

## 5. Phản ứng combat

Ưu tiên cao đến thấp: death collapse > flinch > recoil > locomotion micro-motion > idle. Recoil theo family: ballistic `pitch +2.5°/1.8°/1.2°/0.8°`, energy `yaw ±1.2°/0.9°/0.7°/0.5°`, explosive `pitch +4/3/2/1.5°`; impulse settle 0.12/0.15/0.19/0.24 s. Flinch khi trúng: hướng hit chiếu lên local XY, roll/pitch ±2/2.5/3/3.5°, scale theo damage/max health clamp 0.5–1.0, cooldown 0.10 s để không rung liên tục; ưu tiên trên recoil nhưng không đổi gameplay yaw. Death: khi health→0 khóa input, tắt collision theo death path hiện có, sequence 0.20 s brace/khuỵu, 0.55/0.70/0.90/1.10 s đổ theo hướng vận tốc cuối, rồi giữ wreck pose; không tiếp tục footfall/camera bob.

## 6. Backlog cho Phòng 1 (Gameplay)

| Ưu tiên | Việc và file/hàm thật | Tiêu chí nghiệm thu đo được | Automation gợi ý |
|---|---|---|---|
| P0 | Thêm `Footfall` delegate và phát trong `Source/IronDawn/IDWalkingMesh.cpp::UpdateWalking`; bỏ camera bob `StepPhase` trong `Source/IronDawn/IDRobot.cpp::Tick` và consume event local | Mỗi contact đúng 1 event; bob peak trùng contact ±1 frame ở 30/60 FPS; camera impulse không phát trên remote | Functional test tick component với fake grounded velocity, đếm event L/R và timestamp |
| P0 | Đưa stride/swing/stance/lift theo `AIDRobot::GetStats` vào `UIDWalkingMesh::UpdateWalking` | Sai số swing duration ±0.01 s; chân đứng trượt ≤1 cm trong 0.5 s stance trên mặt phẳng; cadence sai ≤5% | `FIDWalkingIntegrationTest` mô phỏng chạy đều 20 s sau warm-up ở 30/60 FPS, đo foot world position |
| P1 | Pelvis bob/sway/lean và spring torso trong `IDWalkingMesh.cpp` + `AIDRobot::Tick` | bob/footfall ±1 frame; lean settle trong bảng overshoot; torso trễ Light ≤90 ms, Medium ≤110 ms, Heavy ≤140 ms, Titan ≤180 ms | Automation ghi transform bone/component mỗi frame, kiểm tra step response và giới hạn biên độ |
| P1 | Combat recoil/flinch state trong `IDRobot.cpp`/visual component, chặn khi death | Recoil settle ≤ class budget; flinch hướng đúng ±15°; death không có event sau health=0 | Test damage/fire fixture kiểm tra thứ tự state và không gọi footfall khi dead |
| P2 | Bụi/âm theo event, asset lookup và attenuation | Mỗi event tối đa 1 FX + 1 audio; scale/pitch đúng bảng ±0.01; không spawn khi dedicated server | Mock event consumer đếm spawn/play, test missing asset không crash |
| P2 | Capture/debug telemetry cho cadence, stance drift, torso delay | CSV có speed/stride/event frame/foot error; replay 30/60 FPS cho kết quả trong tolerance | Automation replay cùng input seed, so sánh metrics |

## 7. Checklist so sánh bằng mắt nội bộ

Quay cùng robot ở Light/Medium/Heavy/Titan, cùng map phẳng và một dốc thấp; camera third-person sau vai ở 70° yaw và camera ngang chân ở 20° pitch. Mỗi clip 8–10 s: idle, tăng tốc, chạy đều, strafe, lùi, quay tại chỗ, phanh gấp, bắn khi đi, trúng từ trước/trái/phải, chết và giữ wreck. Overlay marker footfall, frame counter 30/60 FPS và đường trace stance; xem riêng clip local player và remote. Người duyệt trả lời: gót có đứng yên không, pelvis có rơi vào contact không, turret có dẫn/đuổi thân hợp lý không, phanh có khối lượng không, recoil có che bước không, death có dừng mọi loop không. Mục tiêu là nhất quán nội bộ giữa hạng cân, không phải giống hệt game X.
