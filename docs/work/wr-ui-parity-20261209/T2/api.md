# T2 — API camera sảnh cho T4

Tất cả gọi trên game thread, qua `AIDController*` còn hợp lệ. API input bỏ qua khi sảnh chưa mở/đã đóng.

```cpp
void FocusHangarBay(int32 Bay, bool bInstant=false);
void HangarDragBegin();
void HangarDrag(FVector2D DeltaPixels);
void HangarDragEnd(FVector2D VelocityPixelsPerSec);
void HangarZoom(float WheelOrPinchDelta);
bool IsHangarCameraBlending() const;
```

- Vào Detail: `FocusHangarBay(SelectedBay)` (0–4); overview: `FocusHangarBay(INDEX_NONE)`. Blend easing trong 0,5 giây; đổi bay reset orbit theo GetBayCamera. `bInstant=true` đặt ngay, dùng cho setup/test cần vị trí đồng bộ. Mở sảnh lần đầu luôn instant.
- Mouse/touch down: `HangarDragBegin()` và capture input trong Slate. Mỗi move gọi `HangarDrag(DeltaPixels)` với chênh lệch pixel viewport giữa hai sự kiện. Slate screen units cần đổi theo viewport scale nếu khác pixel. Không truyền vị trí tuyệt đối.
- Mouse/touch up: `HangarDragEnd(VelocityPixelsPerSec)` với velocity tính từ delta pixel / thời gian thực sự kiện (không dùng world delta vì world pause). Mất capture/hủy gesture: kết thúc bằng zero velocity.
- Detail: 0,25 độ/pixel; X tăng yaw, Y tăng độ cao góc nhìn; yaw wrap 360°, pitch -10 đến 35 độ; tâm giữa GetPadTop và GetRobotTop. Inertia damping 7/s.
- Overview: chỉ X, pan yaw kẹp ±12°, bỏ Y/zoom; thả sẽ tự trả về bằng exponential damping 7/s.
- Wheel: `HangarZoom(Event.GetWheelDelta())`. Pinch: chuẩn hóa delta thành đơn vị tương đương wheel; số dương zoom gần, 80 cm/đơn vị; distance 900–2200 cm.
- `IsHangarCameraBlending()` true trong chuyển focus, false khi hoàn tất hoặc hủy sảnh. Input trong blend cập nhật đích; focus mới bắt đầu từ vị trí camera hiện tại.

FTSTicker cập nhật mỗi frame thực ngay cả world pause; cập nhật PlayerCameraManager cache và bật camera moveable when paused trong sảnh. DestroyHangar gỡ ticker, xóa trạng thái blend/inertia, phục hồi cờ camera trước đó; không đổi tick/điều khiển gameplay.

## Lưu ý cho kiểm thử

IDFrontEndTests.cpp hiện có assert vị trí đồng bộ ngay sau Widget Navigate (Detail/overview); cần chờ ticker ≥0,5 giây hoặc dùng FocusHangarBay(Bay,true) khi chỉ kiểm tra framing. T2 không sửa file test này vì ngoài phạm vi. Chữ ký một đối số vẫn tương thích source; thời điểm hoàn tất chuyển camera thay đổi theo yêu cầu smooth.
