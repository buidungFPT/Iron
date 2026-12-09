# Review integration combat mới

Snapshot 07/12/2026, so với `/tmp/irondawn-demo-before/IDRobot*`, `IDWeaponProjectile*`, `IDHUD.cpp`. Chỉ đọc code; không sửa source, không build/editor/test. Không review/đổi gait hoặc environment ngoài scope. Không thấy blocker compile rõ ràng từ đọc API/include/UFUNCTION, nhưng chỉ build UHT/C++ của coordinator mới xác nhận được.

## Findings cần xử lý

1. **P2 — Splash vào shield mất hoàn toàn tín hiệu explosion dù server vẫn gây AoE.** `Source/IronDawn/IDRobot.cpp:392`–394 đặt `bShieldHit` khi trực tiếp trúng mục tiêu còn shield và truyền cả radius; `Source/IronDawn/IDCombatVisual.cpp:152` định nghĩa `bBlast = Radius > 0 && !bShield`, dòng 164 return sau shield shell. Kết quả rocket nổ vào shield chỉ thấy shell nhỏ, trong khi vòng damage ở Robot:402 vẫn chạy và audio vẫn là explosion. Fix tối thiểu: render splash độc lập shield ripple (không return trước splash khi Radius>0), hoặc root gửi hai lớp cosmetic riêng. Test: rocket có splash vào robot shield, mục tiêu thứ hai gần đó chịu damage và vẫn có explosion visual, shield ripple còn hiển thị.

2. **P2 — Mobile NEXT TARGET nhận gesture nhìn camera ngay khi giữ/ngón tay lệch.** `Source/IronDawn/IDHUD.cpp:68` đặt button trong vùng x1000..1250, y306..348; touch-look handler có sẵn ở HUD:30 nhận mọi touch x>400,y150..490 từ frame thứ hai. Button mới vì vậy cycle ngay frame đầu rồi cùng ngón tay kéo camera, có thể khiến lock mới ra khỏi FOV và tự đổi/mất mục tiêu. Fix nhỏ: loại các hit rectangles của control (ít nhất NEXT TARGET) khỏi look gesture, hoặc capture touch theo vùng ngay từ touch-down. Test trên touch: chạm/giữ NEXT TARGET với jitter vài pixel không xoay camera; vùng look ngoài button vẫn hoạt động. Đây là xung đột mới với touch handler cũ, không yêu cầu viết lại input.

## Những điểm đã đối chiếu đúng

- `IDRobot.h:117`–118 và implementation :498/:503 khớp chữ ký RPC; shot và impact đều truyền ID snapshot, không còn tra GetWeaponDefinition tại lúc nhận cosmetic. Projectile giữ DefinitionId và Gun snapshot; đổi súng trong lúc bay không làm impact chuyển màu/profile theo súng mới.
- FireWeapon :459 chỉ gọi muzzle event cho projectile deliveries, vì SpawnShot(false) không vẽ full laser cho Projectile/Guided/Artillery. `IDWeaponProjectile.cpp:89`–97 sample .07s và giới hạn segment <3000cm; không dùng destination xa để vẽ trail. Init/OnRep_Appearance reset LastTrailPoint, tránh vệt từ origin map.
- Hitscan vẫn trace từ muzzle, guided vẫn sweep server, chain vẫn LOS mỗi jump. Targeting có RefreshSelection trước aim; đường đạn không bỏ trace để damage xuyên cover. Không thấy regression LOS trực tiếp trong diff mới.
- `IDRobot.cpp:508`–513 dùng bDeathPresented tách khỏi bDeathHandled, tránh death local trùng khi callback health lặp. Authority gọi OnRep thủ công chỉ một lần trong TakeDamage, client nhận qua replicated Health; actor effect tách khỏi pawn nên sống hết lifespan riêng. Không khẳng định đã thử network packet loss/late relevance.
- Audio fire chỉ Pellet==0, chain bounce không phát shot sound; impact vẫn per-hit (có giới hạn bên utility audio cần test stress riêng).
- `MulticastShot/Impact` unreliable có thể mất transient, đúng giới hạn demo; death Health là replicated state nên không phụ thuộc RPC unreliable. Cosmetic helpers chặn dedicated server; tác dụng damage không phụ thuộc cosmetic spawn thành công.
- HUD chiếu target world point, chia Scale một lần rồi Rect nhân Scale, không thấy double scale mới. Nhãn target lấy từ selected replicated component, không chỉ vẽ object tùy ý từ input client.

## Giới hạn / kiểm chứng coordinator cần giữ

Không có bằng chứng chạy game/build từ lane review. Cần build, automation snapshot-ID/death-once/cap/cleanup và client smoke test thực tế. Một số giới hạn đã có trong lane bàn giao: beam là pulse .1s, global actor cap có thể drop cả death/impact, smoke opaque, status continuous chưa có. Không nâng chúng thành regression mới của root. Death pawn client không tắt collision trong OnRep như authority; hành vi collision trước đây vốn chưa mirror, nếu kiểm tra client camera/trace thấy vấn đề thì xử lý có test riêng, không quy là thay đổi mới của diff này.

Chỉ ghi `/home/hiepcao/IronDawn/docs/work/demo-delivery/integration-review.md`.

## Trạng thái xử lý follow-up

Finding 1 đã sửa trong IDCombatVisual.cpp: bBlast dựa Radius>0, ưu tiên lifespan .85s, shield ripple chỉ return sớm khi không có splash. Splash+shield = 9 pieces, direct shield = 2 pieces/.3s; vẫn cap12. Chưa build/render; root thêm regression test. Finding 2 root đang xử lý capture ngón tay, lane này không sửa HUD.

## Re-review TargetTouch và regression mới

Đọc lại riêng IDHUD.h/.cpp và IDDemoTests.cpp theo yêu cầu, không sửa/build. **Không thấy blocker mới trong các fix này qua đọc source.**

- `IDHUD.h:18`, `IDHUD.cpp:26`–33: TargetTouch được gán theo hit rectangle tại touch-down, giữ capture theo từng finger dù kéo ra ngoài nút, chặn cả look/move/fire cho finger đó, reset khi release. Rectangle 1000..1250/306..348 khớp NEXT TARGET tại dòng 72. Click vẫn thêm một lần trên rising edge, nên giữ không cycle lặp. Finding 2 được giải quyết về logic; cần thử thiết bị để xác nhận input platform thực tế.
- `IDDemoTests.cpp:68`–74: regression shield/splash gọi API thật, so geometry count và lifespan, sẽ fail phiên bản trước fix (cùng hai pieces và .3s), phù hợp để ngăn tái phát. Có thể tăng độ chặt bằng assert shield-only==2 và lifespan blast gần .85 nhưng hiện tại đã bắt đúng regression, không là blocker.
- `IDDemoTests.cpp:77`–80: tăng GFrameCounter để TimerManager không bỏ qua do tick trùng frame, Tick(0) chuyển pending timers rồi Tick(2) vượt tất cả lifespan<=1.5s, count0 kiểm tra việc auto-destroy thật thay vì chỉ đọc GetLifeSpan. TGuardValue khôi phục global frame counter sau đoạn kiểm tra. World/context được dọn cuối test. Đây là kiểm tra timer cleanup, không phải bằng chứng shader/render/audio hoặc packet-loss.
- Chưa chạy regression; kết quả pass/fail thực tế phải lấy từ build/automation của coordinator. Không chạm walking/source ngoài phạm vi, chỉ nối nhận xét này vào file review.
