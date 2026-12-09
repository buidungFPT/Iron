# Kết quả giao diện mở game

Đã triển khai luồng Welcome → tên pilot local → Hangar → Ra trận trên UE 5.4.4. Tự mở khi có viewport và pawn trong standalone (bao gồm PIE standalone); client/listen/dedicated server không mở menu này.

## Giao diện và hành vi
- Slate hiển thị tiếng Việt, thiết kế 1280×720 có scale; nền navy, thông tin cyan, nút hành động cam.
- Welcome có Vào game và Cài đặt. Hồ sơ đã có tên sẽ vào thẳng Hangar sau Vào game.
- Nhập tên 1–24 ký tự, trim khoảng trắng, từ chối control/newline. Thêm PilotName vào save progression hiện có; save cũ vẫn đọc được.
- Hangar có camera nhìn pawn/model thật, chọn Scorpion/Hawk/Fenrir, 5 bay, credits/cấp, nâng cấp hồ sơ, đổi tên.
- Kho trong sảnh cho phép chọn 180 vũ khí thường/Overdrive trên mount Light/Medium/Heavy; Beta/Alpha dành cho Titan trong HUD chiến đấu. Vũ khí được chọn tạm, áp dụng khi deploy và tuân theo reload hiện có. Không đổi combat API.
- Cài đặt 4 mức đồ họa qua GameUserSettings, có lưu.
- Pause world khi mở menu; dừng bắn, movement, input pawn. Ra trận khôi phục camera, input, con trỏ, world tick; áp dụng lớp và vũ khí. Menu đầu vào không thể mở lại để reset robot đang trong trận; H vẫn là Hangar combat hiện có.
- EndPlay gỡ widget/camera, không để UI tồn tại sang world mới.

## File thay đổi
- Source/IronDawn/IDFrontEnd.h / IDFrontEnd.cpp (mới)
- Source/IronDawn/IDFrontEndTests.cpp (mới)
- Source/IronDawn/IDController.h / IDController.cpp
- Source/IronDawn/IDHUD.cpp (chỉ bỏ vẽ khi menu đầu vào mở)
- Source/IronDawn/IDProgression.h / IDProgression.cpp / IDProgressionTests.cpp
- README.md, docs/work/front-end/context.md và result.md

Không sửa model, robot/combat, map, catalog vũ khí hoặc Engine. Không commit/push; workspace không có metadata Git. Đã rà diff với snapshot trước sửa: /tmp/irondawn-frontend-review.diff.

## Kiểm chứng
- Test contract chạy trước triển khai thất bại đúng do thiếu PilotName và hai API menu/deploy (/tmp/irondawn-frontend-red.log).
- Build IronDawnEditor Linux Development: exit 0; /tmp/irondawn-frontend-build.log.
- bash Scripts/test.sh: exit 0, 13 test thành công (10 không cảnh báo, 3 có cảnh báo thiếu save ban đầu), 0 fail, 0 not-run. Báo cáo /home/hiepcao/IronDawn/Saved/TestReports/index.json; log /tmp/irondawn-frontend-tests.log.
- Test Deployment tạo world/game mode/pawn thật và Slate widget; dựng Welcome, Profile, Hangar, Arsenal và Settings; kiểm tra validation, pause, camera, đổi lớp, chọn weapon nhiều lần khi pause, deploy, phục hồi camera/input và chặn deploy lần hai. Save test GUID riêng, xóa sau shutdown; không ghi đè save người chơi.
- Test progression xác nhận tên Unicode/trim/validation và persistence cùng dữ liệu cũ.

## Giới hạn xác nhận
Không có backend đăng nhập/đăng ký online. Cấp nâng cấp giữ nguyên giới hạn cũ: lưu hồ sơ, chưa tăng chỉ số combat. Không có animation model mới trong phạm vi này.

Chưa xác nhận hình ảnh render trực tiếp hoặc click/touch thực tế. Công cụ không có desktop; thử Xvfb bị môi trường chặn tạo socket X11 (/tmp/irondawn-frontend-xvfb.log), không thể chụp cửa sổ Unreal. Test Slate và gameplay phía trên chạy NullRHI, không chứng minh bố cục/pixel, chất lượng camera và hiệu năng thiết bị.

Để xem: đóng Unreal Editor cũ, mở /home/hiepcao/IronDawn/IronDawn.uproject rồi Play standalone, hoặc cd /home/hiepcao/IronDawn và bash Scripts/play.sh. Sẽ hiện màn hình IRON DAWN → Vào game → tên pilot → Hangar → Ra trận.
