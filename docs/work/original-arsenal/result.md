# Bàn giao kho vũ khí

Đã tạo 300 StaticMesh Unreal có thể trang bị: 30 họ hình dáng/cơ chế × 5 cỡ gắn × Standard/Overdrive. 180 cấu hình cho robot thường và 120 cho Titan. Đây là bộ vũ khí gốc low-poly, không phải tải hoặc sao chép 300 model War Robots. Danh mục tên/thông số ở catalog.md; hình tổng quan ở models-contact-sheet.png; cách dùng và giới hạn ở README.md.

Trong game: H → ARSENAL / 300 → chọn Light/Medium/Heavy hoặc Beta/Alpha khi đã thành Titan → Standard/Overdrive → EQUIP. Có 5 trang mỗi bộ lọc. Lựa chọn được server kiểm tra, tự nạp đạn và cập nhật mesh; bot được phân phối các vũ khí khác nhau. Có đạn bay, dẫn hướng, mortar, hitscan/tia, điện lan và các hiệu ứng chiến đấu. Tích hợp giữ nguyên hull robot được nhập bởi phiên khác, hiện vũ khí gốc riêng trên hull đó. Chưa lưu vũ khí qua lần redeploy.

## Kiểm chứng đã thực hiện

- Build Unreal Editor Development thành công, exit 0; log /tmp/irondawn-arsenal-build.log. Script build mặc định vướng chmod engine read-only; dùng bundled dotnet/UnrealBuildTool với XML cache tạm, không sửa engine.
- Nạp lại trong tiến trình Unreal mới đủ 300/300 StaticMesh; kiểm tra bounds, 2 slot material và navigation. models-verified.json và models-result.md chứa chứng cứ.
- Bộ test riêng IronDawn.Arsenal: 3/3 đạt, exit 0; Saved/ArsenalTestReports/index.json; /tmp/irondawn-arsenal-targeted-tests.log. Test kiểm tra 300 ID và mount/cycle, asset chính xác của 180 vũ khí robot và 120 Titan, damage/shield/friendly fire, projectile contact/homing/gravity, thin-wall blast occlusion, EMP/root expiry, burn refresh và drain cap.
- Lượt full cuối `Scripts/test.sh -UDPMESSAGING_TRANSPORT_ENABLE=false`: 11/11 test đạt, exit 0; native match rules cũng đạt. Log /tmp/irondawn-arsenal-tests.log; Saved/TestReports/index.json. Lượt trước từng thất bại ServerMatch vì test trừ 15 ticket chưa theo luật timed hold mới; phiên làm việc khác đã đồng bộ test và thêm TimedDesert, không phải arsenal sửa luật trận. Tắt UDP messaging chỉ ở tham số test do sandbox không cho mở socket, không đổi cấu hình sản phẩm.
- Review độc lập phát hiện vũ khí bị ẩn trên imported hull và blast trace xuyên tường mỏng; đã sửa và bổ sung regression checks. runtime-review-final.md xác nhận fix từ đọc source.
- Đã xem ảnh Blender của 30 silhouette, chưa chạy game có dựng hình hoặc kiểm tra mạng nhiều client/mobile cook. VFX tia vẫn là debug draw Development; chưa phải VFX/audio Shipping. Art chưa có animation/LOD/UV texture authored. Balance cần playtest.

## File/phạm vi

Catalog: Source/IronDawn/IDWeaponCatalog.h/.cpp và IDWeaponCatalogTests.cpp.
Runtime: Source/IronDawn/IDRobot.h/.cpp, IDWeaponProjectile.h/.cpp, IDHUD.h/.cpp, IDArsenalTests.cpp.
Tích hợp test model: IDIntegrationTests.cpp chỉ bổ sung nhận diện attachment Cannon riêng, giữ kiểm tra hull model nhập.
Cook: Config/DefaultGame.ini thêm đúng /Game/Weapons/Original.
Model: Content/Weapons/Original (300 meshes + 2 materials), Scripts/Arsenal (generator, 300 FBX và kiểm chứng).
Không sửa model nguồn/asset robot nhập hoặc Scripts/Models. Không sửa IDGameMode hoặc luật ticket. Không commit/push.

Git status không khả dụng vì metadata .git được cung cấp không tạo thành repo hợp lệ. Diff các file parent so với bản đầu task lưu tại thư mục bàn giao; có cả phần imported hull đồng thời của phiên khác, không nhận đó là thay đổi của arsenal.
