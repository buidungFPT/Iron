# Gameplay implementation — target selection

Đã tạo đúng phạm vi:

- `/home/hiepcao/IronDawn/Source/IronDawn/IDTargetingComponent.h`
- `/home/hiepcao/IronDawn/Source/IronDawn/IDTargetingComponent.cpp`
- `/home/hiepcao/IronDawn/Source/IronDawn/IDTargetingTests.cpp`
- `/home/hiepcao/IronDawn/docs/work/demo-delivery/gameplay-result.md`

## Hành vi

UIDTargetingComponent replicate SelectedTarget và automatic flag; chỉ server thay đổi selection. Tick 0.15s kiểm tra owner sống, target tồn tại/sống/khác team, nằm trong range vũ khí và FOV ngang camera, có LOS từ góc nhìn owner. Controller GetPlayerViewPoint được ưu tiên; fallback camera component, cuối cùng actor eyes. Player camera manager cung cấp FOV nếu có.

Auto giữ target hiện tại miễn còn hợp lệ; mất target thì chọn target gần tâm ngắm nhất, tie theo khoảng cách rồi actor-name order. Manual CycleTarget dùng thứ tự actor name ổn định trên authority, wrap và lọc toàn bộ điều kiện; RPC không nhận target do client chỉ định. SetAutomatic(false) ngăn reacquire tự động nhưng giữ lock hợp lệ và vẫn cho cycle. Owner chết/mất target không để lock treo. Selection chỉ là thông tin hỗ trợ; không tự đổi rotation hay gây damage.

## Hook cho coordinator

1. IDRobot.h forward declare UIDTargetingComponent; thêm component UPROPERTY VisibleAnywhere và getter, hoặc HUD dùng FindComponentByClass.
2. IDRobot.cpp include IDTargetingComponent.h; constructor `Targeting = CreateDefaultSubobject<UIDTargetingComponent>(TEXT("Targeting"));`. Component tự bật replication và tick; không cần gọi RefreshSelection trong Robot Tick.
3. Robot wrapper `CycleTarget` gọi `Targeting->CycleTarget()` để bind input; HUD gọi API đó cho nút mobile. Nếu cần toggle auto, gọi SetAutomatic(bool).
4. HUD getter trả AIDRobot* để đọc tên, Health/MaxHealth/Shield và vẽ lock marker. Null là không có target; không giữ raw pointer cũ qua frame.
5. Guided lock integration phải vẫn kiểm tra actual shot range/FOV/LOS; component không thay collision validation. Không tự coi lựa chọn lock là quyền xuyên cover. Nếu coordinator muốn bắn guided vào selected thay vì dot auto hiện có, dùng selected hợp lệ ở fire time và giữ fallback hiện hành khi null.

## Test đã viết / trạng thái

Automation `IronDawn.Targeting.SelectionLifecycle`: fixture world với owner + friendly/dead/behind/two visible enemies, camera cố định, tường collision thật. Kiểm tra auto center acquisition, persistence khi target khác tốt hơn, deterministic cycle+wrap, mất range/team/death, occlusion và manual không xuyên cover, cover removal, FOV invalidation, auto off/manual cycle, owner death, target destruction và replication flag.

**Chưa build/chạy automation**, theo yêu cầu chỉ coordinator chạy để tránh race module/commandlet. Đã rà source API, component replication declaration, world fixture và giới hạn file. `git status --short` xác nhận metadata hiện không phải Git repo; không commit/push/reset. Không sửa Robot/HUD/config/assets.

## Giới hạn

Đây là chọn mục tiêu demo, chưa bao gồm Stealth/Blind, lock-on charge timer, weighted preferences UI, target-specific status HUD hay client replication multi-process test. Actor-name order ổn định trong một server world, không cam kết cùng thứ tự giữa các trận với spawn-name khác. Server dùng góc nhìn controller nên trên mạng cần kiểm chứng camera transform/FOV thực tế với hai client. Trace dùng ECC_Visibility theo combat hiện có. Hệ thống không tự chặn selection sau match end (owner alive vẫn chọn); coordinator có thể ẩn HUD lúc match end, combat CanAct đã chặn bắn.


## Regression diagnosis / fixture correction (07/12)

Đã đọc chọn lọc Saved/TestReports/index.json bằng utf-8-sig (report có BOM), đối chiếu 4 error messages SelectionLifecycle và /tmp/irondawn-demo-tests.log. Log hiện có phần run khác nên report là bằng chứng failure chính; chưa chạy lại engine.

Nguyên nhân là hình học/collision fixture, không phải requirement persistence hoặc cycle:

1. Khi First chuyển tới (1800,-500), tia từ camera (0,0) đi qua x=1100 ở y≈-305.6. Friendly capsule đặt (1100,-350) bán kính85 che đúng LOS đó (lệch khoảng44cm). Server phải bỏ First; assert “still valid” lúc đó không có tiền đề đúng. Dời friendly tới y=-750, dead fixture tới y=750: cả hai vẫn ở phía trước/trong FOV, nhưng không cản hai enemy của bài persistence/cycle.
2. Second sau khi set Health=0 vẫn có capsule collision ở (1600,0), cùng vị trí First khi First quay lại. Set Health trực tiếp không chạy TakeDamage death cleanup (runtime tắt actor collision). Điều này làm First bị che bởi fixture xác chết, gây reacquire/manual failures. Fixture nay tắt collision khi set health0 cho cả dead ban đầu và Second.
3. Thêm assertion LOS thực tế cho First/Second trước persistence/cycle và sau tắt wall, để lỗi bố trí fixture lộ rõ. Assertions gameplay gốc vẫn giữ nguyên, không nới FOV/range/LOS, không bỏ cycle/invalid checks; component runtime không đổi.

File sửa thêm: IDTargetingTests.cpp và gameplay-result.md. Chỉ kiểm tra source + tính hình học; chưa build/test engine theo yêu cầu serial của coordinator. Coordinator cần chạy lại IronDawn.Targeting.SelectionLifecycle.
