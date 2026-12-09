11f9d67e4b109e5ba48a3040fd57e6f9206d03545c3e5c8716cf601f3b640666  Source/IronDawn/IDBotController.h
1a895bed724d5df1aa4ad63c164e506c140cf4aecb8d53acb5f9c477174fd303  Source/IronDawn/IDBotController.cpp

## Đã triển khai
- Thay AI bot bằng utility target scoring (khoảng cách, máu, LOS, trạng thái tấn công), hysteresis và reaction delay.
- Thêm aim smoothing bằng `RInterpTo`, sai số giảm theo thời gian; bot chỉ gọi `SetControlRotation`, không gọi `SetActorRotation`.
- Thêm strafe, giữ khoảng cách, retreat khi máu thấp/reload, ability/module/orbital có cooldown guard, beacon assignment theo chỉ số và fallback navmesh khi kẹt.
- Tạo `IDBotTests.cpp` với các test `IronDawn.Bot.*` cho scoring, hysteresis, aim error và beacon assignment.

## Kiểm chứng
- Đã kiểm tra tĩnh không còn `SetActorRotation` trong `IDBotController.cpp`.
- Không build Unreal theo yêu cầu; test sẽ do pipeline kiểm thử build/chạy.

## Cần playtest
- Cân chỉnh strafe, reaction/aim error, retreat và beacon priority trên map thật; xác nhận navmesh path point và hành vi TeamDeathmatch theo cụm.
