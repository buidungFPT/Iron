# Bộ tham chiếu War Robots cho IronDawn

Tra cứu ngày **07-12-2026**. Mục đích: biến yêu cầu giống gameplay và cảm giác bắn/nổ thành các phần có nguồn và có cách nghiệm thu. Đây là kết quả nghiên cứu, không phải tuyên bố dự án đã có toàn bộ War Robots.

## Đọc theo mảng

| Tài liệu nội bộ | Nội dung |
|---|---|
| [gameplay.md](gameplay.md) | Target lock, hardpoints, weapon cycle, shields/damage, status, abilities, Titan, support, progression; gap và test cần có |
| [effects.md](effects.md) | Flash đầu nòng, đạn/tia, impact, blast, cháy/khói, status, xác robot; hướng dựng VFX/audio gốc cho UE5.4/mobile |
| [movement.md](movement.md) | Chân/bước, thân/turret, camera, điều khiển/ngắm; quy trình đo cảm giác và giới hạn nguồn |
| [modes-maps.md](modes-maps.md) | Beacon Rush/Domination/TDM/FFA/Push/PvE, deploy, luật thắng, cover/LOS và scale map |
| [result.md](result.md) | Kết quả tổng hợp, phân công thực tế và thứ tự triển khai đề xuất |

## Nguồn cốt lõi nên giữ

Các link bên dưới là nguồn tham khảo; những nguồn đã đọc và ngoại lệ truy cập được mô tả trong báo cáo từng mảng. Liên kết video không có nghĩa đã xem frame hoặc nghe được âm thanh. Không có bộ tài liệu công khai duy nhất cung cấp toàn bộ code, thông số live và asset pipeline của War Robots.

| Nhóm | Nguồn | Cách sử dụng |
|---|---|---|
| Tổng quan | [Website About](https://warrobots.com/about), [Library](https://warrobots.com/base) | Điểm vào chính thức; library có nội dung động và trang con có thể thay URL |
| Bản ghi chú mới | [12.6 — 02-12-2026](https://warrobots.com/news/1007-war-robots-12-6-update-notes), [12.5 — 26-10-2026](https://warrobots.com/news/1002-war-robots-12-5-update-notes) | Theo dõi cơ chế mới và thay đổi; 12.6 được worker đọc sau retry, chưa xác nhận rollout mọi nền tảng |
| Aim/input | [Controls](https://warrobots.com/news/152-controls), [9.9.9](https://warrobots.com/news/376-war-robots-999-update-notes) | Input và lựa chọn mục tiêu; Controls là nguồn lịch sử |
| Thiết kế auto-aim | [Bài kỹ thuật của lập trình viên WR](https://www.gamedeveloper.com/design/how-to-create-a-fair-auto-aiming-system-in-a-robot-shooter-) | Nguồn chuyên môn bên ngoài; phân biệt thuật toán cũ và hướng cải tiến được mô tả |
| Build/chassis | [Crisis](https://warrobots.com/base/robots/crisis), [Specializations](https://warrobots.com/news/388-specializations), [Titan ở 5.6](https://warrobots.com/news/305-war-robots-56-update-notes) | Hardpoint, stealth/shieldbreaker, build và Titan; không lấy giá/cấp mở khóa lịch sử làm live |
| Luật trận | [Game Modes](https://warrobots.com/news/154), [FFA/Skirmish](https://warrobots.com/news/232), [Push ở 10.6](https://warrobots.com/news/392-war-robots-106-update-notes) | Luật tham chiếu có mốc; cần đo lại các tham số chưa công bố |
| Hệ mới/settings | [Recap](https://warrobots.com/news/403-recap-recent-changes) | Hữu ích để rà coverage, nhưng ngày trang không phản ánh tuổi mọi nội dung |
| Tra cứu phụ | [Weapon Mechanics](https://warrobots.fandom.com/wiki/War_Robots_Wiki:Weapon_Mechanics), [Energy shields](https://warrobots.fandom.com/wiki/Energy_shields), [Maps](https://warrobots.fandom.com/wiki/Maps) | Wiki cộng đồng; không đủ làm nguồn duy nhất cho stack/immunity hay công thức hiện hành |
| Video | [Kênh War Robots chính thức](https://www.youtube.com/channel/UCUONs6Dma0w6iDbKUk5cvBg) | Chọn clip cùng phiên bản, chassis và điều kiện; ghi frame/timestamp sau khi xem thực tế |
| VFX/audio | [Pixonic Remastered phát hành](https://pixonic.com/news/555), [First Look](https://warrobots.com/en/posts/312), [7.7.7](https://warrobots.com/news/348), [12.4](https://warrobots.com/news/1001-war-robots-12-4-update-notes) | Tài liệu publisher về thể hiện và các cơ chế cần telegraph; xem effects.md để biết giới hạn ngày/version |
| Unreal 5.4 | [Niagara scalability](https://dev.epicgames.com/documentation/en-us/unreal-engine/scalability-and-best-practices-for-niagara?application_version=5.4), [5.4 release notes](https://dev.epicgames.com/documentation/de-de/unreal-engine/unreal-engine-5.4-release-notes?application_version=5.4) | Căn cứ kỹ thuật triển khai gốc; không dùng cấu hình/tính năng UE mới mà chưa xác minh trên 5.4 |

## Quy tắc đối chiếu

1. Mỗi yêu cầu ghi nguồn + phiên bản + mức xác nhận: **tài liệu xác nhận**, **suy luận từ source**, **đề xuất thiết kế**, hoặc **chưa đo**.
2. Chốt một phiên bản tham chiếu và một nhóm robot/vũ khí đại diện trước. Ghi chú 12.6 hiện là mốc tài liệu mới đọc được; event trong đó bắt đầu 08-12, sau ngày tra cứu. Không mặc định mọi thay đổi đã live.
3. Với cảm giác/hiệu ứng: phải có capture cùng điều kiện và review hình/âm thanh. Automation/NullRHI chỉ chứng minh phần logic được test.
4. Dùng model, VFX, texture, âm thanh tự tạo hoặc được cấp quyền. Tái dựng hệ thống theo hành vi quan sát được không đòi lấy asset/source của War Robots.
5. Giữ chế độ Timed Hold đang có; đề xuất mode mới theo tham chiếu không tự hủy quyết định gameplay trước của user.

## Lưu ý khi tiếp tục

Mỗi báo cáo có danh sách gap và acceptance P0/P1/P2 để giao việc triển khai nhỏ. Các bảng là kế hoạch kiểm chứng, không phải test đã chạy. Tài liệu trong thư mục này chỉ bổ sung nghiên cứu; không thay đổi C++/asset/config và không commit/push.
