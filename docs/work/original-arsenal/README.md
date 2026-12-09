# Kho vũ khí gốc IronDawn

300 asset và cấu hình: 30 họ × 5 cỡ gắn (Light, Medium, Heavy, Beta, Alpha) × Standard/Overdrive. Đây là 30 silhouette chính với biến thể kích thước, chân gắn và chi tiết Overdrive, không phải 300 cơ chế độc lập hay bản sao mọi món War Robots. Không nhập hình/model/thông số từ War Robots cho kho này.

## Sử dụng

- Mở game với `bash Scripts/play.sh`.
- Bấm H mở hangar, chọn ARSENAL / 300.
- Chọn cỡ gắn, Standard/Overdrive, chuyển trang; mỗi bộ lọc có 30 mẫu trên 5 trang.
- Chọn EQUIP, chờ thời gian nạp. Vũ khí hiển thị trên robot hiện tại; chọn vũ khí không đổi model robot từ phiên làm việc khác.
- Robot thường dùng Light/Medium/Heavy. Kích hoạt Titan khi đủ năng lượng để dùng Beta/Alpha. Chọn OTHER MOUNT không trang bị được; server cũng kiểm tra giới hạn này.
- Nút vũ khí trên HUD hoặc phím đổi vũ khí sẵn có chuyển qua toàn bộ mẫu tương thích; R nạp đạn. Bot nhận vũ khí khác nhau từ cùng catalog.
- Trang bị chỉ áp dụng cho lần triển khai hiện tại; chưa ghi lựa chọn vào save.

## Cơ chế

Đạn bay va chạm theo đường quét; tên lửa tìm mục tiêu trong góc khóa và đường nhìn rồi đổi hướng; mortar bay theo quỹ đạo trọng lực. Hitscan/tia bắn trực tiếp; điện lan tối đa hai mục tiêu tiếp theo, kiểm tra che chắn. Vụ nổ có giảm sát thương theo khoảng cách và kiểm tra vật cản. Có cháy, đóng băng, ăn mòn, EMP khóa kỹ năng/module, giảm sát thương, trói, xuyên shield theo đòn, hút máu, kéo trọng lực và trì hoãn hồi kỹ năng. Rotary tăng tốc bắn, Accelerator tăng tốc và sát thương khi giữ cò. Hiệu ứng sát thương theo thời gian giới hạn một kênh mỗi người bắn; làm mới thời lượng thay vì cộng vô hạn.

Danh mục và thông số: catalog.md. Model: Content/Weapons/Original; generator: Scripts/Arsenal. Thông số chiến đấu có một nguồn trong IDWeaponCatalog.cpp, không đọc bảng Markdown vào runtime. Folder asset đã đưa vào cấu hình cook để các đường dẫn nạp động có mặt khi đóng gói.

## Giới hạn chất lượng

Art low-poly nguyên mẫu, chưa có rig/reload animation/LOD chain. Đạn bay có mesh và màu, tia và dấu vụ nổ hiện dùng debug drawing của bản Development; chưa có Niagara/audio/effect production và debug drawing không được coi là hiệu ứng Shipping. Cân bằng là bản đầu cần playtest. Gallery là Blender render, chưa xác minh giao diện bằng phiên game có dựng hình. Logic authority/replication được cài đặt nhưng chưa xác nhận mạng hai máy/client thật và chưa chạy cook/package mobile. Không tuyên bố ngang toàn bộ kho War Robots. Các asset robot nhập bởi phiên khác không thuộc nguồn gốc của kho vũ khí này.
