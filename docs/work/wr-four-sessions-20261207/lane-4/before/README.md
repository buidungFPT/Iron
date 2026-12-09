# IronDawn

Prototype robot chiến đấu mobile dùng Unreal Engine 5.4.4, với asset hình khối tự dựng. Đây là bản nền tảng chơi với bot, chưa phải game thương mại hoàn chỉnh hoặc bao phủ toàn bộ cơ chế War Robots.

## Chạy trên Linux

```bash
cd /home/hiepcao/IronDawn
bash Scripts/build.sh
bash Scripts/play.sh
```

Script mặc định dùng `/home/hiepcao/Applications/Unreal_Engine_5.4.4`; có thể truyền `UE_ROOT` để chọn thư mục Engine khác. `play.sh` mở trực tiếp map `/Game/Maps/Arena` trong chế độ game, không vào Project Browser. Để sửa map/code trong Editor, mở `/home/hiepcao/IronDawn/IronDawn.uproject`.

Nếu map chưa có, chạy `Scripts/create_arena.py` bằng Python trong Unreal Editor. Map rỗng có chủ ý: `IDGameState::BeginPlay` dựng đấu trường bằng `IDBuildArena` lúc chơi.

## Giao diện mở game

Chạy `bash Scripts/play.sh` hoặc Play trong Editor ở chế độ Standalone: **Vào game → đặt tên phi công → Hangar → Ra trận**. Nếu đã có tên lưu, bỏ qua bước đặt tên. Giao diện tiếng Việt, dùng model robot thật trong map Arena làm nền sảnh.

Trong Hangar có 5 bay, chọn Scorpion/Hawk/Fenrir, đổi vũ khí thường và Overdrive tương thích robot, nâng cấp hồ sơ, đổi tên và cài chất lượng đồ họa. Nâng cấp hiện lưu cấp hồ sơ, chưa tăng chỉ số chiến đấu. Vũ khí lựa chọn được lắp khi Ra trận và tuân theo thời gian nạp đạn hiện có. Trận và bot tạm dừng trong màn hình mở đầu; camera và điều khiển chiến đấu được khôi phục khi Ra trận. Khi đang chiến đấu, H vẫn mở Hangar trên HUD như trước. Escape quay lại trong các màn hình đầu vào.

Tên phi công được lưu cục bộ cùng progression; đây chưa phải đăng nhập/đăng ký tài khoản online. Phiên client/listen/dedicated server bỏ qua giao diện đầu vào để giữ luồng multiplayer hiện có. Sau khi cập nhật C++, cần đóng và mở lại Unreal Editor để nạp module mới.

## Điều khiển

WASD di chuyển; chuột ngắm; chuột trái bắn; Tab đổi vũ khí; R nạp đạn; Space kỹ năng; E module; Q orbital; H mở/đóng hangar. Titan kích hoạt bằng nút trên HUD khi đủ charge. Trên cảm ứng: kéo vùng MOVE bên trái, kéo vùng nhìn bên phải, giữ FIRE và chạm các nút kỹ năng. Chọn robot trong hangar áp dụng khi hồi sinh. NEXT ROUND xuất hiện khi kết thúc trận.

## Kiểm thử

```bash
bash Scripts/test.sh
```

Gồm test C++ luật chiếm/giữ cứ điểm và Unreal automation test về combat, progression, tích hợp trận đấu. Test TimedDesert kiểm tra vùng cứ điểm, thời gian chiếm, tranh chấp và kết quả trận 10 phút. Báo cáo nằm ở `/home/hiepcao/IronDawn/Saved/TestReports/index.json`. Script dùng cache trong dự án và tắt Zen auto-launch để tránh phụ thuộc dịch vụ cache ngoài. Kiểm thử không thay đổi save của người chơi.

## Phạm vi hiện tại

| Nhóm | Đã có trong source | Giới hạn |
| --- | --- | --- |
| Trận đấu | Bot điền đủ 6v6, năm cứ điểm, điểm giữ theo thời gian, trận 10 phút, tử trận/hồi sinh, kết quả, vòng tiếp theo | Một chế độ Timed Hold, map sa mạc Desert Relay; bot tránh vật cản đơn giản |
| Robot | Assault, scout, heavy, khiên, ba kỹ năng theo lớp, Titan tích charge | Hình khối; chưa có model/animation/audio hoàn chỉnh hay sát thương từng bộ phận |
| Vũ khí | Cannon, laser gây suppression, scattergun, đạn/nạp đạn, orbital, module hồi khiên | Hitscan; chưa có kho trang bị, rocket dẫn đường hay khóa mục tiêu |
| Hangar | Năm slot, chọn lớp, nâng cấp, credits/XP và save local | Cấp nâng cấp được lưu nhưng chưa đổi chỉ số chiến đấu; không có backend kinh tế |
| Pilot/drone | Bonus di chuyển/sát thương cố định; hồi máu thụ động | Chưa có inventory, lựa chọn pilot/drone hoặc cây kỹ năng |
| Mothership | Đòn orbital tích charge | Chưa có hệ thống tàu, turret và nâng cấp |
| Multiplayer | Replication và RPC server cho gameplay | Chưa xác nhận nhiều client, matchmaking, tài khoản, reconnect, dedicated server hoặc anti-cheat |
| Mobile | HUD touch, cấu hình Android/iOS, renderer mobile | Chưa build APK/IPA, kiểm tra thiết bị thật, hiệu năng hoặc ký ứng dụng |

Các phần chưa triển khai khác: nhiều chế độ/map, tổ đội/clan, leagues/ranked, nhiệm vụ/sự kiện, workshop, cửa hàng và thanh toán. Không có dịch vụ online hay mua bán thật được kết nối.

Android cần bộ SDK/NDK/JDK tương thích với UE5.4.4 và kiểm tra lại yêu cầu phát hành hiện hành. iOS cần macOS/Xcode, chứng chỉ và provisioning của chủ ứng dụng. Không có APK/IPA đã ký trong đợt này.

## Model 3D tải về

Đã thêm 16 gói model vào `/home/hiepcao/IronDawn/Content/Models`. Trong Unreal mở **Content Browser → Content → Models**, chọn thư mục model rồi mở asset `Robot_*`. Gameplay hiện dùng Scorpion (Assault), Hawk (Scout), Cryptic Fenrir (Heavy) và Kid (Titan) cho người chơi và bot. Model giữ texture nguồn, được cân kích thước theo capsule. Fenrir (Heavy) có bước đi procedural: hai chân thay phiên nhấc–trụ, giữ điểm đặt chân trên mặt đất và xoay chân theo hướng đi trong khi thân trên giữ hướng ngắm. Scorpion, Hawk và Kid chưa có bước đi. Để thử, chọn Fenrir trong Hangar rồi Ra trận; kiểm tra tiến/lùi/ngang và xoay ngắm khi đứng yên. Sau khi build C++, đóng/mở lại Editor rồi Play để nạp thay đổi. Danh sách model, giới hạn material và cách tái nhập: [docs/work/model-import/README.md](docs/work/model-import/README.md).

## Desert Relay — chiếm cứ điểm tính thời gian

Map sa mạc dùng đường vào `/Game/Maps/Arena`, dựng cảnh khi Play. Bản cảnh quan có nhà công nghiệp nhiều tầng với cửa sổ, mái và thiết bị kỹ thuật; hai đại lộ nhựa giao đường trung tâm, lề đường/vạch sơn/vạch qua đường; cây cọ, bụi cây, vách đá bất quy tắc, container và bồn chứa. Nắng xiên ấm, ánh sáng trời xanh và sương xa tạo chiều sâu. Cây cọ có thân va chạm; tán lá và chi tiết mặt tiền không chặn robot/đạn. Vùng chiếm điểm và khu hồi sinh giữ thông thoáng. Các chi tiết lặp được gom bằng instanced meshes.

Tài nguyên cảnh quan gốc nằm trong `Assets/Environment/Desert`, tài nguyên Unreal trong `/Game/Environment/Desert` và được thêm vào danh sách cook. Đây là tài nguyên tự tạo cho IronDawn, không phải model/texture trích từ War Robots. Tái tạo bằng `python3 Scripts/Environment/generate.py` (cần Pillow), rồi chạy `Scripts/Environment/import_assets.py` bằng Unreal Python commandlet để nhập bảy texture, chín material và bốn mesh. Có sky dome dùng được khi mobile tắt HDR. Không sửa material chung của robot.

Trận 6v6 kéo dài 10 phút. Một đội đứng trong vùng bán kính 6,5 m để chiếm: điểm trung lập cần 5 giây; điểm của địch cần 5 giây trung lập hóa và 5 giây chiếm lại. Nhiều robot cùng đội không tăng tốc. Có cả hai đội trong vùng thì dừng chiếm và dừng tính điểm tại cứ điểm đó. Mỗi cứ điểm đã giữ và không tranh chấp cộng 1 điểm mỗi giây (điểm-giây), kể cả khi rời vùng; hạ robot không cộng/trừ điểm giữ. Hết giờ đội nhiều điểm hơn thắng, bằng điểm thì hòa; không kết thúc sớm theo ticket. Đồng hồ, điểm, chủ cứ điểm và tranh chấp do server quản lý/replicate. HUD hiện A–E, dấu tranh chấp và tiến độ khi đứng trong vùng.

Chạy `bash Scripts/play.sh` để chơi bản map cập nhật; trong Editor, map được dựng khi Play. Chưa xác nhận hình ảnh/hiệu năng trên Android hoặc trận nhiều client qua mạng.
