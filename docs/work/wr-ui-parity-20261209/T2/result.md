# T2 — Camera sảnh

## SHA-256 trước sửa

- `bbe9dfd702a785495a7b36665e1c902ce70f04741d40c41ce43a6cb57cd2c73e`  `Source/IronDawn/IDController.h`
- `534c2e3189d2ecfdc7b16a2a690338c1a872c4c5686b08c070460017cead7de6`  `Source/IronDawn/IDController.cpp`
- `4cbdcce151ef60ef7f91e9fb35ae33d85df0040adc3b48fe4b152b972d6984bb`  `Source/IronDawn/IDHangarCamera.h`
- `d03e2750cf9faffb3d675b14cd63570148f85ff31dd32c35f76e14d023d751f2`  `Source/IronDawn/IDHangarCamera.cpp`
- `abf49a46288505652b4bf64c8f3205129875dfe4a9a742b595375df209069742`  `Source/IronDawn/IDHangarCameraTests.cpp`

Đã đọc camera controller/display và test front-end; chỉ sửa vùng camera. Không build Unreal, commit/push.

## Đã sửa

- Source/IronDawn/IDController.h/.cpp: API Slate; blend focus 0,5s; orbit, inertia, zoom; overview pan tự trả về. Core ticker chạy ngoài world tick; cập nhật camera cache khi pause; gỡ ticker và phục hồi cờ camera khi DestroyHangar. Chỉ thêm/sửa vùng camera sảnh.
- Source/IronDawn/IDHangarCamera.h/.cpp: OrbitTransform và ClampOverviewYaw.
- Source/IronDawn/IDHangarCameraTests.cpp: viết test trước triển khai helper: IronDawn.HangarCamera.OrbitTransform (distance, nhìn pivot, drag 360°), .Blend (0/0.5/1 cả location/rotation), .OverviewPan (±12°). Giữ test .Math.
- docs/work/wr-ui-parity-20261209/T2/api.md: chữ ký, đơn vị, vòng đời gesture, tích hợp T4 và lưu ý test.

## Kiểm chứng và rủi ro

- Không chạy Build.sh, UnrealEditor hoặc automation Unreal theo yêu cầu; chưa xác nhận compile/runtime trên UE 5.4. TDD chỉ đạt thứ tự viết test trước code, chưa chạy red/green.
- git diff --check không dùng được: thư mục không phải Git worktree. Rà source trực tiếp và kiểm tra tĩnh API/test/cleanup bằng Python.
- Test front-end sẵn có assert vị trí ngay sau điều hướng sẽ cần chờ blend hoặc gọi instant khi kiểm tra framing. Không sửa IDFrontEndTests.cpp vì ngoài phạm vi; báo rõ cho bên Kiểm thử/T4.
- Cần kiểm thử runtime: pan/orbit trong paused viewport, projection cùng camera cache, chuyển focus liên tiếp và deploy/endplay không còn ticker.
