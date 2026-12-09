# Lane 5 result

## Thay đổi
- Công bố API badge/countdown trong `api.md`.
- Tạo `SIDBadge` với count ẩn khi 0, dấu chấm alert, giới hạn `>99`, helper `IDWithBadge`.
- Tạo `SIDCountdown` với `EndUtc`, nguồn thời gian injectable, cập nhật theo Slate Tick khi world pause.
- Tạo hàm thuần `IDFormatRemaining` và automation tests cho ngày/giờ/phút/giây/hết hạn cùng badge.

## File và SHA-256 trước khi sửa
Các file được yêu cầu đều chưa tồn tại trước khi sửa:
- `Source/IronDawn/IDUIBadge.h`: MISSING
- `Source/IronDawn/IDUIBadge.cpp`: MISSING
- `Source/IronDawn/IDUICountdown.h`: MISSING
- `Source/IronDawn/IDUICountdown.cpp`: MISSING
- `Source/IronDawn/IDUIWidgetTests.cpp`: MISSING

## Kiểm chứng
- TDD RED: build lần đầu thất bại đúng vì thiếu `IDUIBadge.h`.
- Build sau implementation: lane 5 compile được; toàn build bị chặn bởi lỗi có sẵn ngoài phạm vi tại `IDShop.h`/`IDShop.cpp` và `IDUIProfile.h` (các lane khác).
- `Scripts/test.sh`: chạy thành công suite hiện có.
- Test riêng `IronDawn.UIWidgets`: binary hiện tại chưa chứa test mới do full build bị chặn, nên Unreal báo không tìm thấy test.

## Vấn đề còn lại
Cần lane sở hữu sửa lỗi build ở `IDShop` và `IDUIProfile`, sau đó rebuild để chạy `IronDawn.UIWidgets.*`.
