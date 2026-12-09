# Chỉnh 4 lỗi hiển thị của HUD trong trận — tài liệu bàn giao (2026-12-09)

## Mục tiêu
Sửa 4 lỗi hiển thị thấy trên ảnh chụp thật ([before_combat.png](before_combat.png), cửa sổ 1600×900). Chỉ sửa trong `Source/IronDawn/IDHUD.cpp` (cùng `IDHUD.h`/`IDHUDTests.cpp` nếu cần). Không đổi bố cục tổng thể, màu sắc hay hành vi chạm.

Bố cục HUD tính bằng đơn vị ảo: cao 720, rộng `LayoutW` (≥1280, rộng hơn trên màn điện thoại dài), `CX = LayoutW/2`. Vẽ qua các helper `Rect`, `Label(..., bCenter)`, `Circle`, `Ring`, `Line` trong cùng file. Đơn vị ảo đổi sang pixel bằng cách nhân `Scale`.

## 4 lỗi cần sửa
1. **Thanh giáp đè lên khung điểm phía trên.** Thanh giáp và khiên rộng 330, kéo từ x=24 tới 354 (`IDHUD.cpp:183-184`). Khung nền thanh trên bắt đầu ở `CX-330` (`:142`), và số điểm đội mình nằm ở `CX-325` (`:156`). Trên màn 1280 rộng, `CX-330`=310, nên hai khối chồng lên nhau và số "29" nằm đè mép thanh giáp.
   **Tiêu chí:** ở LayoutW=1280, khối góc trái (tên, thanh giáp, khiên, chữ TITAN) không giao với khung thanh trên, và số điểm không chạm thanh giáp. Ví dụ: thu thanh giáp/khiên lại khoảng 260, hoặc thu khung trên và các thanh điểm vào gần giữa. Chọn cách ít thay đổi nhất.
2. **Chữ trong nút tròn tràn viền.** "KỸ NĂNG" và "QUỸ ĐẠO" rộng hơn nút (`SmallButton=28` ở `:33`; chữ cỡ .68 ở `RoundButton`, `:77-79`).
   **Tiêu chí:** mọi nhãn trong cụm nút (NẠP, MÔ-ĐUN, KỸ NĂNG, QUỸ ĐẠO, ĐỔI MT, kể cả dòng phụ giây/%) nằm gọn trong vòng tròn, các nút không chồng nhau và không lấn nút bắn. Ví dụ: tự thu cỡ chữ theo bề rộng đo được, hoặc tăng bán kính nút kèm kiểm tra khoảng cách giữa các nút (`ClusterRadius=135`, các góc ở `:35`).
3. **Số khoảng cách tới mục tiêu bị khung khoá che.** Thanh máu, số mét và chữ "NGOÀI TẦM" luôn vẽ bên phải khung khoá (`X+HW+10`, `:212-214`). Khi mục tiêu sát mép phải, chúng tràn khỏi màn và bị khung che (thấy "84" bị cắt trên ảnh).
   **Tiêu chí:** khi bên phải không đủ chỗ (khối thông tin rộng khoảng 120), chuyển khối sang bên trái khung khoá; khối luôn nằm trong `[0, LayoutW]`.
4. **Tên bot chồng lên nhau** (`DrawNameplates`, `:166-175`): nhiều robot đứng gần nhau thì tên đè thành "Vệ BinVệ Binh 09".
   **Tiêu chí:** không có hai tên nào chồng chữ lên nhau. Ví dụ: sắp robot theo khoảng cách gần → xa; tên nào giao với một tên đã vẽ thì bỏ chữ, chỉ giữ mũi tên chỉ hướng. Ưu tiên giữ tên của mục tiêu đang khoá và robot gần nhất.

Nếu tách được phần tính toán thuần (chọn bên trái/phải cho khối mục tiêu, kiểm tra hai khung tên giao nhau, cỡ chữ vừa nút) thành hàm trong `namespace IDMatchHUD`, hãy thêm test vào `IDHUDTests.cpp` theo kiểu các test `IronDawn.HUD.*` hiện có (viết test fail trước rồi mới sửa).

## Ràng buộc
- Đọc `/home/hiepcao/AGENTS.md`. Không `git commit` (dự án không phải git repo).
- Giữ nguyên các test `IronDawn.HUD.*` hiện có và vị trí vùng chạm (joystick, nút bắn, cụm nút, nút menu). Nếu đổi bán kính nút, vùng chạm phải theo cùng con số đó: `Controls` và `SmallButton` trong `DrawHUD`.
- Không sửa file ngoài HUD. Không hoàn tác thay đổi của người khác. Các phiên khác vừa sửa `IDRobot.cpp`, `IDController.cpp`, `IDBotController.cpp`, `IDDemoTests.cpp`; không đụng vào các file đó.
- Font chữ HUD phải đi qua `IDHitFeedback::HUDFont`, vì Canvas cần `UFont`, xem test `IronDawn.HUD.CanvasFont`. Để đo bề rộng chữ, có thể dùng `FSlateApplication::Get().GetRenderer()->GetFontMeasureService()->Measure(...)` với font đó, hoặc `Canvas->TextSize`. Nhớ chia cho `Scale` để ra đơn vị ảo.

## Cách kiểm chứng
```bash
cd /home/hiepcao/IronDawn
Scripts/build.sh > /tmp/hud-build.log 2>&1; echo $?
Scripts/test.sh > /tmp/hud-test.log 2>&1; echo $?
# đọc kết quả: Saved/TestReports/index.json — yêu cầu failed=0 (hiện có 80 test, đều đạt)
python3 docs/work/hud-polish/shoot.py
# chụp lại: docs/work/hud-polish/shots/combat_1.png, combat_2.png, deploy.png
# (mở game ở chế độ ?listen để vào thẳng trận, bấm H qua XTest; chỉ lưu vùng cửa sổ game)
```
Mở ảnh sau khi sửa và so với `before_combat.png` / `before_deploy.png` để xác nhận từng lỗi đã hết. Bot di chuyển ngẫu nhiên nên lỗi 3 và 4 không phải lần chụp nào cũng xuất hiện. Nếu ảnh không cho thấy, ghi rõ lỗi nào chỉ được kiểm chứng bằng test hoặc đọc code. Lưu ý: script gửi phím H toàn cục qua XTest, nên không gõ phím khi script đang chạy.

## Kết quả phải ghi
`docs/work/hud-polish/result.md`, gồm:
- cách sửa từng lỗi trong 4 lỗi (file:dòng);
- test đã thêm;
- kết quả build và test (số đạt/fail);
- ảnh sau khi sửa, kèm nhận xét từng lỗi đã hết hay chưa xác nhận được;
- vấn đề còn lại.
