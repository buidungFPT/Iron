# Lane 1 API

`FIDHangarOrbit` và `FIDHangarCamera` trong `Source/IronDawn/IDHangarCamera.h` cung cấp toán thuần cho lane 11: `ApplyDrag` (yaw wrap [-180,180], pitch [-10,35]), `ApplyInertia` (damping), `Zoom` (900–2200 cm), `Blend` (easing transform 0..1). Input kéo ngang/dọc truyền delta pixel; wheel/pinch truyền delta dương để zoom vào.

C1: `AIDController::ProjectHangarBay` nay yêu cầu tọa độ tương đối viewport (`bPlayerViewportRelative=true`) trước khi đổi sang canvas, tránh lệch PIE viewport offset.

Sau khi ghi READY, bàn giao quyền tích hợp `IDFrontEnd.*`, `IDController.*`, `IDFrontEndTests.cpp` cho lane 11.
