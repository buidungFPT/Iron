# Kết quả HUD polish — 2026-12-09

## Thay đổi và nguyên nhân
Chỉ sửa `Source/IronDawn/IDHUD.cpp`, `IDHUD.h`, `IDHUDTests.cpp`; không commit. Giữ nguyên màu, bố cục tổng thể, vị trí/radius/vùng chạm, joystick, nút bắn và menu. Không sửa hay hoàn tác các file game của phiên khác.

1. **Giáp đè bảng điểm:** thanh 330 bắt đầu x=24 kết thúc x=354, vượt vào panel bắt đầu x=310 tại LayoutW=1280. `IDHUD.cpp:42,227`: ArmourWidth giới hạn 260, thanh giáp/khiên kết thúc x=284; tên phi công cũng co vừa khối này. TITAN giữ nguyên.
2. **Chữ tràn nút:** cỡ chữ cố định không xét độ rộng glyph hoặc khoảng trống trong hình tròn. `IDHUD.cpp:43,82,86,110,282`: đo đúng font HUDFont qua Slate font measure, đổi pixel về đơn vị ảo; CircleTextScale kiểm tra góc bounding box với bán kính inset 4, tính cả độ lệch dòng phụ. CircleLabel đo lại sau làm tròn font size, chừa shadow. Áp dụng cho nhãn, giây/%, số đạn/reload; không tăng nút hay vùng chạm.
3. **Khoảng cách sát mép:** thông tin luôn ở phải khung. `IDHUD.cpp:51,260`: TargetInfoX ưu tiên phải, chuyển trái nếu khối rộng 120 không đủ chỗ; clamp toàn khối vào [0,LayoutW]. Health bar, số mét, NGOÀI TẦM dùng chung InfoX, cách khung 10 đơn vị.
4. **Tên bot chồng chữ:** iterator vẽ mọi tên, không xét giao nhau hoặc ưu tiên. `IDHUD.cpp:55,199`: sắp mục tiêu khoá trước rồi khoảng cách tăng dần; đo bounding box tên và shadow, chỉ ReserveName nếu không giao vùng đã nhận. Tên bị loại vẫn giữ mũi tên. Không đổi vị trí robot hoặc logic targeting.

Khai báo helper trong `IDHUD.h`, test mới ở `IDHUDTests.cpp:83`.

## Test viết trước, fail trước, rồi sửa
Thêm `IronDawn.HUD.PolishGeometry`, giữ nguyên mọi test hiện có. Test bao phủ giáp không giao panel tại width 1280, chữ dài phải co và góc chữ nằm trong hình tròn kể cả dòng lệch y, chữ ngắn không phóng to, mục tiêu giữa dùng phải/sát phải dùng trái, thông tin luôn trong màn (kể cả tâm chiếu ngoài mép), tên giao nhau bị loại và không chiếm thêm vùng, tên tách biệt được giữ.

Trước sửa, helper dùng phép tính cũ (330, scale=1, luôn bên phải, luôn nhận tên). Build thành công; test fail với các assertion trên, exit 255. Log đầy đủ engine đã lưu `/tmp/hud-red-engine.log`; stdout `/tmp/hud-red-test.log` bị thiếu phần cuối. Sau đó mới thay phép tính và nối vào code vẽ.

## Build/test
- Lần build đầu gặp UnrealBuildTool khác đang chạy; không dừng tiến trình của người khác. Thử lại thành công.
- `Scripts/build.sh > /tmp/hud-build.log 2>&1`: **exit 0**.
- Lượt test đầu báo failed=0 nhưng process exit 143; không dùng làm bằng chứng exit thành công.
- Chạy lại `Scripts/test.sh > /tmp/hud-test-final.log 2>&1`: **exit 0**.
- `Saved/TestReports/index.json`, reportCreatedOn `2026.12.09-17.43.10`: **85/85 state Success**, succeeded=78, succeededWithWarnings=7, failed=0, notRun=0, inProcess=0. Bao gồm PolishGeometry Success. Số test thực tế hiện cao hơn 80 trong context.
- Rà diff với bản sao trước sửa: `/tmp/hud-polish.diff`; phần xử lý touch, các hằng radius và tọa độ control không đổi.

## Ảnh và đối chiếu thực tế
Đã chạy `python3 docs/work/hud-polish/shoot.py` hai lần. Lần đầu game nhận ViewportClosed trước lúc chụp; lần sau có cửa sổ khác che game. Đã loại các ảnh lấy lẫn desktop. Không sửa shoot.py. Dùng bản sao tạm `/tmp/hud-shoot-window.py` chọn/raise đúng cửa sổ IronDawn và chụp riêng cửa sổ game để có bằng chứng hợp lệ; log `/tmp/hud-shoot-window.log`. Ảnh cuối được crop bỏ viền/title về client 1600×900, cùng kích thước ảnh trước.

Ảnh đã mở và so với `/home/hiepcao/IronDawn/docs/work/hud-polish/before_combat.png`:
- `/home/hiepcao/IronDawn/docs/work/hud-polish/shots/combat_1.png`
- `/home/hiepcao/IronDawn/docs/work/hud-polish/shots/combat_2.png`

Nhận xét theo lỗi:
1. Xác nhận bằng ảnh: thanh giáp/khiên và tên nằm bên trái, có khoảng hở với panel/điểm.
2. Xác nhận bằng ảnh: NẠP, MÔ-ĐUN, KỸ NĂNG, QUỸ ĐẠO, ĐỔI MT, số đạn và % đều gọn trong vòng tròn; các nút giữ khoảng cách và không lấn nút bắn. Ảnh không có mọi trạng thái cooldown; dòng phụ giây được kiểm tra bằng cùng helper hình học.
3. combat_1 thấy số 27m rõ bên phải khung, không bị khung che. **Chưa có ảnh mục tiêu sát mép phải** do bot di chuyển; đổi trái/clamp ở mép được xác nhận bằng test và đọc code, chưa xác nhận trực quan tình huống đó.
4. Xác nhận bằng ảnh: nhóm bot gần nhau có nhiều mũi tên nhưng chỉ một số tên được giữ, không có hai tên chồng chữ như ảnh trước.

File `/home/hiepcao/IronDawn/docs/work/hud-polish/shots/deploy.png` vẫn là combat: thao tác H của script không mở được panel trong lượt chụp này. Không coi đó là ảnh deploy hợp lệ hoặc xác nhận màn deploy. Task không thay đổi màn deploy.

## Phần chưa xác nhận
Không còn automation fail. Chưa có ảnh nhánh mục tiêu sát mép và mọi trạng thái cooldown; đã nêu rõ mức bằng chứng ở trên. Không khẳng định đã kiểm tra các tình huống đó bằng hình ảnh.
