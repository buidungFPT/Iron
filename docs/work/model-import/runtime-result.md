# Gắn model vào gameplay

- Assault: Scorpion, Scout: Hawk, Heavy: Cryptic Fenrir, Titan: Kid.
- Constructor giữ reference asset để cook; OnRep_Appearance chọn model cho server/client. Capsule collision giữ nguyên; mesh không có collision.
- Fit model theo bounds, chân ở đáy capsule, chiều cao thường 260 cm và Titan 330 cm. Texture gốc được giữ. Các hình khối cũ chỉ hiện nếu thiếu asset.
- Thêm integration test ImportedRobotAppearance: đổi 3 loadout, biến Titan, kiểm tra model/texture/chiều cao/vị trí chân/collision và ẩn placeholder.
- Source đã đổi: IDRobot.h/cpp, IDIntegrationTests.cpp. Giữ thay đổi kho vũ khí đồng thời của phiên khác; chuyển lookup mesh vũ khí trước nhánh ẩn placeholder để không bỏ mất cập nhật trang bị.
- Sửa tên tham số OutLifetimeProps trong IDWeaponProjectile.cpp để macro replication biên dịch được (lỗi chặn build của source đang được cập nhật đồng thời).
- Build dự án chính thành công: /tmp/irondawn-model-runtime-build.log.
- Test chính: bash Scripts/test.sh; kết quả Saved/TestReports/index.json; log /tmp/irondawn-model-runtime-tests-main.log.
- Thử render screenshot bị chặn tại SDL khởi tạo màn hình trong môi trường công cụ; chưa xác nhận hướng nhìn hoặc hình ảnh render thực tế. Animation bước đi chưa có.
- Không commit/push. Cần khởi động lại Editor để nạp module C++ mới.
