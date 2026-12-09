# Lane 11 — kế hoạch tích hợp sảnh

## Trạng thái đầu vào

- Lane 1 chưa ghi `READY`, nên chưa được sửa `IDFrontEnd.*`, `IDController.*` hoặc `IDFrontEndTests.cpp`.
- Lane 2–4 và 6–10 chưa công bố `api.md`; lane 5 đã công bố badge/countdown. Chưa có widget màn độc lập để nối.
- `IronDawn.Build.cs` hiện đã có Slate/SlateCore/UMG và không cần module mới cho các API đã công bố. `IronDawn.uproject` chỉ bật plugin editor hiện có; chưa có lý do thêm plugin.

## Bản đồ nút → màn/API

| Vị trí sảnh | Nút/hiển thị | Màn hoặc API đích | Dữ liệu/badge | Điều kiện nối |
|---|---|---|---|---|
| Thanh trên trái | vòng XP + tên phi công | `Profile` / `IDUIProfile` lane 10 | progression level/XP; badge không bắt buộc | lane 10 API + lane 1 READY |
| Thanh trên | `CR +` | Cửa hàng/earn panel lane 6/7 | `EIDCurrency::Credits`, `GetBalance`; badge tùy shop | lane 6 và 7 API |
| Thanh trên | `Core +` | Cửa hàng lane 7 | `EIDCurrency::Core`, `GetBalance` | lane 6/7 API |
| Thanh trên | `Token` + khóa hoặc `+` | Cửa hàng lane 7 | `EIDCurrency::Token`, mở theo cấp | lane 6/7 API |
| Thanh trên phải | bánh răng | `Settings` hiện có | — | sẵn có |
| Cột trái trên | banner Sự kiện | `IDUIEvents` / Events lane 9 | `SIDCountdown(EndUtc)`, badge lane 5 nếu có việc | lane 9 + lane 5 API |
| Cột trái | Chiến dịch | `IDUITasks` hoặc campaign lane 8 | tiến độ campaign; badge lane 5 | lane 8 + lane 5 API |
| Cột trái | Hòm tiếp tế | `IDUIRewards` lane 9 | số hòm/claimable; badge lane 5 | lane 9 + lane 5 API |
| Cột trái | Ưu đãi | `IDUIEvents`/shop lane 9/7 | `SIDCountdown`, giá CR/Core | lane 7/9 + lane 5 API |
| Cột trái | Xưởng | `Detail` với tab workshop hiện có | progression/inventory | sẵn có, thay nút bằng `SIDUIButton` lane 4 |
| Cột trái | Kho súng | `Detail` với arsenal hiện có | inventory | sẵn có, thay nút bằng `SIDUIButton` lane 4 |
| Cột trái dưới | thông báo tuổi | `IDUINotice` lane 10 | cảnh báo local theo cấu hình | lane 10 API |
| Giữa | bệ robot | chọn bay/`Detail`; bệ trống `+` → shop lane 7 | `OwnsRobot`, slot `INDEX_NONE`; banner mua robot | lane 1 READY, lane 2 + lane 7 |
| Cột phải trên | `RA TRẬN` + chế độ | `DeployFromFrontEnd` / mode picker hiện có | — | sẵn có; nút lane 4 |
| Cột phải | Nhiệm vụ | `IDUITasks` lane 8 | số nhiệm vụ chưa nhận; badge lane 5 | lane 8 + lane 5 API |
| Cột phải | Xếp hạng | `IDUIRanking` lane 10 | hạng/điểm local; badge nếu cập nhật | lane 10 API |
| Cột phải | Hộp thư | `IDUIMail` lane 10 | unread count; badge lane 5 | lane 10 + lane 5 API |
| Góc dưới phải | Cửa hàng | `IDUIShop` lane 7 | ưu đãi; badge lane 5 | lane 7 + lane 5 API |
| Góc dưới phải trên shop | Chi tiết robot | `Detail` hiện có | selected bay/build | sẵn có |

## Quy tắc nối chung

- Mỗi widget lane 7–10 phải được tạo qua factory/class độc lập và callback đóng; lane 11 chỉ gọi factory từ `IDFrontEnd`, không sửa nội bộ widget.
- Badge dùng `IDWithBadge(Content, Count, bAlert)`; đếm ngược dùng `SIDCountdown(EndUtc)` với thời gian UTC/local theo API feature.
- Nút sảnh dùng `SIDUIButton` và `IDUIAudio::Play(EIDUISound)` sau khi lane 4 công bố chữ ký.
- World sảnh bị pause: animation/camera/badge/countdown phải tick từ Slate hoặc tick when paused.
- Tất cả hiệu ứng hạt/đèn/bóng đọc scalability 0–1 và giảm/tắt.
- Mọi chữ UI giữ tiếng Việt và màu IronDawn trong `context.md`.

## Thứ tự thực hiện

1. Chờ lane 1 `READY`, đọc lại toàn bộ `api.md` và ghi nhận chữ ký.
2. Kiểm tra từng lane đã `READY`; nối từng nhóm nút trong `IDFrontEnd`, bổ sung `IDHUD` nếu HUD cần trạng thái sảnh.
3. Sau mỗi nhóm: build + toàn bộ test qua khóa chung.
4. Cập nhật README mục “Giao diện mở game”, rà tham chiếu nhận diện bên ngoài, nghiệm thu bằng mắt trên máy user.
