# QA visual/camera — lane 1–5

Đối chiếu source hiện tại với `lobby-inventory.md`, chỉ đọc, không build Unreal.

| Mục | Trạng thái | Bằng chứng | Đã nối sảnh? | Test | Vấn đề |
|---|---|---|---|---|---|
| C1 | Một phần | `IDFrontEnd.cpp:272-280` chọn slot; `:282-291` gọi `BayLayout` → `IDController.cpp:76-80` → `ProjectWorldLocationToScreen(..., true)`; `IDController.cpp:69-74` focus bay | Có luồng chạm → BayLayout → ProjectHangarBay → SelectBay/Focus; chạm lần hai vào Detail | `IronDawn.FrontEnd.Deployment` (`IDFrontEndTests.cpp:98-100`) | Lỗi cũ khả dĩ do tọa độ PIE viewport offset; lane 1 đã chuyển projection sang viewport-relative. Cần kiểm chứng runtime; `FocusHangarBay` vẫn nhảy tức thì. |
| C2 | Đạt | `IDFrontEnd.cpp:294-304` hiển thị số bay, tên robot, Lv | Có, marker tạo trong `Hangar()` | `IronDawn.FrontEnd.Deployment` | Số cấp vẫn là text, chưa phải huy hiệu tròn như đề xuất inventory. |
| V1 | Một phần | `IDHangarCamera.cpp:6-7` orbit yaw/pitch + inertia; `IDHangarCamera.h:17-18` API | Chưa; không thấy gọi `FIDHangarCamera` trong `IDFrontEnd.cpp`/`IDController.cpp` | `IronDawn.HangarCamera.Math` | Chỉ có toán thuần, chưa có input kéo hoặc cập nhật camera runtime. |
| V2 | Một phần | `IDHangarCamera.cpp:8`, `IDHangarCamera.h:19` giới hạn 900–2200 | Chưa nối wheel/pinch vào Slate | `IronDawn.HangarCamera.Math` | Không có handler wheel/touch dùng API zoom. |
| V3 | Một phần | `IDHangarCamera.cpp:9` `Blend` easing | Chưa; `IDController.cpp:72-74` dùng `SetActorLocationAndRotation` tức thì | `IronDawn.HangarCamera.Math` | Chưa có timer/tick blend khoảng 0.5s. |
| V4 | Đạt | `IDHangarDisplay.cpp:131-147` tick idle, thở, xoay model/súng; `:24` `bTickEvenWhenPaused=true`; quality check `:133` | Có trong actor được spawn bởi `IDController.cpp:53-54` | `IronDawn.Hangar.Display` (`IDHangarTests.cpp:74-82`) | Chuyển động phụ thuộc Actor Tick; chưa có test lấy scalability level 0 trực tiếp. |
| V5 | Một phần | `IDHangarDisplay.cpp:149-152`, `:212` transition 0.6s; `:131-143` nâng/hạ | Có khi rebuild bay; chọn bay chỉ gọi `SetSelectedBay` (`IDFrontEnd.cpp:277`), không gọi transition | `IronDawn.Hangar.Display` | Đổi robot qua tương tác sảnh chưa chắc kích hoạt hiệu ứng; stage tia quét chưa tích hợp. |
| V6 | Một phần | Vòng tĩnh trong `IDHangarDisplay.cpp:104-109`, màu chọn `:215-220`; stage emissive `IDHangarStage.cpp:37-49` | Stage chưa được gọi; vòng display cũ mới nối sảnh | `IronDawn.HangarStage.Build`, `IronDawn.Hangar.Display` | `IDHangarStage::Build` độc lập; chưa nhấp nháy/hologram động trong actor sảnh. |
| V7 | Một phần | Phông cửa sổ/tường dựng trong `IDHangarDisplay.cpp:87-102`; stage back window `IDHangarStage.cpp:52-54` | Phần tường/cửa sổ có trong display; stage mới chưa nối | `IronDawn.HangarStage.Build` | Chưa có hành tinh/sao/mây xoay chậm. |
| V8 | Một phần | Đèn điểm cũ `IDHangarDisplay.cpp:111-120`; stage spot/bụi theo quality `IDHangarStage.cpp:45-56` | Đèn điểm có; spot/bụi stage chưa nối | `IronDawn.HangarStage.Build` | Quality 0 chỉ được áp dụng trong API stage; `BuildStage` display luôn tạo point light. |
| V9 | Một phần | `IDHangarStage.cpp:68-75` có `SetSeasonal` | Chưa gọi từ `IDFrontEnd`/`IDController`/`IDHangarDisplay` | `IronDawn.HangarStage.Build` | Chỉ là component riêng, chưa có nguồn sự kiện bật/tắt trong sảnh. |
| V10 | Một phần | `IDUIAudio.cpp:24-72` procedural sounds/ambience; API `IDUIAudio.h:19-23` | Chưa; không thấy `StartAmbience` trong `OpenFrontEnd`, không thấy nút sảnh gọi `Play` | `IronDawn.UIAudio.GeneratedSounds`, `IronDawn.UIAudio.ButtonCallback` | Audio subsystem có code và test nhưng chưa nối lifecycle sảnh/bệ nâng. |
| V11 | Một phần | `IDUIButton.cpp:14-17` scale 0.95; helper reveal trong `IDUIButton.h` | Chưa; `IDFrontEnd.cpp:308-314`, `:333-334` vẫn dùng `SButton` | `IronDawn.UIAudio.ButtonCallback` | Panel trượt/reveal chưa được dùng trong màn Hangar. |
| X1 | Một phần | `IDUIBadge.cpp:6-43`, `IDUIBadge.h:10-19` badge count/alert | Chưa có call-site trong `IDFrontEnd.cpp` | `IronDawn.UIWidgets.Badge` | Widget độc lập; chưa phủ icon nhiệm vụ/sự kiện/hộp thư trong sảnh. |
| X2 | Một phần | `IDUICountdown.cpp:4-40`, `IDUICountdown.h:10-17`; Slate `Tick` vẫn refresh khi world pause | Chưa có call-site trong `IDFrontEnd.cpp` | `IronDawn.UIWidgets.FormatRemaining`, `IronDawn.UIWidgets.Countdown` | Widget độc lập; chưa gắn banner/ô sự kiện/ưu đãi. |

## Ràng buộc pause và scalability

- Chuyển động robot/bệ: đạt ở mức code actor (`IDHangarDisplay.cpp:23-25`, `:131-147`), tick kể cả world pause và idle giảm khi `GetOverallScalabilityLevel()==0` (`:133`).
- Stage V6–V9: API có nhánh `Quality >= 1` cho spot/bụi (`IDHangarStage.cpp:45-56`), nhưng chưa được gọi từ `AIDHangarDisplay::BuildStage`; vì vậy chưa chứng minh được hiệu ứng stage thực tế tuân thủ quality trong luồng sảnh.
- Countdown Slate tự tick (`IDUICountdown.cpp:36-40`), phù hợp world pause. Audio/button/badge không có yêu cầu chuyển động nặng.

## Lỗi compile khả dĩ khi đọc source

### Cao

- Trùng khai báo `EIDCurrency` giữa `IDShop.h` và `IDProgression.h` (được ghi nhận trong kết quả lane 2/lane 4), có thể làm UHT/build dừng.
- `IDMailSave` gây lỗi UHT trong `IDMail.gen.cpp` (lane 3 ghi nhận), chặn build toàn dự án.

### Trung

- `IDUIWidgetTests.cpp` từng gọi API không tồn tại và `IDUIBadge.cpp` từng thiếu `Widgets/Layout/SOverlay.h`; file hiện tại đã có include `Widgets/SOverlay.h`, nhưng cần rebuild để xác nhận trạng thái thực tế.
- `IDHangarStage.cpp` từng bị báo `MD_Surface` thiếu trong log lane 2; source hiện tại không còn chuỗi này, cần build xác nhận không tái phát.

### Thấp

- `IDHangarDisplay.cpp:184-187` tham chiếu asset path có tiền tố `wr_`; đây là rủi ro asset/cook và ràng buộc nhận diện, không phải lỗi C++ chắc chắn.
- `IDHangarStage::SetSelectedPad` chỉ đổi material vòng (`IDHangarStage.cpp:61-66`), chưa có animation nhấp nháy; không gây compile error.
