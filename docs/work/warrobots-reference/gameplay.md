# Gameplay — tham chiếu War Robots và khoảng cách IronDawn

Ngày truy cập: **07/12/2026**. Phạm vi: combat/targeting/damage/shield/status, ability/Titan, loadout/support/progression. Đây là nghiên cứu và tiêu chí triển khai đề xuất, chưa sửa gameplay hay xác nhận cảm giác chơi bằng video/chơi trực tiếp.

## 1. Mốc phiên bản và độ chắc chắn

- **Nguồn mới nhất đọc được trong lượt này:** [12.6 Update Notes](https://warrobots.com/news/1007-war-robots-12-6-update-notes), thân trang ghi **02/12/2026**. Công cụ ban đầu trả Internal Error, sau retry đã trả toàn bộ trang 234 dòng; một lần mở tiếp lại lỗi. Trang ghi event bắt đầu **08/12**, tức sau ngày truy cập. Đây là chứng cứ bản ghi chú đã xuất bản, **không chứng minh mọi nền tảng đã rollout/live**. Không dùng snippet đơn lẻ làm bằng chứng thông số.
- [12.5 Update Notes](https://warrobots.com/news/1002-war-robots-12-5-update-notes) mở được, ghi **26/10/2026**; chính trang lưu ý thông số có thể đổi và live game được ưu tiên khi mâu thuẫn.
- [9.9.9](https://warrobots.com/news/376-war-robots-999-update-notes), **27/02/2024**, hữu ích cho nguyên lý targeting; là tài liệu lịch sử, chưa kiểm chứng từng tùy chọn còn nguyên trên client 12.6.
- Trang library [Crisis](https://warrobots.com/base/robots/crisis) đọc được ngày truy cập, không có ngày cập nhật riêng. Có giá trị mô tả cơ chế, không bảo đảm thông số patch.
- [Specializations](https://warrobots.com/news/388-specializations), **22/10/2024**, mô tả chuyển đổi từ 10.5.2. Tránh thiết kế theo hệ passive modules cũ mà bỏ qua cây specialization.
- **Không dùng** ngày hiển thị bất thường của rolling recap `/news/403-recap-recent-changes` để kết luận độ mới. Chưa đo live các hệ số charge, DPS, lock time hoặc immunity.

## 2. Những cơ chế đã có nguồn, và phần chưa biết

### Targeting và trạng thái phòng thủ

9.9.9 công bố ưu tiên auto-target có xét độ gần tâm ngắm, khoảng cách, durability, khả năng bắn trực tiếp và lịch sử vừa tấn công; manual selection có thứ tự theo khoảng cách hoặc durability. Đây là cơ sở làm **giữ/chuyển mục tiêu có chủ đích**, không chỉ raycast theo camera. Không suy ra trọng số, ngưỡng hysteresis hay lock time từ bài này. [Nguồn chính thức 9.9.9](https://warrobots.com/news/376-war-robots-999-update-notes).

Crisis minh họa **Stealth ngăn khóa mục tiêu nhưng không vô hiệu đạn lạc**. Shieldbreaker xuyên khiên năng lượng mà giữ nguyên dung lượng khiên. Cùng trang ghi Crisis có **4 hardpoint Heavy**: kích thước/đếm slot gắn với chassis, không phải mọi robot nhận một khẩu bất kỳ. [Library chính thức Crisis](https://warrobots.com/base/robots/crisis).

Phân loại Ancile/Aegis/Absorber và khiên vật lý cần rule riêng. [Wiki Energy shields](https://warrobots.fandom.com/wiki/Energy_shields) mô tả Ancile chọn lọc loại đạn, Aegis có capacity, Absorber theo thời gian/hấp thụ. **Nguồn phụ, chưa đủ chốt mọi ngoại lệ.** Chứng cứ chính thức mới hơn: Nekton dùng Absorber đổi damage nhận thành thời gian ability; không thể thay bằng thanh shield trừ số đơn thuần. [12.5](https://warrobots.com/news/1002-war-robots-12-5-update-notes).

### Weapon cycle, damage và status

12.5 mô tả Mesmer **nạp liên tục**, beam áp dụng BLAST; Loki có mode bật/tắt vũ khí/Stealth. Đây là hai loại state machine khác với magazine-empty → reload đồng loạt. Không đồng nhất BLAST với explosion ngay mỗi phát. [12.5 chính thức](https://warrobots.com/news/1002-war-robots-12-5-update-notes).

Có ít nhất hai phần durability cần phân biệt: current/green và structural/grey. Một số support sửa cả grey, một số mitigation ảnh hưởng grey. Specializations có module liên quan defense mitigation, grey-damage reduction và anticontrol; không thể suy ra công thức thống nhất damage reduction chỉ từ tên module. [Specializations chính thức](https://warrobots.com/news/388-specializations).

Accumulation, active effect và immunity là ba trạng thái riêng. Q&A drone lịch sử xác nhận Freeze có miễn nhiễm sau khi hết hiệu lực; hệ chip cũ trong bài **không dùng làm thiết kế drone hiện hành**. [Drones Q&A](https://warrobots.com/news/322). Wiki tổng quát còn ghi Freeze không miễn nhiễm, trong khi trang immunity và Q&A nói có: **mâu thuẫn nguồn**, chưa chốt duration/stack live. [Weapon Mechanics](https://warrobots.fandom.com/wiki/War_Robots_Wiki:Weapon_Mechanics), [Immunity](https://warrobots.fandom.com/wiki/Effect:_Immunity_to_Negative_Effect). EMP được mô tả ngăn ability chủ động và active module, duration phụ thuộc nguồn; không có nghĩa tất cả EMP chặn mọi hành động. [Wiki EMP](https://warrobots.fandom.com/wiki/Effect:_EMP).

### Ability, Titan, support và build

12.6 mô tả Astra dash xuyên robot, khóa primary weapons trong dash; Ophan có flight và tăng Aegis regeneration. Chỉ riêng hai ví dụ đã yêu cầu ability có pha activation/active/end, quyền bắn và trạng thái phòng thủ, vượt xa một nút heal/dash tức thời. [12.6 chính thức](https://warrobots.com/news/1007-war-robots-12-6-update-notes).

Titan được giới thiệu như **deployment riêng một lần/trận**, có Alpha/Beta và nâng cấp Hull/Engine/Core; bài **5.6 ngày 22/11/2019** là mốc lịch sử, không dùng account-level unlock hay chi phí trong đó như thông số hiện hành. Chưa xác nhận công thức charge live 12.6. [5.6 chính thức](https://warrobots.com/news/305-war-robots-56-update-notes).

Orbital support không chỉ damage: Avalon cleanse và sửa durability/grey; Roswell thay đổi vị trí/độ cao và hỗ trợ tấn công. [Avalon, 9.9.9](https://warrobots.com/news/376-war-robots-999-update-notes), [Roswell, 12.5](https://warrobots.com/news/1002-war-robots-12-5-update-notes). Specializations, pilot và drone là các lớp build có tương tác; không lấy “Overdrive” catalog tự thiết kế của IronDawn làm tương đương module WR cùng từ. [Specializations](https://warrobots.com/news/388-specializations), [Crisis library](https://warrobots.com/base/robots/crisis).

## 3. Đối chiếu source hiện tại

Dòng dưới đây là snapshot nghiên cứu; workspace đang có các lane khác chỉnh sửa nên line có thể dịch. Các điểm “thiếu” là khoảng cách với tham chiếu, không tự cấp quyền triển khai.

| Mảng | Bằng chứng IronDawn | Khoảng cách xác nhận từ source |
|---|---|---|
| Targeting | `Source/IronDawn/IDRobot.cpp:410`, `:420`, `:425`; `IDHUD.cpp:63` | Guided chọn target theo dot/LOS/range ngay lúc bắn. Chưa có player target state, manual cycle/giữ lock, target durability/status HUD hoặc Stealth eligibility. Bot chọn gần nhất ở `IDRobot.cpp:508`. |
| Hardpoints | `IDRobot.h:43`; `IDWeaponCatalog.cpp:101`; `IDRobot.cpp:269` | Một WeaponIndex, một ammo/reload; CanEquip chỉ chia normal/Titan. Chưa có nhiều slot theo chassis, cooldown riêng từng khẩu hoặc weapon groups. 300 entries là cấu hình catalog, không phải 300 cơ chế WR. |
| Shield/damage | `IDRobot.h:30`; `IDRobot.cpp:133`, `:335`, `:484` | Health + Shield số đơn, shield tràn vào hull; shieldbreaker/corrosion tạm bỏ shield để tính damage. Chưa có loại damage/shield, directional physical shield, shield volume, Absorber, resistance/mitigation, grey-cap repair. Không biết WR có cùng quy tắc overflow không. |
| Status | `IDWeaponCatalog.h:5`; `IDRobot.cpp:344`, `:354`, `:358` | 11 enum gồm None (10 hiệu ứng). Áp status ngay hit, refresh max-duration; burn/corrosion một DOT channel/source. Không có accumulation meter, immunity window, Cleanse layer, Blast threshold hoặc nhiều effect trên cùng definition. |
| Nhịp bắn | `IDWeaponCatalog.h:16`; `IDRobot.cpp:284`, `:573`, `:585` | Có interval/magazine/reload và spin-up, chưa có reload từng viên khi đang bắn, charge-release, heat hay source-specific lock-on delay. Beam hiện dùng nhánh trace giống hitscan. |
| Ability/Titan | `IDRobot.cpp:239`, `:300` | Ability theo 3 class: dash/heal/shield; Titan biến đổi pawn sống hiện tại, đổi default Beta và giữ tỉ lệ máu. Không có deployment record một lần/trận, nhiều ability hay ability phases. Charge chỉ từ damage qua `:340`, chưa chứng minh giống WR. |
| Support | `IDRobot.cpp:308`, `:577` | Orbital là damage AoE cố định; passive tự repair sau 6 giây. Chưa có chọn mothership/support build, ally heal/cleanse/grey repair hoặc cấu hình support slot. |
| Progression/loadout | `IDProgression.h:14`; `IDProgression.cpp:70`, `:81`, `:90`; `IDController.cpp:70` | Save local tên/credits/XP/5 robot slots/class/level; không lưu weapon theo slot, pilot skill/drone/specialization hoặc server inventory. Upgrade chỉ đổi record, không áp stat online. “PilotName” là tên người chơi, không phải hệ pilot WR. Front-end hiện mở standalone, không phải online inventory. |

## 4. Các lát triển khai đề xuất và acceptance

**P0 ở đây là nền tảng để tái tạo combat có thể đọc/đo, không phải báo bug production.** Đây là thiết kế gốc đề xuất, không phải thông số WR đã xác nhận. Không tự sao chép tên/model/số cân bằng của WR.

| Ưu tiên | Phạm vi nhỏ, review được | Kiểm chứng hoàn thành |
|---|---|---|
| P0 | Target-state server + HUD lock: chọn/giữ/chuyển target; range/LOS và rule Stealth tách khỏi collision | 3 địch ở góc/khoảng cách khác nhau; giữ lock ổn khi điểm gần bằng nhau; manual switch đúng; vật cản/range/death giải phóng lock; Stealth ngăn homing acquire nhưng đạn không khóa vẫn hit. Chạy 2 client, target HUD đúng và không xuyên tường. |
| P0 | Damage event có loại, shield policy, actual damage; giữ scalar tuning hiện tại cho preset cũ | Test matrix kinetic/energy/explosive × hull/physical/energy/timed absorb; hướng trước/sau, inside/outside shield, overflow theo spec tự chốt; Shieldbreaker không trừ capacity; không nhân charge từ damage bị absorb vô hạn. Server replay cùng event ra cùng kết quả. |
| P0 | Effect lifecycle gồm buildup → active → immunity; source-specific instant status vẫn được phép | Hit dưới ngưỡng chưa proc; đúng ngưỡng proc một lần; refresh/immunity theo cấu hình; cleanse đúng effect và protection stacks; expiry không phụ thuộc chia frame. Remote client thấy meter/icon/timer đúng trạng thái server. |
| P1 | Chassis hardpoints 2–4 slot, mỗi slot weapon/ammo/reload, save loadout theo bay | Reject sai mount/số slot server-side; hai khẩu reload độc lập, bắn nhóm không nhân ammo, load/save khôi phục đúng. Hiện silhouette/muzzle từng slot khớp lúc bắn. |
| P1 | Hai kiểu weapon đầu tiên bổ sung: reload liên tục và charge/heat | Có golden timing trace (shot/reload/heat timestamp); hold/release/overheat và ngắt bởi ability/EMP không lách cadence. Kiểm tra 30/60 FPS và mạng latency mô phỏng. |
| P1 | Ability phases + Titan deployment riêng với cờ sử dụng ở player/match | Ability active khóa/mở đúng action, hết pha khôi phục đầy đủ; chết/redeploy không reset quyền Titan đã dùng; spam RPC không tạo Titan thứ hai; camera/possess/health transition kiểm tra trực tiếp. |
| P1 | Một support gốc: ally heal + cleanse; một damage support để đối chiếu | Đồng đội trong vùng nhận đúng tác dụng, địch không nhận heal; cap repair xanh/grey riêng nếu có; charge/consume authority; UI chỉ rõ vùng và thời điểm. |
| P2 | Progression/pilot/drone/specialization và economy có server authority nếu làm online | Chốt tác dụng gameplay của upgrade trước; save migration/ownership/cost/reward idempotency; client sửa local save không tăng online stat. Đừng thêm monetization chỉ để giống reference. |

## 5. Kiểm tra thực tế và phần còn thiếu

- Đã đọc context/dispatch fallback, source theo phạm vi trên; mở web chính thức, đối chiếu nguồn phụ và ghi mâu thuẫn. Không mở editor, chạy build/test, đọc secret hoặc sửa C++/config/assets.
- Chỉ ghi file: `/home/hiepcao/IronDawn/docs/work/warrobots-reference/gameplay.md`.
- Chưa xem/đo frame gameplay/video, chưa có WR client cùng phiên bản/nền tảng để xác nhận live targeting, charge, immunity, shield overflow, grey-damage formula. Muốn exact parity cần bài đo có robot/weapon cấp độ cố định, cùng build, replay/log thời gian và nguồn cho từng ngoại lệ; hiện chưa thể gọi các phần đó là đã xác nhận.
- Giữ nguyên nhiệm vụ cũ của các session; không giả định bốn existing session đã nhận dispatch vì resume trước đó thất bại. Báo cáo này do fallback worker trong cùng thread thực hiện.
