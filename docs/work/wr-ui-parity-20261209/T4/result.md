# T4 — Kết quả codex-6

## SHA-256 trước sửa

Ghi trước lần sửa source đầu tiên ngày 2026-12-09. Thư mục dự án không có Git repository nên không có nhánh/diff Git để đối chiếu.

```text
cf44bf9dbfd2c534af90b3f846b112c93b343e4faea31cf521bad71baa7fffcc  Source/IronDawn/IDFrontEnd.h
4ec455398e387bdcb439db4e18d09a44f7cdd3707e72ea4760ca915e895ec73d  Source/IronDawn/IDFrontEnd.cpp
5a759408ca5532f5034db982def4b77fb0288574454057749dcf74b3eba45788  Source/IronDawn/IDFrontEndTests.cpp
```

## File sửa

- `/home/hiepcao/IronDawn/Source/IronDawn/IDFrontEnd.h`
- `/home/hiepcao/IronDawn/Source/IronDawn/IDFrontEnd.cpp`
- `/home/hiepcao/IronDawn/Source/IronDawn/IDFrontEndTests.cpp`
- `/home/hiepcao/IronDawn/docs/work/wr-ui-parity-20261209/T4/result.md`

## Thay đổi

- SIDFrontEnd nhận mouse down/move/up/wheel, touch start/move/end, capture lost. Chỉ cho camera ở Hangar/Detail khi controller hợp lệ và không modal. Kéo từ 8 screen units gọi Begin/Drag; delta và vận tốc chuyển sang pixel viewport. Thả gọi End; mất capture/đổi màn/mở modal hủy bằng zero velocity. Mở modal/đổi màn nhả capture đang có.
- Hotspot bệ và dấu cộng bệ trống dùng chung gesture: capture từ down để bảo đảm nhận release, nhưng chỉ bắt đầu drag khi vượt ngưỡng. Click dưới 8 px thực hiện chọn bệ / mở Detail / Shop tại release. Touch dò hotspot từ tọa độ bệ đã chiếu; hai ngón pinch dùng thay đổi khoảng cách pixel / 100 làm wheel delta, không kích hoạt click sau pinch.
- Giữ camera focus của T2 khi vào Detail. Giữ nguyên bốn factory, callback, modal và bố cục Hangar của T3; chỉ đổi hotspot để phân biệt click/kéo.
- Detail: tên/vai trò/huy hiệu cấp và thanh máu, khiên, tốc độ, hoả lực bên trái; trung tâm để trống cho robot với gợi ý kéo/zoom; thẻ slot Ammo + tên/cấp bên phải mở kho súng; bốn tab Trang bị/Nâng cấp/Phi công/Xưởng ở dưới. Giữ đường trang bị, nâng cấp súng/robot/hỗ trợ, pilot skill, specialization/module, tuyển hỗ trợ, workshop, thưởng local và Ra trận; giữ bArsenal.
- Chỉ số lấy từ GetStats, GetCombatBuild, IDWeaponCatalog; hoả lực là tổng damage × pellets / interval × weapon scale × build scale (nhịp bắn lý thuyết, chưa trừ reload). Thanh so sánh chassis/catalog cùng mount, không thêm stat giả. Khiên giữ nhãn để phân biệt với máu.

## Test và kiểm chứng

- Thêm `IronDawn.FrontEnd.DragGesture`: đứng yên, dưới ngưỡng, đúng 8 px, kéo chéo.
- Thêm `IronDawn.FrontEnd.CameraInput`: Hangar/Detail được nhận input; Welcome/Settings và modal chặn; wheel/touch/move bị bỏ qua khi modal, gesture bị hủy, bỏ modal khôi phục quyền input. World tạm không GameInstance nên không đụng save người chơi.
- Điều chỉnh hai assertion framing cũ dùng FocusHangarBay(..., true), tương thích blend bất đồng bộ T2.
- Đã chạy kiểm tra tĩnh bằng Python: cân bằng ngoặc ba file, hiện diện API camera và mọi action Detail cũ, đủ bốn factory T3, không emoji: PASS.
- Đã đọc lại vùng input, Detail, test và rà phạm vi file thay đổi. Không sửa IDController.*, IDLobbyPanels.*, IDUIButton.*, IDUIIcons.*. Không có API T1/T2 thiếu được phát hiện từ source.

## Chưa xác nhận

KHÔNG build Unreal, KHÔNG chạy UnrealEditor/automation, KHÔNG commit/push theo yêu cầu. Chưa xác nhận biên dịch UE 5.4, chạy automation, phân phối touch/capture trên thiết bị thật, DPI thực tế hoặc hình ảnh bố cục. Tầng kiểm thử cần kiểm tra click bệ, kéo qua hotspot, pinch hai ngón, mở modal giữa gesture và đầy đủ tab Detail.
