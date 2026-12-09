# Sảnh chính Hangar kiểu mobile — thiết kế

## Mục đích
User muốn sảnh chính (Hangar) của IronDawn có bố cục game robot mobile: robot đứng trên bệ ở giữa màn hình 3D, UI chỉ ở mép, nút lớn bấm bằng ngón cái. Ảnh tham khảo là sảnh War Robots; lấy **bố cục/quy ước thể loại**, không sao chép nhận diện (tên tiền Au/Ag/Pt, icon, art, màu, trang trí mùa).

## Mục tiêu
- Sảnh 3D: 5 bay hiển thị cùng lúc, mỗi bay một robot (model thật + súng trên hardpoint theo loadout đã lưu) đứng trên bệ, xếp vòng cung trước camera.
- Chạm robot bay khác → chọn bay. Chạm robot đang chọn (hoặc nút "Chi tiết robot") → màn Chi tiết robot (toàn bộ trang bị/nâng cấp/pilot/specialization/workshop hiện có), camera zoom vào bệ đó.
- UI sảnh: thanh trên (cấp + tên phi công → đổi tên, chip Credits, chip Level, nút cài đặt); cột ô vuông trái (Nhiệm vụ, Xưởng, Kho súng) có icon vẽ bằng Slate; phải: nút RA TRẬN cam lớn + chọn chế độ; nhãn "01 · SCORPION · Lv1" trên từng bệ; banner thông báo ở giữa trên.
- Layout co theo chiều cao (scale = min(H/720, W/1280)) để màn hình điện thoại rộng (19.5:9) dùng hết bề ngang.

## Không làm / anti-goal
- Không tạo cửa hàng, tiền tệ, thanh toán, sự kiện giả; chỉ hiển thị dữ liệu local có thật.
- Không đổi luồng deploy, progression, catalog, gameplay; không spawn `AIDRobot` để trưng bày.
- Không map riêng (để sau).

## Các cách đã cân nhắc
1. **Actor trưng bày nhẹ `AIDHangarDisplay`** (chọn): chỉ mesh, không collision/replication; tách công thức fit model + vị trí hardpoint ra `IDRobotVisuals` dùng chung với `AIDRobot`.
2. Spawn 5 `AIDRobot` thật: loại vì bị game mode/bot coi là combatant, nặng trên mobile.
3. Map Hangar riêng: loại lúc này vì đổi luồng load/deploy.

## Quyết định kỹ thuật (của agent)
- Khu trưng bày dựng lúc mở front-end, đặt trên cao `(0,0,8000)` trong map Arena (ngoài vùng chơi), gồm sàn, tường sau có ô cửa lớn nhìn ra trời, 5 bệ trụ + vành sáng; bệ đang chọn vành cam, còn lại xanh. Hủy khi Ra trận.
- Robot trưng bày scale 1.5× so với kích thước trận cho dễ nhìn.
- Hotspot chạm: `SCanvas` với vị trí lambda từ `ProjectWorldLocationToScreen` chia cho DPI scale; không có viewport (test) thì ẩn.
- Icon vẽ bằng `FSlateDrawElement::MakeLines` (sao, cờ lê, hộp đạn) — hình tự tạo.
- Escape: Chi tiết → Sảnh → Welcome.

## Kiểm chứng
- Automation test mới: fit model đặt đáy đúng sàn và chiều cao đúng; display dựng đủ 5 bay theo loadout; camera tổng quan nhìn thấy cả 5 bệ và đỉnh robot trong khung 16:9; luồng front-end Sảnh → Chi tiết → Sảnh → deploy hủy display/camera.
- `Scripts/build.sh`, `Scripts/test.sh` pass. Render thật cần user mở game (môi trường không có desktop).
