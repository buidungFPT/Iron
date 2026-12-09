# HUD trong trận cho điện thoại — kế hoạch ngắn (2026-12-09)

Yêu cầu user: HUD trong trận kiểu game mech mobile (cùng thể loại), KHÔNG sao chép giao diện War Robots. Chơi trên điện thoại, user để agent tự quyết chi tiết.

Quyết định (agent):
- Giữ Canvas trong `AIDHUD` (không chuyển UMG/Slate). Bố cục ảo cao 720, rộng co giãn theo tỉ lệ màn (phone 19.5:9 → ~1560), neo trái/phải/giữa.
- Màn chiến đấu: trên giữa = đồng hồ + số robot còn sống 2 đội + thanh điểm + trạm A–E (+ thanh chiếm khi đứng gần); trên trái = tên + giáp/khiên; trên phải = nút menu (mở bảng xuất kích); giữa = tâm ngắm, khung khóa + khoảng cách + máu địch; tên trên đầu robot; dưới trái = joystick; dưới phải = cụm nút bắn + vũ khí + kỹ năng/mô-đun/nạp/đổi mục tiêu/quỹ đạo.
- Màn xuất kích: hàng thẻ khoang (Sẵn sàng / Chờ / Đã dùng / Titan khóa), chọn điểm xuất kích, nút THU GỌN khi robot còn sống.
- Bỏ chữ hướng dẫn WASD/thông số dài khỏi màn chiến đấu.

Logic thuần có test (IronDawn.HUD.*): LayoutScale/VirtualSize, StickVector, DeployCardState, ScoreFill, FormatClock, ChassisName.
Kiểm chứng: build + test IronDawn.HUD.* + toàn bộ IronDawn; ảnh chụp thực tế cần user xem trên máy/điện thoại.

## Tiến độ
- Xong: IDHUD.h/.cpp viết lại (DrawTopBar/DrawCombat/DrawDeploy/DrawNameplates, chạm theo vai trò: joystick nổi, nút bắn, cụm nút, kéo để ngắm). Test mới IronDawn.HUD.MobileLayout/Joystick/DeployCards/ScoreBar.
- Build OK. Suite: 75 Success, 3 Fail (CombatPresentation, FrontEnd.Deployment, Match.DeploymentLedger) — cùng 3 fail có từ trước (Saved/TestReports/index.json 15:58).
- Chưa: xem bằng mắt trên PIE/điện thoại. Bản sao lưu trước khi viết lại: /tmp/claude-1000/s/926680874785/scratchpad/hud-backup/
- Thẻ xuất kích dùng ảnh model thật: render Blender (Scripts/Models/render_robot_cards.py → Assets/UI/RobotCards/*.png), import (Scripts/Models/import_robot_cards.py → /Game/UI/RobotCards/T_Card_*). HUD giữ hard ref qua constructor; thiếu ảnh thì vẽ hình khối. Test IronDawn.HUD.CardPortraits đạt; suite 76 đạt / 3 fail có sẵn.
