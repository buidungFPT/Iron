# Bàn giao nghiên cứu War Robots

Đã hoàn thành bốn mảng nghiên cứu và một đầu mối tổng hợp trong `/home/hiepcao/IronDawn/docs/work/warrobots-reference`. Có nguồn chính thức, nguồn phụ được phân loại, đối chiếu source hiện tại và tiêu chí nghiệm thu. Đây là nghiên cứu phục vụ triển khai; chưa sửa gameplay/VFX trong lượt này.

## Phân công thực tế

Đã tìm đúng 5 phiên IronDawn. Thử gửi việc tới cả 4 phiên còn lại đều trả lỗi `already has an active writer (code -32600)`; không có bằng chứng các phiên đã nhận lệnh. Không mở thêm task để giả lập thành công.

Thay thế bằng ba agent trong phiên hiện tại, tất cả dùng phạm vi file riêng và handoff chung: arsenal_catalog viết gameplay.md; arsenal_models viết effects.md; movement_research được tạo với `fork_turns:none` viết movement.md. Phiên chính viết modes-maps.md, tổng hợp index.md/result.md và rà kết quả. Cả ba đã trả file kết quả; không spawn lồng.

## Kết luận quan trọng

- Mốc mới nhất đọc được là ghi chú **12.6, ngày 02-12-2026**, do lane gameplay mở sau retry. Event ghi bắt đầu 08-12, sau ngày nghiên cứu 07-12; không tự khẳng định mọi nền tảng đã rollout. Chỉ số và hành vi live còn cần đối chiếu đúng phiên bản.
- 300 cấu hình vũ khí hiện tại là 30 họ × 5 mount × 2 variant. Có cơ sở damage/projectile/status, nhưng chưa đủ hardpoints độc lập, target selection/lock chung, damage/shield taxonomy, buildup/immunity hoặc weapon cycle phong phú như tài liệu tham chiếu.
- Phần thể hiện còn debug line và sphere projectile, thiếu vòng muzzle/flight/impact/splash/status/death và âm thanh combat. Enum có 6 delivery và 11 giá trị effect gồm None, không phải 300 bộ hiệu ứng đã hoàn thiện.
- Gameplay hiện là Timed Hold 600 giây, hồi sinh base sau 5 giây. Giữ nguyên mode đã được yêu cầu ở task trước; Beacon Rush/Domination/TDM cần mode/rule/deploy riêng.
- Chân, thân/turret/camera và multi-touch cần quan sát/đo trước khi chốt cảm giác. Static/skeletal asset hiện diện không chứng minh gait/animation đúng.

## Thứ tự triển khai đề xuất để các phiên ít đụng file

| Thứ tự | Đầu ra cụ thể | Phụ thuộc / nghiệm thu |
|---|---|---|
| 0 | Chọn baseline robot/vũ khí/mode và ghi clip, log, version | Chưa có capture thì không công bố giống hoàn toàn; bảng đo tại movement.md |
| 1 | Contract shot/impact/status, target-state, damage/shield/effect lifecycle | Chốt payload và authority trước; bài test LOS/shield/expiry/multiplayer trong gameplay.md |
| 2A | VFX/audio gốc cho cannon, laser, rocket | Contract từ bước 1; quan sát muzzle–flight–hit–splash–status–death, loop audio không kẹt; effects.md |
| 2B | Movement/feet/turret/camera và touch | Bản đo bước 0; tách implementation khỏi cùng IDRobot.cpp nếu cần bằng module nhỏ được review, không hai phiên ghi cùng hàm |
| 2C | Mode/deploy/roster + map tactical scale | Giữ Timed Hold; chế độ mục tiêu có luật chốt, server kiểm tra spawn/robot còn dùng; modes-maps.md |
| 3 | Mở rộng hardpoint/weapon cycle/support và phủ profile catalog | Chạy regression nền cũ và clip so sánh cùng điều kiện; không nhân bản 300 VFX systems |
| 4 | Cooked build, hai client/server và Android thật | Kiểm tra mất gói/latency, late relevance, 12 robot stress, frame/GPU/voice budgets có số đo |

Đây là kế hoạch bàn giao, không phải các bước implementation đã chạy. Khi nối được các phiên cũ, dùng context.md làm brief, xác nhận file ownership trước khi cho sửa C++/assets. Những nhiệm vụ trước của các phiên không bị hủy hoặc hoàn tác trong nghiên cứu này.

## Kiểm chứng và giới hạn

Đã đọc cả ba báo cáo agent, đối chiếu enum/source và luật mode; rà các đường dẫn tài liệu nội bộ/URL trong bộ tham chiếu bằng script. Nguồn có lỗi redirect, snippet-only hoặc ngày không nhất quán đã được đánh dấu. Không dùng số liệu wiki mâu thuẫn để khẳng định live behavior. Các báo cáo chứa nguồn đủ để bắt đầu phát triển, chưa phải khảo sát đầy đủ mọi item/event của War Robots.

Không chạy build/test vì chỉ thay tài liệu; không lấy kết quả automation trước làm chứng cứ gameplay mới. Không xem/nghe được frame/audio War Robots trong công cụ, chưa render IronDawn, chưa đo mobile/network. Git metadata không hợp lệ nên không có git diff/branch đáng tin; chỉ tạo file dưới thư mục nghiên cứu. Không commit/push, sửa C++/config/asset hoặc đọc secret.

Đọc bắt đầu tại `/home/hiepcao/IronDawn/docs/work/warrobots-reference/index.md`.
