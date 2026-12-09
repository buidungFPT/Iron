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

Sảnh Hangar bố cục mobile: 5 bay hiển thị cùng lúc thành robot đứng trên bệ trong khu trưng bày 3D (`AIDHangarDisplay`, dựng trên cao map Arena, hủy khi ra trận). Chạm robot để chọn bay, chạm lần nữa hoặc **Chi tiết robot** để mở màn chi tiết (camera zoom vào bệ). Thanh trên: phi công (chạm để đổi tên), credits, cài đặt; trái: Nhiệm vụ, Xưởng, Kho súng; phải: **Ra trận** và chọn Timed Hold/Domination/Beacon Rush/Team Deathmatch. UI co theo chiều cao màn hình (`IDLobbyScale`) để điện thoại màn rộng dùng hết bề ngang. Màn chi tiết: chọn Scorpion/RONIN/Fenrir, lắp súng theo hardpoint, nâng cấp robot/súng/hỗ trợ, huấn luyện pilot, specialization và sản xuất/chế tạo súng bằng credits/components local; đổi khung/súng cập nhật robot trên bệ. Build được lưu và áp dụng chỉ số khi ra trận standalone. Escape: Chi tiết → Sảnh → màn mở đầu. Trận và bot tạm dừng trong màn hình mở đầu. Cài đặt có chất lượng đồ họa, độ nhạy chuột/cảm ứng và đảo trục dọc. Escape quay lại trong các màn hình đầu vào.

Tên phi công được lưu cục bộ cùng progression; đây chưa phải đăng nhập/đăng ký tài khoản online. Phiên client/listen/dedicated server bỏ qua giao diện đầu vào để giữ luồng multiplayer hiện có. Sau khi cập nhật C++, cần đóng và mở lại Unreal Editor để nạp module mới.

## Điều khiển

WASD di chuyển; chuột ngắm; chuột trái bắn tất cả hardpoint; R nạp đạn; Space kỹ năng; E module; Q orbital; T đổi mục tiêu; H mở/đóng bảng triển khai. Khi robot chết, chọn bay chưa dùng hoặc Titan khi charge server đủ 100%; mỗi bay và Titan chỉ ra trận một lần. Beacon Rush cho chọn base hoặc beacon đội đang sở hữu, server kiểm tra lại khi nhận yêu cầu. Cảm ứng: kéo MOVE bên trái, kéo vùng nhìn bên phải, giữ FIRE và chạm nút kỹ năng. NEXT ROUND xuất hiện khi kết thúc trận. Build local không dùng làm nguồn kinh tế/stat cho client mạng.

## Kiểm thử

```bash
bash Scripts/test.sh
```

Gồm test C++ luật chiếm/giữ cứ điểm và Unreal automation test về combat, progression, tích hợp trận đấu. Test TimedDesert kiểm tra vùng cứ điểm, thời gian chiếm, tranh chấp và kết quả trận 10 phút. Báo cáo nằm ở `/home/hiepcao/IronDawn/Saved/TestReports/index.json`. Script dùng cache trong dự án và tắt Zen auto-launch để tránh phụ thuộc dịch vụ cache ngoài. Kiểm thử không thay đổi save của người chơi.

## Phạm vi hiện tại

| Nhóm | Đã có trong source | Giới hạn |
| --- | --- | --- |
| Trận đấu | Timed Hold, Domination, Beacon Rush, TDM; roster 5 robot + Titan; kết quả server | Một map Desert Relay; tuning gốc IronDawn, chưa xác nhận parity WR |
| Robot/combat | Hardpoint độc lập, shield/status, kỹ năng, Titan triển khai riêng | Cần playtest render/latency/thiết bị; không đủ mọi robot WR |
| Hangar/build | Inventory GUID, mount validation, upgrades, pilot/drone/mothership/turret, specialization | Local save; online dùng roster server, chưa có backend build |
| Economy | Credits/XP, workshop/components và task/reward local | Không shop/payment/live event hoặc kinh tế online |
| Multiplayer | Replication, RPC, server kiểm tra deploy/slot/spawn | Đã smoke dedicated + 2 client cục bộ (NullRHI); chưa playtest tương tác/reconnect/latency; không matchmaking/account/anti-cheat |
| Mobile | HUD touch và cài ngắm | Chưa build APK/IPA hoặc đo thiết bị thật |

FFA, Push, Extermination, thêm map, squad/clan, leagues/ranked, live operations, shop/data pads/payment và dịch vụ tài khoản vẫn còn thiếu. Chưa kết nối dịch vụ online hay mua bán thật.

Kiểm chứng tích hợp phiên 4: build + 19 automation test đạt; dedicated server với hai client cục bộ kết nối thành công trong smoke test NullRHI. Có cảnh báo network tham chiếu InstancedStaticMeshComponent của cảnh quan. Thử render Xvfb/Vulkan bị assertion descriptor/pipeline trước khi hiện UI; hình ảnh và thao tác UI thực chưa được nghiệm thu. Chi tiết: `docs/work/wr-four-sessions-20261207/lane-4/result.md`.

Android cần bộ SDK/NDK/JDK tương thích với UE5.4.4 và kiểm tra lại yêu cầu phát hành hiện hành. iOS cần macOS/Xcode, chứng chỉ và provisioning của chủ ứng dụng. Không có APK/IPA đã ký trong đợt này.

## Model 3D tải về

Đã thêm 16 gói model vào `/home/hiepcao/IronDawn/Content/Models`. Trong Unreal mở **Content Browser → Content → Models**, chọn thư mục model rồi mở asset `Robot_*`. Gameplay hiện dùng Scorpion (Assault), RONIN (Scout), Cryptic Fenrir (Heavy) và Kid (Titan) cho người chơi và bot. Model giữ texture nguồn, được cân kích thước theo capsule. Scorpion (Assault) và Fenrir (Heavy) có bước đi procedural: hai chân thay phiên nhấc–trụ, giữ điểm đặt chân trên mặt đất và xoay chân theo hướng đi trong khi thân trên giữ hướng ngắm. RONIN (Scout) chạy bằng Animation Blueprint `ABP_Ronin` (đứng/chạy/lướt chém/trúng đòn/ngã khi chết); Kid chưa có bước đi. Để thử, chọn Scorpion hoặc Fenrir trong Hangar rồi Ra trận; kiểm tra tiến/lùi/ngang và xoay ngắm khi đứng yên. Sau khi build C++, đóng/mở lại Editor rồi Play để nạp thay đổi. Danh sách model, giới hạn material và cách tái nhập: [docs/work/model-import/README.md](docs/work/model-import/README.md).

Thêm 7 robot FORGE (CC0) có sẵn animation trong `/home/hiepcao/IronDawn/Content/Models/forge_mecha` (ATLAS, AETHER, SERAPH, RONIN, SCORPIO, TITAN, VANGUARD; tổng 61 clip). Mở `Robot_*` hoặc các AnimSequence cùng thư mục để xem. RONIN đã thay Hawk ở khung Scout (xem `docs/work/model-import/README.md`).

## Desert Relay — chiếm cứ điểm tính thời gian

Map sa mạc dùng đường vào `/Game/Maps/Arena`, dựng cảnh khi Play. Bản cảnh quan có nhà công nghiệp nhiều tầng với cửa sổ, mái và thiết bị kỹ thuật; hai đại lộ nhựa giao đường trung tâm, lề đường/vạch sơn/vạch qua đường; cây cọ, bụi cây, vách đá bất quy tắc, container và bồn chứa. Nắng xiên ấm, ánh sáng trời xanh và sương xa tạo chiều sâu. Cây cọ có thân va chạm; tán lá và chi tiết mặt tiền không chặn robot/đạn. Vùng chiếm điểm và khu hồi sinh giữ thông thoáng. Các chi tiết lặp được gom bằng instanced meshes.

Tài nguyên cảnh quan gốc nằm trong `Assets/Environment/Desert`, tài nguyên Unreal trong `/Game/Environment/Desert` và được thêm vào danh sách cook. Đây là tài nguyên tự tạo cho IronDawn, không phải model/texture trích từ War Robots. Tái tạo bằng `python3 Scripts/Environment/generate.py` (cần Pillow), rồi chạy `Scripts/Environment/import_assets.py` bằng Unreal Python commandlet để nhập 21 texture 512px (màu, normal và AO/roughness/metallic gộp), chín material và bốn mesh. Vật liệu môi trường dùng ba lần lấy mẫu texture; mobile bật HDR/FXAA, tắt bloom và dùng hai tầng bóng CSM. Xem trước ES3.1 bằng `Scripts/preview_mobile.sh`; cần khởi động lại editor sau khi đổi HDR. Chưa đo FPS trên điện thoại thật. Không sửa material chung của robot.

Trận 6v6 kéo dài 10 phút. Một đội đứng trong vùng bán kính 6,5 m để chiếm: điểm trung lập cần 5 giây; điểm của địch cần 5 giây trung lập hóa và 5 giây chiếm lại. Nhiều robot cùng đội không tăng tốc. Có cả hai đội trong vùng thì dừng chiếm và dừng tính điểm tại cứ điểm đó. Mỗi cứ điểm đã giữ và không tranh chấp cộng 1 điểm mỗi giây (điểm-giây), kể cả khi rời vùng; hạ robot không cộng/trừ điểm giữ. Hết giờ đội nhiều điểm hơn thắng, bằng điểm thì hòa; không kết thúc sớm theo ticket. Đồng hồ, điểm, chủ cứ điểm và tranh chấp do server quản lý/replicate. HUD hiện A–E, dấu tranh chấp và tiến độ khi đứng trong vùng.

Chạy `bash Scripts/play.sh` để chơi bản map cập nhật; trong Editor, map được dựng khi Play. Chưa xác nhận hình ảnh/hiệu năng trên Android hoặc trận nhiều client qua mạng.

## Âm thanh chiến đấu CC0

Chín mẫu từ `Assets/Audio/CC0/Unreal_WAV` được nhập vào `/Game/Audio/CC0`: súng, pháo, rocket, năng lượng, va đập kim loại, nổ, robot bị hạ gục, bước chân và cơ khí. `IDCombatAudio` phát mẫu theo vị trí và loại vũ khí; `IDRobot` phát nhịp di chuyển khi còn sống và đi trên mặt đất. Có giới hạn số tiếng đồng thời, ưu tiên tiếng hạ gục; dedicated server không phát âm thanh. Đây là mẫu CC0 thay thế, không phải âm thanh gốc War Robots.

Nhập lại bằng Unreal PythonScript commandlet với `Scripts/Audio/import_cc0.py`. Nguồn và tác giả nằm trong `Assets/Audio/CC0/audio-index.json`; ánh xạ mẫu đã chọn nằm trong `docs/work/cc0-audio-integration/import-report.json`. Thư mục âm thanh được thêm vào danh sách cook. Cần khởi động lại Editor sau khi build để nghe bản cập nhật; cân bằng âm lượng cần kiểm tra nghe thực tế.
# Iron
