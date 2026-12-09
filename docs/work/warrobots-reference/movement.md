# Movement / feet / turret / camera / aim — nghiên cứu tham chiếu

Ngày truy cập: **2026-12-07**. Phạm vi: nghiên cứu và đối chiếu source, không triển khai tiếp công việc movement bị gián đoạn ở phiên khác. Chưa chạy gameplay hay xem được frame video, nên chưa xác nhận cảm giác giống War Robots.

## Nguồn và điều đã xác minh

| Nguồn | Ngày / phiên bản | Bằng chứng dùng được và giới hạn |
|---|---|---|
| [Controls](https://warrobots.com/news/152-controls) | Trang ghi 01.01.2017, lịch sử | Joystick trái di chuyển, vuốt ngang xoay cockpit/hướng bắn; bảng bắn bên phải có từng phần cho từng vũ khí và nút trung tâm bắn tất cả. Có nút khóa/chuyển mục tiêu tùy cài đặt. Không lấy danh sách robot nhảy hay cooldown trong bài này làm thông số hiện hành. |
| [9.9.9 update notes](https://warrobots.com/news/376-war-robots-999-update-notes) | 27.02.2024, 9.9.9 | Ưu tiên auto aim gồm vị trí so với tâm ngắm, khoảng cách, máu, cover, mục tiêu đã bị tấn công; lựa chọn thủ công có thứ tự gần/xa hoặc máu thấp/cao. Đây là hành vi có tài liệu, chưa biết hệ số hay ngưỡng hiện tại. |
| [Recap: Useful settings](https://warrobots.com/news/403-recap-recent-changes) | Trang ghi 10.01.2017 nhưng nội dung có hệ thống mới; ngày sửa không rõ | Nội dung đang phục vụ xác nhận manual/automatic aim, nút chọn mục tiêu trong FOV, advanced preferences; cho phép di chuyển và đổi kích thước điều khiển combat UI. Không diễn giải ngày trang thành năm ra mắt các tính năng. |
| [How to create a fair auto-aiming system](https://www.gamedeveloper.com/design/how-to-create-a-fair-auto-aiming-system-in-a-robot-shooter-) | 10.12.2024, Kirill Sharikov tự giới thiệu là programmer War Robots | Bài kỹ thuật của người phát triển trên trang bên ngoài: chọn cả robot, turret chỉnh góc để bám; hệ utility kết hợp khoảng cách/tâm ngắm/HP/cover/lịch sử bắn và giữ mục tiêu khi đang bắn. Mô tả năm vùng màn hình là hệ cũ trong bài, không nên sao chép như thuật toán mới. Không có bộ hệ số production đủ để tái tạo chính xác. |
| [Official update overview](https://www.youtube.com/watch?v=1tn2OkyxBRA) | Metadata tìm kiếm ghi 27.02.2024, kênh War Robots [WR]; chapter 02:45 Advanced targeting settings | Chỉ xác minh metadata/chapter từ kết quả tìm kiếm. Mở video thất bại; **không quan sát frame tại 02:45**, không suy ra chuyển động hay thông số camera. Đây là điểm bắt đầu cho lượt xem thủ công sau. |

Nguồn robot `https://warrobots.com/en/robots/111` có search snippet về Ravager nhưng mở trực tiếp chuyển về homepage; không dùng snippet đó làm bằng chứng định lượng movement. Chưa tìm được tài liệu chính thức đủ để xác định stride, foot planting, tốc độ xoay thân/turret, acceleration/braking, FOV, boom length, camera damping, dead zone hay độ nhạy. Các thông số này phải được đo theo robot/build/device cụ thể.

## Hiện trạng source và gap

Các đường dẫn dưới đây tính từ `/home/hiepcao/IronDawn/`, line được đọc trong lượt này; thay đổi ở phiên khác có thể làm line dịch chuyển.

| Hạng mục | Bằng chứng code | Kết luận có giới hạn |
|---|---|---|
| Locomotion | `Source/IronDawn/IDRobot.cpp:30` đặt MaxWalkSpeed 650; `:125` bảng stats có nhiều speed; `:329` cập nhật speed theo loadout ×1.05, root=0, slow ×0.55; `:544` input dựa trên control yaw | Có nền CharacterMovement và speed/status riêng. Không có cơ sở nói các số này là số WR. Không thấy thiết lập acceleration/braking riêng trong file được đọc; engine/config/Blueprint runtime chưa xác minh. |
| Hull / turret | `IDRobot.cpp:31` orient-to-movement=false, `:32` controller yaw=true; `:43` Weapon gắn Root; `:550` forward/right tính theo control yaw | Actor cùng hướng control yaw; chưa có logic C++ tách yaw thân dưới và turret hoặc rate limit độc lập ở code đã xem. Quay camera khi giữ joystick có thể đổi hướng chạy theo basis hiện tại; cần đo runtime trước khi kết luận sai so với WR. |
| Chân / visual | `IDRobot.cpp:97` foot primitive; `:195` ApplyImportedAppearance fit static/skeletal mesh; `:214` đặt rotation/scale/location; `:544` Tick không cập nhật bước chân | Code đang khảo sát không điều khiển gait/IK/foot contact. Có skeletal mesh không chứng minh animation hoạt động; chưa kiểm tra Anim Blueprint/assets. Không kết luận asset nào hoàn toàn không có animation. |
| Camera | `IDRobot.cpp:33`–`:39`: spring arm 700 cm, offset (0,100,180), dùng control rotation | Có camera đuổi sau. Chưa có bằng chứng runtime về FOV, va chạm boom, lag, clip hình, pitch limits, cảm giác rung. Không gán thông số WR dựa trên hình preview. |
| Aim / muzzle | `IDRobot.cpp:402` lấy view point; `:414` camera trace; `:424` guided chọn dot lớn nhất trên .965 với range/team/alive/LOS; `:443` trace từ muzzle | Có hiệu chỉnh điểm bắn từ camera sang muzzle và lock riêng guided. Chưa thấy target selection dùng chung/manual cycle/persistent selection/advanced priorities như nguồn 9.9.9. Guided homing target không tương đương auto aim của mọi loại súng. |
| Touch / PC | `Source/IronDawn/IDHUD.cpp:18` scale từ 1280×720; `:24` quét 10 touch; `:27` joystick vùng cố định; `:29` swipe ×.15; `:33` stop khi thả; `IDRobot.cpp:231` normalize vector, `:596` bind axis/action | Có prototype touch/mouse. Chưa thấy chỉnh layout/sensitivity trong đoạn combat input, touch ownership theo finger-role hoặc dead zone riêng; phải thử đa chạm, aspect ratio, frame rate trước khi kết luận lỗi. |

## Checklist đo có thể lặp lại

Đây là **quy trình đề xuất**, chưa có kết quả đo. Dùng một robot đi bộ phổ thông trước; không dùng dash/fly để suy ra gait chung. Lặp từng ca ít nhất 5 lần; ghi median và min/max, không chọn một clip đẹp làm chuẩn.

1. **Khóa điều kiện:** ghi phiên bản client WR và IronDawn build, robot/level/loadout/pilot/module/buff, mode/map, thiết bị/OS, độ phân giải/aspect, FPS thực đo, độ nhạy, ưu tiên aim, latency. Tách lần thử có buff/status và lần cơ bản. Video có input overlay hoặc quay tay/controller giúp xác định thời điểm input; video quảng bá dựng cắt không đủ cho input latency.
2. **Start/stop và hướng:** cùng mặt phẳng, giữ full joystick tiến/lùi/ngang/chéo rồi thả và đảo hướng; đo input→dịch chuyển đầu tiên, thời gian đạt tốc độ ổn định, quãng dừng, thời gian đảo hướng, tốc độ chéo so với tiến. Dùng landmark/cự ly HUD nếu tin cậy; nếu không có scale chỉ báo px/frame và điều kiện camera, không gọi là m/s.
3. **Hull/turret/camera:** đứng yên vuốt cùng quãng màn hình; rồi giữ tiến và vuốt; quay chậm/quay nhanh, 90°/180°, ngắm vượt vai, sát tường và mép dốc. Ghi riêng yaw hướng chân, thân trên, hướng súng, hướng camera và hướng vận tốc; góc từ ảnh chỉ là ước lượng nếu không có world telemetry. Không coi một góc 2D là world yaw chính xác.
4. **Feet:** clip idle→walk→stop, đi chéo/lùi, xoay tại chỗ, dốc/bậc và landing; đánh dấu pha chân trái/phải, thời gian stance/swing, độ trượt chân tương đối landmark trong pha chống, penetration/toe clipping, body bob/pitch. WR và IronDawn cần cùng loại góc quay; model tĩnh không thể đạt gait bằng cách chỉ đổi speed.
5. **Aim:** bố trí hai mục tiêu đổi chỗ; thay từng yếu tố một (gần tâm/gần người chơi/HP/cover/đã bị bắn). Thử default, từng advanced toggle, manual cycle; target chết/rời FOV/ẩn sau cover, mục tiêu ngang qua tâm khi đang bắn, tách LOS camera và muzzle cạnh góc tường. Log selected target ID, muzzle LOS, actual hit ID riêng; chọn target và gây damage là hai việc khác nhau.
6. **Touch/camera feel:** thử giữ move+swipe+fire, thả từng ngón, ngón trượt vào vùng nút, pause/resume, chuyển UI, display notch và aspect khác; so sánh cùng quãng vuốt ở các FPS mục tiêu. Ghi input event time, presented frame time nếu đo được; không dùng số Tick thay cho độ trễ hiển thị.
7. **Multiplayer:** lặp stop/reverse/turret/aim ở authority, owning client và remote client; ghi ping/loss điều kiện mô phỏng, correction/snap và quan sát bước chân. Chỉ sau khi offline ổn mới phân biệt sai controller với network smoothing.

Mẫu dữ liệu cho mỗi ca: `case_id, source_url_or_build, version, robot_loadout, device, fps, latency, settings, trial, input_time, observed_time, metric, unit, value, uncertainty, clip_path, frame_start_end, reviewer`. Để trống số chưa đo; kèm timestamp thực sau khi xem clip. Không điền frame/timestamp giả từ chapter metadata.

## Các lát triển khai và tiêu chí nghiệm thu đề xuất

| Ưu tiên | Phạm vi đề xuất cho lượt triển khai sau | Nghiệm thu |
|---|---|---|
| P0 | Chốt baseline một robot + ghi capture/telemetry, tái hiện input/camera hiện tại trước khi thay logic | Có clip và bảng đo WR/IronDawn cho start-stop, strafe+aim, multi-touch; ghi rõ phần thiếu. Chưa có số đo thì trạng thái parity là **chưa xác nhận**. |
| P1 | Tách hướng thân dưới/thân trên khi baseline chứng minh cần; chỉnh tốc độ/acceleration theo profile robot, giữ contract status; thống nhất selection/aim/muzzle với lane gameplay | Test hold-move+rotate và reverse tái lập được; không xuyên cover từ muzzle; manual cycle và ưu tiên trả đúng mục tiêu trong fixture cố định. Nghiệm thu độ giống theo interval baseline có sai số, không tự ấn định dung sai WR. |
| P1 | Gait/foot placement trên rig được phép dùng; touch ownership, dead zone/sensitivity/layout theo kết quả đo | Clip stance không trượt thấy rõ ở góc kiểm tra đã chốt, stop không chân chạy tiếp vô hạn, terrain không xuyên chân rõ; move+look+fire độc lập khi giữ/thả từng ngón. Đây là tiêu chí chất lượng nội bộ, không phải số do WR công bố. |
| P2 | Camera damping/collision, body response, từng chassis đặc biệt và network smoothing | So sánh clip khớp điều kiện; không camera xuyên tường, không tự rung hoặc đổi target do xoay visual. Client từ xa không snap/đảo pha chân ngoài budget đã đo và chốt cho thiết bị mục tiêu. |

Không nên dùng một tốc độ xoay/gait/camera chung rồi tuyên bố bao phủ toàn bộ robot. Đồng thời không cần xây hệ thống phức tạp trước khi đo một trường hợp đại diện.

## Kiểm tra thực hiện và blocker

- Đã đọc handoff; dùng tìm kiếm source có chọn lọc trong IDRobot, IDHUD, IDController; mở các nguồn web nêu trên. Không có `graphify-out/graph.json`, nên dùng tra cứu trực tiếp theo fast path của skill, không tạo graph.
- `pwd` xác nhận `/home/hiepcao/IronDawn`. `git status --short` và `git branch --show-current` đều báo không phải git repository; không có diff/branch tin cậy để xác nhận lịch sử thay đổi. Tìm tên IDPlayerController ban đầu không tồn tại, sau đó xác định đúng IDController; không ảnh hưởng kết luận.
- **Chỉ tạo** `/home/hiepcao/IronDawn/docs/work/warrobots-reference/movement.md`. Không sửa C++/config/assets, không build/test/editor, không khôi phục hay ghi đè implementation movement ở phiên khác, không commit/push.
- Chưa có runtime/capture WR hay IronDawn, chưa kiểm tra Blueprint animation và input trên thiết bị; YouTube mở thất bại. Các acceptance check ở trên là công việc còn phải chạy, không phải kết quả đạt.
