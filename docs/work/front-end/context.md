# Giao diện mở game / 2026-12-07

Mục tiêu: mở game có màn hình bắt đầu, hồ sơ pilot local, Hangar dùng model 3D thật và nút Ra trận. User đã yêu cầu triển khai cả luồng sau khi xem ba màn hình đề xuất. Không kết nối tài khoản online.

Thiết kế: Slate có sẵn trong Build.cs, màu nền navy/đen, cam cho hành động chính, cyan thông tin. Scale thiết kế 1280x720. Hồ sơ tên pilot lưu thêm vào save progression hiện có; giữ tương thích save cũ. Hangar chọn 3 lớp, 5 bay, nâng cấp và đổi vũ khí tương thích. Cài đặt đồ họa bằng GameUserSettings. Menu dùng camera nhìn robot thật trong map Arena; tạm dừng standalone, không thay đổi luồng client/server.

Phạm vi: IDFrontEnd.{h,cpp} mới; IDController kết nối vòng đời/UI/camera; IDHUD bỏ vẽ khi frontend mở; IDProgression thêm tên; automation tests; README. Không sửa model, combat, arena hoặc weapon catalog. Không commit/push. Không có metadata .git trong workspace.

Hoàn thành khi: build Editor được; test tên lưu/validate, vào menu không chạy trận, ra trận khôi phục camera/input và áp dụng lớp, toàn bộ check Scripts/test.sh đạt. Cần nói rõ nếu không có môi trường render để xác nhận hình ảnh.

Kiểm chứng: bundled DotNet gọi UnrealBuildTool trực tiếp với XmlConfigCache hiện có; Scripts/test.sh NullRHI. Theo dõi /tmp/irondawn-frontend-build.log và /tmp/irondawn-frontend-tests.log. Bản trước sửa ở /tmp/irondawn-front-end-before.
