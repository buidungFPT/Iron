# Lane 1 result

## SHA256 trước sửa
- IDFrontEnd.h `6349b5c59badc850b93d24095a7a7cdb41b0ca774c81c7c9c8205f2e64a7792a`
- IDFrontEnd.cpp `e1be156fde19fbc898ceb5ab054e4b5b54fc702e74fead02dbda43dbbab6af93`
- IDController.h `bbe9dfd702a785495a7b36665e1c902ce70f04741d40c41ce43a6cb57cd2c73e`
- IDController.cpp `08495577c9246e2fb93c6d24ee953332a79038057c13d3911f215a9224ba8206`
- IDFrontEndTests.cpp `83985ffcd5349926f58f6f4ceb46125a33cf6369a432d29f9f312c5efc0330d6`

## Thay đổi
- Sửa nguyên nhân C1: projection dùng tọa độ tuyệt đối gây lệch hit test khi PIE có viewport offset; chuyển sang viewport-relative.
- Thêm `IDHangarCamera.h/.cpp`: orbit, pitch, zoom, inertia, blend thuần, giới hạn theo V1–V3.
- Thêm `IDHangarCameraTests.cpp`.

## Kiểm chứng
Chưa chạy build/test; cần chạy tuần tự bằng khóa chung trước bàn giao.

## Còn lại
Tích hợp input Slate kéo/chụm và blend runtime đầy đủ cần lane 11 nối vào UI; API đã công bố.

Build/test đã chạy dưới `flock /tmp/irondawn-lobby-parity.lock`: build dừng ở lỗi có sẵn ngoài phạm vi lane 1 (`IDUIBadge.cpp` thiếu `Widgets/Layout/SOverlay.h`; `IDUIWidgetTests.cpp` gọi API không tồn tại). `IDHangarCamera.cpp`, `IDHangarCameraTests.cpp`, `IDController.cpp` đã compile thành công trước các lỗi lane khác.
