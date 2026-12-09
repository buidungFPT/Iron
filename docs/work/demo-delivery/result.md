# Kết quả tích hợp combat demo — 07/12/2026

**Kết quả cuối của đợt tích hợp này: Editor build exit 0; Scripts/test.sh exit 0; 19/19 automation đạt (15 success + 4 success with warnings), 0 fail/0 not run. Hash toàn Source/Tests không đổi trong lượt build/test.**

## Thay đổi đã thực hiện trong đợt này
- Component chọn mục tiêu authority, lọc đội/sống/range/FOV/LOS, giữ mục tiêu hợp lệ và cycle phím T/nút cảm ứng; HUD góc khóa, khoảng cách, hull/shield.
- Hiệu ứng muzzle, beam/chain, vệt đạn, impact, shield ripple, splash và robot bị phá hủy: actor local, không collision/navigation/damage, giới hạn 80 actor/world và 12 mesh/actor, tự hết hạn. Shield+splash vẫn hiện lớp nổ.
- Âm thanh procedural nguyên bản cho bắn/trúng/nổ/death, attenuation và giới hạn voice/tần suất; không dùng tài sản trích xuất từ War Robots.
- Robot/projectile truyền ID vũ khí ở thời điểm bắn/va chạm, không lấy lại vũ khí đang trang bị khi nhận cosmetic. Health OnRep trình bày death một lần; dedicated server bỏ cosmetic.
- Nút chọn mục tiêu capture ngón tay đến lúc nhả để không đồng thời xoay camera. Cần thử cảm ứng thật.

## File chính
Source/IronDawn/IDTargetingComponent.h/.cpp; IDTargetingTests.cpp; IDCombatVisual.h/.cpp; IDCombatAudio.h/.cpp; IDDemoTests.cpp; điểm nối IDRobot.h/.cpp, IDWeaponProjectile.h/.cpp, IDHUD.h/.cpp. IDFrontEnd.cpp chỉ đổi tên identifier bị trùng trong unity build; đồng thời phiên UI thêm aim settings và inventory nên diff tổng có thay đổi khác. IDArsenalTests.cpp thêm Engine/DamageEvents.h để không dựa vào thứ tự unity include.

## Kiểm chứng
- Build Editor Linux Development bằng bundled dotnet/UBT: exit 0, compile + link thành công, log /tmp/irondawn-demo-build.log. Dùng khóa /tmp/irondawn-wr-four-sessions.lock khi phát hiện bốn phiên mới.
- Lượt RED trước tích hợp: CombatPresentation fail đúng ở default targeting/fire effect/death effect; sau tích hợp lượt đầu CombatPresentation pass.
- Full automation lượt đầu: 16 tests, 14 pass (3 with warnings), 2 fail. Targeting fail do robot fixture che LOS; đã sửa bố trí fixture và thêm assertion kiểm tra LOS, giữ nguyên thuật toán. Movement.FenrirWalking fail 4.589cm ở tốc độ cao/60FPS; không sửa gait ngoài phạm vi.
- Đã bổ sung regression shield+splash và kiểm actor tự hủy theo timer; CombatPresentation và SelectionLifecycle đạt ở lượt cuối.
- Phiên combat sửa khởi tạo hardpoint trước BeginPlay; phiên UI cập nhật assertion Titan/attachment theo API mới. Movement.FenrirWalking đã đạt trong source cuối, root không sửa gait.
- Lượt cuối dùng shared flock, build + Scripts/test.sh exit 0; 19/19 test đạt. 4 test có warning: ba cảnh báo save test lần đầu chưa tồn tại, một spawn collision trong bài DeploymentLedger kiểm tra từ chối spawn. Không có automation Error.
- Source/Tests SHA trước/sau giống nhau: docs/work/demo-delivery/build-source-sha.json và verification.json. Bản sao báo cáo độc lập: Saved/DemoDeliveryReports/index.json. Log: /tmp/irondawn-demo-final-build.log, /tmp/irondawn-demo-final-tests.log. Đây là kiểm chứng trên snapshot ở thời điểm chạy; các phiên khác có thể tiếp tục sửa sau đó.

## Điều phối và giới hạn
Các phiên mới có source và tài liệu riêng tại docs/work/wr-four-sessions-20261207; root giữ các thay đổi combat nhiều hardpoint/hangar/match/UI của chúng. Đã thử gửi cho phiên UI, progression và movement: tất cả trả active writer -32600. Không coi là đã giao tin thành công; không biết writer sống hay lock cũ. Các agent nội bộ đã bàn giao targeting/visual/audio và hai review tại thư mục này.

Không gọi đây là bản tái hiện War Robots 100%. Số lượng 300 cấu hình vũ khí là catalog nguyên bản hiện có, không bằng 300 asset/cơ chế trích từ bản gốc. VFX dùng primitive opaque, chưa Niagara/production art; beam là pulse. Âm thanh đã code nhưng chưa nghe; NullRHI/nosound không kiểm chứng hình/âm. Chưa xác nhận mobile thật, client/server nhiều tiến trình, Shipping/cook/store, matchmaking/backend/payment. Thông số là thiết kế prototype IronDawn. Không commit/push/deploy.
