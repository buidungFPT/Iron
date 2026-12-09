# T5 API

- Giữ các factory cũ không có `UGameInstance` để tương thích.
- Overload có `UGameInstance*` được dùng để đọc `UIDEvents` và `UIDRewards` thật: `IDMakeEventScreen(UGameInstance*, ...)`, `IDMakeRewardsScreen(UGameInstance*, ...)`, `IDMakeOffersScreen(UGameInstance*, ...)`.
- `SIDXPProgressRing` nhận `TAttribute<float> Percent` và `TAttribute<int32> Level`; giá trị hằng và lambda đều hợp lệ qua Slate attributes.

## Hợp đồng tích hợp với codex-6
Trong `IDFrontEnd.cpp`, đổi ba callback OpenEvent/OpenRewards/OpenOffers để gọi factory tương ứng với `(GameInstance, nullptr)` (dùng biến GI của frontend). Call site hiện tại còn gọi bản không GI; T5 không được sửa file này.

- `GetProgressPercent()` và `GetProgressLevel()` trả attribute hiện tại, dùng trong paint và regression test.
- Không thêm API mua ưu đãi: UIDRewards chưa có phương thức mua hoặc định nghĩa vật phẩm nhận được. Nút MUA bị vô hiệu hóa; cần trưởng phòng giao bổ sung hợp đồng subsystem nếu muốn mua thật.
- FIDEvent không có mô tả/phần thưởng; FIDOffer không có tên/thời hạn. UI hiển thị dữ liệu hiện có và thời điểm làm mới local 4 giờ.
