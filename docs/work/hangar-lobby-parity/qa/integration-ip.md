# QA tích hợp sảnh, build và nhận diện

Phạm vi kiểm tra chỉ đọc ngày 2026-12-09. Không build Unreal, không sửa source. `lane-1/READY` đến `lane-10/READY` đều chứa `DONE`, nhưng tài liệu cũ vẫn có mâu thuẫn được ghi dưới đây.

## Bản đồ lối vào từ sảnh (`IDFrontEnd.cpp`)

| Mục inventory | Vị trí/nút hiện tại | Điểm đến hiện tại trong code | Tình trạng |
|---|---|---|---|
| T1 | Thanh trên trái, vòng cấp + tên | `Navigate(EScreen::Profile)` (dòng 347); chỉ hiện số cấp/tên, chưa có vòng XP | Có một phần; thiếu XP ring |
| T2 | Thanh trên, tiền cao cấp + | Không có nút Core/`+` | **Thiếu** |
| T3 | Thanh trên, CR + | Chỉ hiển thị CR, không có nút `+`/earn panel | Có một phần |
| T4 | Thanh trên, Token + khóa | Không có | **Thiếu** |
| T5 | Thanh trên phải, bánh răng | `Navigate(EScreen::Settings)` (370–371) | Có |
| L1 | Cột trái, thông báo tuổi | Không có | **Thiếu** |
| L2 | Cột trái, banner sự kiện | Không có | **Thiếu** |
| L3 | Cột trái, Chiến dịch | Nút `NHIỆM VỤ` gọi `ClaimLocalTask()` trực tiếp, không mở `IDUITasks`/campaign | Chưa đúng màn |
| L4 | Cột trái, sự kiện đếm ngược | Không có | **Thiếu** |
| L5 | Cột trái, Hòm tiếp tế | Không có | **Thiếu** |
| L6 | Cột trái, Ưu đãi | Không có | **Thiếu** |
| L–Xưởng | Cột trái, XƯỞNG | `Navigate(Detail)`, `bArsenal=false` (382) | Có |
| L–Kho súng | Cột trái, KHO SÚNG | `Navigate(Detail)`, `bArsenal=true` (383) | Có |
| C1 | Giữa, bệ robot | Hotspot mỗi bay gọi `SelectBay(I)`; chạm bay đã chọn gọi `Navigate(Detail)` (333–335) | Có; lane 1 camera API đã có |
| C2 | Giữa, tên/cấp robot | `BayMarker(I)` (338); marker hiển thị tên/level | Có; dạng số, chưa phải huy hiệu tròn |
| C3 | Giữa, bệ trống + | Hotspot vẫn dựng cho 5 bay, không có trạng thái trống/`+`/shop | **Thiếu** |
| C4 | Giữa, banner mua robot | Không có | **Thiếu** |
| C5 | Giữa, trang trí mùa | Không có | **Thiếu** (đúng ràng buộc không sao chép WR) |
| R1 | Cột phải trên, RA TRẬN + chế độ | `DeployFromFrontEnd()`; các nút `‹/›` đổi mode (390–406) | Có |
| R2 | Cột phải, Nhiệm vụ | Không có nút độc lập | **Thiếu** |
| R3 | Cột phải, Xếp hạng | Không có | **Thiếu** |
| R4 | Cột phải, Hộp thư | Không có | **Thiếu** |
| R5 | Góc dưới phải, Cửa hàng | Không có; vị trí hiện là `CHI TIẾT ROBOT` → `Detail` (408–412) | **Thiếu/sai điểm đến** |
| X1 | Badge/chấm đỏ | Không có `IDWithBadge` trong `IDFrontEnd.cpp` | **Thiếu** |
| X2 | Đếm ngược | Không có `SIDCountdown` trong sảnh | **Thiếu** |

Các màn `Welcome/Profile/Hangar/Detail/Settings` được chọn trong `Navigate()` (179–199). Các factory lane 7–10 (`IDMakeShopScreen`, tasks, rewards/events, mail/ranking/profile/notice) hiện chưa được gọi từ sảnh.

## Thiếu sót so với `lane-11/integration-plan.md`

- Kế hoạch yêu cầu nối mọi factory lane 7–10, badge/countdown, nút `SIDUIButton` và âm thanh `IDUIAudio`; code hiện vẫn dùng `SButton`/`Action`, chưa gọi các API này.
- Chưa có Core/Token, ví nhiều tiền trên thanh trên; chỉ có CR tĩnh.
- Chưa có Profile XP ring, age notice, events/offers, campaign/tasks screen, rewards crate, ranking, mail, shop.
- Chưa hỗ trợ empty bay (`INDEX_NONE`) và nút `+`/mua robot trong layout; cần đối chiếu thêm deploy/roster với API lane 6.
- `IDHangarStage`/idle/transition đã có API lane 2–3 nhưng chưa thấy wiring trực tiếp từ `IDFrontEnd`; việc kiểm tra runtime chưa thực hiện vì yêu cầu không build.
- Tài liệu cũ `lane-11/questions.md` và `integration-plan.md` vẫn nói lane 1 chưa READY, trong khi `lane-1/READY` hiện là `DONE`; đây là thông tin lỗi thời.

## Build và test

`IronDawn.Build.cs` đã có `Core`, `CoreUObject`, `Engine`, `InputCore`, `AIModule`, `NavigationSystem`, `UMG`, `Slate`, `SlateCore`, `NetCore`, `CoreOnline`. Các file mới dùng `USaveGame` qua `Engine`/`CoreUObject` và Slate/UMG hiện có. Không thấy include/usage Niagara; vì vậy chưa có căn cứ thêm `Niagara`. `IronDawn.uproject` có module Runtime `IronDawn`, plugin editor Python/EditorScriptingUtilities; không thiếu plugin cho code hiện tại.

`Scripts/test.sh` chạy test C++ match_rules rồi gọi Unreal automation `RunTests IronDawn` (không lọc bỏ nhóm). Do đó các nhóm mới đều được yêu cầu chạy cùng lượt: `UIWidgets`, `Shop`, `Tasks`, `Rewards`, `Progression`/`Wallet`, `HangarCamera`, `HangarStage`, `UIAudio` (tên test hiện có lần lượt trong `IDUIWidgetTests.cpp`, `IDShopTests.cpp`, `IDTasksTests.cpp`, `IDRewardsTests.cpp`, `IDProgressionTests.cpp`, `IDHangarCameraTests.cpp`, `IDHangarStageTests.cpp`, `IDUIAudioTests.cpp`). Chưa chạy script theo yêu cầu “không build”.

## Rà nhận diện và bảng màu

Bảng màu trong `IDFrontEnd.cpp:31–32` là `Ink` xấp xỉ #030508/#101820 family, panel #061/ #1A2630 family, cyan `(.44,.72,.77)` ≈ #70B8C4, cam `(.96,.61,.16)` ≈ #F59C29, muted `(.64,.70,.74)` ≈ #A8B5BD; màu chữ sáng và dark text cũng cùng hệ. Không thấy màu WR rõ ràng trong Slate.

Các điểm khả nghi cần xử lý/đổi tên hoặc thay asset (file:dòng/tên):

- `Source/IronDawn/IDFrontEnd.cpp:136` dùng tên robot `SCORPION`, `FENRIR`; `Source/IronDawn/IDHangarDisplay.cpp:185,187,198` dùng asset path `wr_scorpion`, `cryptic_fenrir_rig`; `Source/IronDawn/IDRobot.cpp:69–77` dùng `wr_scorpion`, `cryptic_fenrir_rig`.
- `Source/IronDawn/IDIntegrationTests.cpp:171,175`, `Source/IronDawn/IDWalkingTests.cpp:33–38` chứa tên/fixture `scorpion` và `fenrir`.
- `Scripts/Models/rig_scorpion.py:1–64` và `Scripts/Models/import_scorpion_walking.py:7,17–20` ghi rõ `Scorpion`, `[WR] Scorpion.fbx`, `wr-scorpion`.
- Tên file Content chứa nhận diện/nguồn WR: `Content/Models/wr_scorpion/*`, `wr_hawk/*`, `wr_natasha/*`, `wr_titan_ao_ming/*`, `wr_cerberus/*`, `wr_boa/*`, `wr_jaeger/*`, `wr_ao_jun/*`, `wr_scavenger_griffin/*`, `kid_war_robots/*`, `cryptic_fenrir_rig/*` và nhiều asset robot tương ứng.
- Không tìm thấy token tiền `Au`, `Ag`, `Pt`, hay chuỗi tiền `Gold`/`Silver`/`Platinum` dùng làm currency trong phạm vi mã; tiền hiện là CR/Core/Token. `Assets/Audio/CC0/Originals/...source-page.html` có chữ “gold” ở tên tác giả web (không phải currency), cần phân biệt khi rà tự động.
- Không thấy chuỗi literal `War Robots` hoặc `Pixonic` trong Source/Config; nhưng `Content/Models/kid_war_robots` và các prefix `wr_` là dấu hiệu nhận diện/nguồn trực tiếp, không đạt yêu cầu tránh nhận diện.

Kết luận QA: module/build script không cho thấy thiếu dependency và test.sh không lọc nhóm mới, nhưng tích hợp sảnh còn thiếu phần lớn T/L/C/R và đang chứa nhiều tên/path robot WR cần thay thế trước nghiệm thu nhận diện.
