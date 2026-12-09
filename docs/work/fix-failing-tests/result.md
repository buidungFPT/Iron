# Kết quả sửa 3 automation test — 2026-12-09

## Kết quả
- `Scripts/build.sh`: exit 0.
- `Scripts/test.sh`: exit 0; toàn bộ **79/79 Success**, 0 fail, 0 notRun, 0 inProcess. Report phân loại 73 succeeded + 6 succeededWithWarnings.
- Cả `IronDawn.Demo.CombatPresentation`, `IronDawn.FrontEnd.Deployment`, `IronDawn.Match.DeploymentLedger` đều Success.

## Nguyên nhân và thay đổi

### FrontEnd.Deployment
`AIDController::DeployFromFrontEnd` yêu cầu `GetCombatBuild` thành công cho tất cả 5 bay. Profile mặc định chỉ trang bị 3 bay, hai bay còn lại là INDEX_NONE và không có weapon (được xác nhận từ LoadProgress và Normalize inventory). `GetCombatBuild` từ chối bay trống đúng thiết kế, nên deploy trả false trước ResetRound/ConfigureMatch; các lỗi showroom, pause, snapshot, input và redeploy là hệ quả.

Sửa `Source/IronDawn/IDController.cpp`, hàm `DeployFromFrontEnd`: bỏ qua bay không trang bị khi tạo roster. Vẫn từ chối build lỗi ở bay đã trang bị và vẫn bắt buộc build được chọn hợp lệ. Không sửa test frontend. Warning thiếu file save GUID là lượt tạo profile test mới, không phải nguyên nhân deploy thất bại.

### Match.DeploymentLedger
`AIDBotController::Tick` chỉ gọi ActivateAbility khi shield dưới 25%, dù chassis 0 có ability Repair hull (`AIDRobot::ServerAbility_Implementation`). Test triển khai chassis 0, giảm hull xuống 30% nhưng shield vẫn đầy: AI không bao giờ gọi ability sửa hull.

Sửa `Source/IronDawn/IDBotController.cpp`, hàm `Tick`: chassis 0 kích hoạt ability khi hull dưới 35%; các chassis khác giữ điều kiện shield hiện tại và giữ cooldown gate. Không sửa test ledger; không sửa IDRobot hoặc model/animation RONIN.

### Demo.CombatPresentation — lý do sửa test
Test yêu cầu đầy đủ geometry nhưng không thiết lập quality, nên phụ thuộc cấu hình máy. `AIDCombatVisual::Create` chủ động trả nullptr cho hiệu ứng dưới 0.5s ở quality 0; `SpawnImpact` chủ động bỏ splash ở quality <=1. Các assertion muzzle, impact, beam/rocket và shield vì vậy không đúng với mọi quality; đây không phải lỗi spawn/cap.

Sửa `Source/IronDawn/IDDemoTests.cpp`, hàm `FIDCombatPresentationTest::RunTest`: đặt quality 3 trong phạm vi test bằng cached GameUserSettings; TGuardValue khôi phục nguyên vẹn FQualityLevels (kể cả custom) khi thoát. Không ApplySettings/SaveSettings, không đổi config lưu trên máy. Giữ toàn bộ assertion và hành vi quality trong game.

## Kiểm chứng
1. Trước sửa: chạy UnrealEditor-Cmd với `Automation RunTests IronDawn,Automation Quit`, các tham số như context.md. Exit 255; 76 đạt, đúng 3 test mục tiêu fail với các assertion đã bàn giao. Log: `/tmp/irondawn-before.log`.
2. Sau sửa: `Scripts/build.sh > /tmp/irondawn-build.log 2>&1` — exit 0, compile 3 file và link thành công.
3. `Scripts/test.sh > /tmp/irondawn-after.log 2>&1` — exit 0, gồm native match rules và toàn bộ automation IronDawn. Đọc `/home/hiepcao/IronDawn/Saved/TestReports/index.json`: 79 state Success; 73 succeeded, 6 succeededWithWarnings, failed/notRun/inProcess đều 0.
4. Rà diff với bản sao trước sửa: chỉ 3 file source nêu trên thay đổi. Patch đối chiếu: `/tmp/irondawn-fix-diff.patch`. Workspace không phải Git repo; không commit/push, không hoàn tác thay đổi có sẵn.

## Vấn đề còn lại
Không còn test fail. Kiểm chứng bằng NullRHI không xác nhận chất lượng hình ảnh thực tế; editor đang mở cần mở lại để nạp thư viện mới. Không sửa HUD, IDFrontEnd.cpp/RONIN, IDRobot, IDHangarDisplay hoặc animation.
