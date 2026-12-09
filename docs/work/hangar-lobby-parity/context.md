# Bàn giao 11 phiên: sảnh Hangar mobile IronDawn

Ngày: 2026-12-09. Điều phối: phiên Claude Code `irondawn-5e` (agent chính). Các phiên Codex không nhắn được cho nhau: mọi trao đổi qua file trong thư mục này; câu hỏi cho agent chính/user ghi vào `lane-N/questions.md` và báo user.

## Mục tiêu
Hoàn thiện sảnh chính (Hangar) kiểu game robot mobile: bố cục, chức năng, tương tác camera và hiệu ứng đầy đủ như danh sách trong `lobby-inventory.md` (cùng thư mục — đọc trước). Cơ chế/chức năng/vị trí nút theo quy ước thể loại; **hình thức là của IronDawn**.

## Ràng buộc bắt buộc (mọi phiên)
- **Không sao chép nhận diện War Robots**: không dùng tên tiền Au/Ag/Pt, tên robot/vũ khí/sự kiện của họ, icon, ảnh, âm thanh, font, bảng màu hay trang trí trích/vẽ lại từ game đó. Icon vẽ bằng Slate (`SIDIcon` trong `IDFrontEnd.cpp` là ví dụ) hoặc asset tự sinh. Bảng màu IronDawn: nền #101820, panel #1A2630, chữ #EBEEF0, chữ phụ #A8B5BD, cam #F6B844/#F59C29, xanh #70B8C4. Tiền: CR (Credits, đã có), **Core** (cao cấp), **Token** (mở theo cấp).
- Không `git commit/push` (dự án không có git hợp lệ). Không đọc/in secret. Không thao tác phá hủy. Không xoá/hoàn tác thay đổi của phiên khác.
- Không có git → **trước khi sửa file có sẵn**, ghi `sha256sum` của file vào `lane-N/result.md`; liệt kê mọi file tạo/sửa.
- **Chỉ sửa file trong phạm vi của mình** (bảng dưới). Cần thay đổi file của phiên khác → ghi yêu cầu (chữ ký hàm, lý do) vào `lane-N/api.md` mục "Yêu cầu gửi lane X"; chủ file đọc `api.md` của các lane khác mỗi khi bắt đầu một bước và thực hiện.
- **Source luôn build được**: chỉ lưu trạng thái compile được; không để file dở dang làm hỏng build của 10 phiên khác. Lỗi build ở file không thuộc mình → không sửa, ghi vào `questions.md`, chờ/thử lại.
- **Build/test tuần tự bằng khóa chung** (không chạy UnrealEditor-Cmd/Build song song):
  `flock /tmp/irondawn-lobby-parity.lock bash -lc 'cd /home/hiepcao/IronDawn && bash Scripts/build.sh && bash Scripts/test.sh'`
  Chỉ chạy test của mình khi lặp: thay `bash Scripts/test.sh` bằng lệnh UnrealEditor-Cmd trong `Scripts/test.sh` với `RunTests IronDawn.<Nhóm>`; log ra `lane-N/` (không in log dài).
  Lệnh import asset bằng Unreal Python commandlet cũng phải chạy trong khóa này.
- Unreal Editor của user có thể đang mở: build vẫn chạy được; nhắc user mở lại Editor để thấy thay đổi. Không tự tắt Editor của user.
- Mobile: mọi hiệu ứng nặng (hạt, đèn động, bóng) phải giảm/tắt theo `UGameUserSettings::GetOverallScalabilityLevel()` (0–1 tắt/giảm).
- **World bị pause khi ở sảnh** (`AIDController::OpenFrontEnd` gọi `SetPause(true)`). Mọi thứ cần chuyển động ở sảnh phải chạy được khi pause: `PrimaryActorTick.bTickEvenWhenPaused=true` / `SetTickableWhenPaused(true)` cho component, hoặc điều khiển từ Slate `Tick`. Material dùng node Time phải bật Ignore Pause / dùng tham số do code cập nhật.
- TDD: viết automation test trước (`IMPLEMENT_SIMPLE_AUTOMATION_TEST`, tên `IronDawn.<Nhóm>.<Tên>`, flag `EditorContext|EngineFilter`), thấy fail, rồi code. Không viết test hình thức cho thay đổi thuần hình ảnh; nhưng logic (toán camera, ví, nhiệm vụ, hẹn giờ, lưu trữ) phải có test.
- Giao tiếp, UI text: tiếng Việt.

## Hiện trạng (đọc source, 2026-12-09)
- UE 5.4.4, module `Source/IronDawn`. Build `Scripts/build.sh`, test `Scripts/test.sh` (22 test pass), chạy `Scripts/play.sh` (máy GTX 1650 4GB: chạy game khi Editor mở có thể lỗi hết VRAM).
- Front-end Slate: `IDFrontEnd.h/.cpp` (`SIDFrontEnd`, màn Welcome/Profile/Hangar(sảnh)/Detail/Settings; `IDLobbyScale`; layout tham chiếu 1280x720 trong `SDPIScaler`; icon `SIDIcon`; hotspot chạm robot = `SCanvas` + `BayLayout()` chiếu `ProjectHangarBay`).
- `IDController.h/.cpp`: `OpenFrontEnd` spawn `AIDHangarDisplay` tại (0,0,8000) + `HangarCamera` (FOV 50); `FocusHangarBay(-1|bay)` đặt camera tức thì; `ProjectHangarBay`; `DeployFromFrontEnd` hủy sảnh.
- `IDHangarDisplay.h/.cpp`: sàn/tường/5 bệ/vòng sáng (`BuildStage`), robot từng bay (`RebuildBay`, model fit bằng `IDRobotVisuals::FitModel`, súng theo `GetCombatBuild`), `SetSelectedBay`, `GetOverviewCamera/GetBayCamera/GetPadTop/GetRobotTop`.
- `IDProgression.h/.cpp` (+`IDProgressionInventory.cpp`): save local `UIDProgressionSave`: tên, credits, XP/level, 5 slot robot, inventory, `ClaimLocalTask`, `AwardMatchOnce`.
- Âm thanh combat: `IDCombatAudio.cpp` dùng `USoundWaveProcedural` (không cần asset).
- Test mẫu: `IDHangarTests.cpp`, `IDFrontEndTests.cpp` (world test có progression save tạm: `SaveSlotName` + `LoadProgress`, cần `friend` trong `IDProgression.h`).
- **Lỗi mở**: user báo không chọn được robot khác trên bệ ở sảnh (chạy bằng Play in Editor). Chưa rõ nguyên nhân.

## Phân công (quyền sửa độc quyền)
| Lane | Việc (mục trong lobby-inventory.md) | File được sửa / tạo |
|---|---|---|
| 1 | Lỗi chọn robot C1; xoay 360°/zoom V1–V2; camera mượt V3 | `IDFrontEnd.*`, `IDController.*`, `IDFrontEndTests.cpp`; mới `IDHangarCamera.*`, `IDHangarCameraTests.cpp` |
| 2 | Robot idle V4; bệ nâng/đổi robot V5; ô trống trên bệ (phần hiển thị của C3) | `IDHangarDisplay.*`, `IDHangarTests.cpp`, `IDRobotVisuals.*` |
| 3 | Vòng sáng V6, phông nền V7, đèn/hạt V8, trang trí mùa V9 | mới `IDHangarStage.*`, `IDHangarStageTests.cpp`, `Scripts/Hangar/*`, asset `/Game/Hangar/*`, `Assets/Hangar/*` |
| 4 | Âm thanh sảnh V10; nút có hiệu ứng, panel trượt V11 | mới `IDUIAudio.*`, `IDUIButton.*`, `IDUIAudioTests.cpp` |
| 5 | Badge X1, đếm ngược X2 | mới `IDUIBadge.*`, `IDUICountdown.*`, `IDUIWidgetTests.cpp` |
| 6 | Ví CR/Core/Token T2–T4; API dữ liệu cho lane khác (sở hữu robot, bay trống, sự kiện kết thúc trận) | `IDProgression.*`, `IDProgressionInventory.cpp`, `IDProgressionTests.cpp`, `IDInventoryTypes.h`, `IDInventoryCatalog.h`; mới `IDWallet*` |
| 7 | Cửa hàng R5; mua robot/bay trống C3–C4 (logic + màn) | mới `IDShop*`, `IDUIShop*` |
| 8 | Nhiệm vụ ngày R2; Chiến dịch L3 | mới `IDTasks*`, `IDUITasks*` |
| 9 | Hòm tiếp tế L5; ưu đãi L6; banner/sự kiện L2, L4 | mới `IDRewards*`, `IDEvents*`, `IDUIEvents*` |
| 10 | Hộp thư R4; xếp hạng local R3; hồ sơ + vòng XP T1; thông báo độ tuổi L1 | mới `IDMail*`, `IDRanking*`, `IDUIProfile*`, `IDUINotice*` |
| 11 | Tích hợp & nghiệm thu: nối mọi màn/widget vào sảnh, cấu hình build, README | `IronDawn.Build.cs`, `IronDawn.uproject`, `README.md`, `IDHUD.*`; **sau khi lane 1 READY** nhận thêm `IDFrontEnd.*`, `IDController.*`, `IDFrontEndTests.cpp` |

File mới phải dùng đúng tiền tố của lane. Màn hình/feature UI của lane 7–10 là **widget độc lập** (`TSharedRef<SWidget> IDMake<Tên>Screen(...)` hoặc class `SID<Tên>`) kèm callback đóng; không tự sửa `IDFrontEnd.*`. Lane 11 nối vào sảnh.

## Hợp đồng giữa các lane
- **Lane 6 viết `lane-6/api.md` đầu tiên (mục tiêu ≤ bước 1)**: enum tiền `EIDCurrency {Credits, Core, Token}`, `GetBalance/CanAfford/Spend/Grant` (trả bool, không âm, lưu save), mở Token theo cấp, sở hữu robot (`OwnsRobot/GrantRobot`, bay trống `INDEX_NONE`), delegate `OnMatchAwarded(bool bWon,int32 Kills)` và `OnWalletChanged`. Lane 7–10 dùng API này; chưa có thì code theo chữ ký đã công bố trong api.md và chờ.
- Subsystem tính năng (shop, tasks, rewards, mail, ranking) là `UGameInstanceSubsystem` riêng, lưu save slot riêng (tên `IronDawn<Feature>_v1`), có `SaveSlotName` để test dùng slot tạm. Thời gian: đồng hồ máy UTC qua một hàm có thể ghi đè trong test (`TFunction<FDateTime()>` hoặc tham số). Ghi rõ "local, chưa chống gian lận".
- Lane 5 công bố `SIDBadge` (TAttribute<int32> Count, bool dấu "!") và `SIDCountdown` (TAttribute<FDateTime> EndUtc) trong `lane-5/api.md` sớm; lane 7–10 dùng.
- Lane 4 công bố `SIDUIButton` (nút có scale khi nhấn + phát âm thanh) và `IDUIAudio::Play(EIDUISound)`; lane 11 thay nút trong sảnh.
- Lane 3 công bố API dựng sân khấu cho lane 2 (vd. `IDHangarStage::Build(AActor* Owner, const TArray<FVector>& PadLocals, int32 Quality)` + `SetSelectedPad`) trong `lane-3/api.md`; lane 2 thay `BuildStage()` hiện tại bằng API này khi READY.
- Lane 1 công bố API camera (orbit/zoom/blend) cho lane 11; sau READY bàn giao quyền `IDFrontEnd/IDController` cho lane 11.

## Kết quả mỗi lane
Ghi vào `lane-N/`: `result.md` (thay đổi, file + sha256 trước khi sửa, test đã chạy + kết quả, vấn đề còn lại), `api.md` (API công bố + yêu cầu gửi lane khác), `questions.md` (nếu có). Xong phạm vi thì ghi `DONE` vào `lane-N/READY` (READY = bàn giao; vẫn phải ghi rõ test fail/blocker nếu có). Trả user vài dòng tóm tắt + đường dẫn tuyệt đối.

## Nghiệm thu chung (lane 11 + agent chính)
Build exit 0; toàn bộ `Scripts/test.sh` pass; sảnh mở được, chọn robot được, xoay 360°, các nút mở đúng màn; không tham chiếu nhận diện War Robots; hiệu ứng tắt được ở chất lượng thấp. Hình ảnh thật cần user xác nhận trên máy (môi trường agent không chụp được màn hình đáng tin cậy).
