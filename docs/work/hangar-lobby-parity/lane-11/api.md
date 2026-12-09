# Lane 11 API / trạng thái tích hợp

## Trạng thái

- Giai đoạn 1 đã lập kế hoạch tại `integration-plan.md`.
- Chưa tích hợp code: lane 1 chưa ghi `READY`; lane 2–4, 6–10 chưa có `api.md`.
- `IronDawn.Build.cs` không cần thêm module; `IronDawn.uproject` không cần plugin mới ở trạng thái hiện tại.

## Quyết định đã chốt

- Giữ các màn `Profile`, `Detail`, `Settings` hiện có làm điểm đến; widget lane 7–10 được mở qua factory độc lập.
- Dùng API badge/countdown của lane 5 và màu/tên IronDawn trong context.
- Chỉ sửa `IDFrontEnd.*`, `IDController.*`, `IDFrontEndTests.cpp` sau khi lane 1 ghi `READY`.

## Yêu cầu gửi lane khác

- Lane 1: ghi `READY` và công bố chính xác chữ ký camera/orbit/blend cùng điểm bàn giao quyền `IDFrontEnd.*`.
- Lane 2: công bố API bệ trống/đổi robot nếu cần callback từ sảnh.
- Lane 3: công bố `IDHangarStage` API và trạng thái `READY`.
- Lane 4: công bố `SIDUIButton` và `IDUIAudio::Play`.
- Lane 6: công bố `EIDCurrency`, ví, sở hữu robot/bay trống và delegate.
- Lane 7–10: công bố factory widget, callback đóng, dữ liệu badge/countdown và trạng thái `READY`.
