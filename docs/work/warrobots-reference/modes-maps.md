# Chế độ chơi và bản đồ: đối chiếu War Robots / IronDawn

Ngày tra cứu: 07-12-2026. Đây là nghiên cứu và tiêu chí triển khai, chưa sửa luật trận hay map. Nội dung chính thức lịch sử không bảo đảm phiên bản live hiện tại giữ nguyên mọi chi tiết.

## Tài liệu và mức xác nhận

| Nguồn | Xác nhận được | Giới hạn |
|---|---|---|
| [About](https://warrobots.com/about) | Trang hiện hành giới thiệu PvP 6v6 và tùy biến loadout | Không cung cấp luật server, matchmaking hoặc kích thước map |
| [Game Modes, 01-11-2017](https://warrobots.com/news/154) | Beacon Rush có chọn base/beacon thuộc đội; TDM tính kill và đổi robot; custom cho chọn đội/map | Nguồn lịch sử; phải đối chiếu live trước khi đóng băng thông số |
| [Recap](https://warrobots.com/news/403-recap-recent-changes) | Nêu Push, Extermination và rotating queue; hạn mức ra trận 5 robot + 1 Titan | Ngày hiển thị 10-01-2017 không phù hợp nội dung cập nhật; không dùng ngày đó để suy ra phiên bản |
| [10.6 notes](https://warrobots.com/news/392-war-robots-106-update-notes) | Push dùng payload, ưu thế quân số, checkpoint và thắng khi tới đích/đi xa hơn | Luật công bố ở 10.6, không tự suy ra tốc độ/checkpoint hiện tại |
| [Next in War Robots, 06-04-2018](https://warrobots.com/news/232) | FFA không chia đội, token dùng đưa robot đã mất trở lại; Skirmish có hangar định sẵn | Chi phí token, mode rotation phải xác minh lại |
| [Shenzhen — trang map cũ](https://warrobots.com/en/maps/5) | Search index mô tả đô thị, cover, cao độ và beacon giữa map | Truy cập trực tiếp có thể redirect sang homepage; chỉ coi mô tả index là nguồn lịch sử, chưa xác nhận layout live |
| [12.5 notes, 26-10-2026](https://warrobots.com/news/1002-war-robots-12-5-update-notes) | Tactical Shift: Ground Zero thêm buff ở vùng trung tâm | Modifier theo giai đoạn, không đồng nhất với luật beacon mặc định |
| [Domination, wiki cộng đồng](https://warrobots.fandom.com/wiki/Domination) | Search index mô tả mode beacon 6v6, trận tối đa 10 phút | Công cụ mở nội dung bị lỗi; không chốt công thức hao thanh beacon từ nguồn này |

Không xác nhận được công thức chính xác thanh beacon, tốc độ capture live, điều kiện hòa mọi mode, danh sách map live đầy đủ hoặc toàn bộ biến thể sự kiện. Không tự đặt hằng số rồi gọi đó là War Robots.

## Khoảng thiếu theo source hiện tại

| Hạng mục | Hiện trạng có bằng chứng | Việc cần để đối chiếu |
|---|---|---|
| Đội hình | IDGameMode.cpp:17 giới hạn 12 human; :42 FillBots bù đủ 12 controller | Test join/leave thực tế, bot replacement, cân bằng team; chưa phải matchmaking/party service |
| Mode | IDGameMode.cpp:61 RoundTick cộng hold seconds, chỉ kết thúc khi hết giờ; IDGameState.h:22 RemainingSeconds=600 | Tách cấu hình mode rồi mới thêm Domination/Beacon Rush/TDM; không ghi đè Timed Hold đang được user yêu cầu ở task trước |
| Deploy | IDGameMode.cpp:31 RestartPlayer luôn đặt ở x=±4200, y ngẫu nhiên; :59 timer hồi sinh 5 giây | Danh sách robot còn dùng được và chọn điểm spawn do server kiểm tra; tính lại tính hợp lệ tại thời điểm deploy |
| Giới hạn quân | HandleRobotDestroyed luôn hẹn respawn, chưa có roster đã tiêu hao | Giới hạn lượt dùng theo mode; Titan là một lựa chọn deploy riêng theo thiết kế được chốt, không mặc định coi biến hình hiện tại là tương đương |
| Thắng/thua | RoundTick dùng tổng hold-time; BlueTickets/RedTickets còn lưu ở state nhưng không cập nhật ở vòng trận | Luật thanh beacon/loại hết đội/TDM score và xử lý timeout; để tham số chưa xác minh ở trạng thái pending |
| Capture | IDMatchRules.h:6 Capture bước .2 mỗi giây; tranh chấp giữ progress; thiếu người cũng giữ progress | Đo lại live: capture/neutralize, reset khi bỏ điểm, tranh chấp, nhiều robot, ảnh hưởng cao độ; không suy đoán từ giao diện |
| Map | IDArena.cpp:47 nền 110x75 mesh cube chuẩn; :125 tạo 5 survey pad, có kho/cargo/cover | Một map gốc procedural chưa phải bộ map War Robots; kiểm tra vai trò tuyến giữa, tuyến vòng, sniper, brawler, spawn protection |
| FFA/Push/PvE | Trong GameMode/GameState đã đọc chưa có lựa chọn mode/team FFA, payload/checkpoint hoặc swarm stages | Module mode riêng; không gán nhãn hoàn thành vì có bot bù người trong 6v6 |

Đọc source, không chạy lại test/game cho thay đổi tài liệu. Các test hiện có `IDIntegrationTests.cpp:182` TimedDesert và `Tests/match_rules.cpp` kiểm chứng luật Timed Hold của dự án; chúng không chứng minh parity với War Robots.

## Scale cần đo trước khi mở rộng map

UE mặc định dùng cm: nền 11000×7500uu tương ứng 110×75m; hai spawn cách nhau khoảng 8400uu; capture radius 650uu. Source `IDWeaponCatalog.cpp:15` Bastion medium range 6500uu; :16 Sunthread 8500uu; :21 Stillwatch 12000uu. Các con số hiện tại cho thấy súng dài có thể bao phủ gần hết map, chưa có bằng chứng cùng tỷ lệ chiến thuật với War Robots. Đây là phân tích source, không phải kết luận trận thực tế luôn bắn xuyên cover.

Không chỉ phóng to map: đo thời gian từ spawn tới beacon, tỷ lệ quãng đường/tầm súng, chiều cao cover/hardpoint/camera, khoảng trống capsule/Titan và số đường thoát dưới hỏa lực. Nếu dùng thế giới thu nhỏ có chủ đích, phải thống nhất quy đổi HUD, projectile speed, splash, camera và locomotion. Tọa độ hiện tại không được tự gọi là khoảng cách chuẩn của War Robots.

## Các lát triển khai đề xuất

**P0 — chốt mode và dựng phòng thử:** giữ Timed Hold như mode riêng. Viết bảng luật có version/source cho một mode mục tiêu, rồi dựng test-map gốc gồm base an toàn, beacon và cover thử nghiệm. Kiểm chứng deploy hợp lệ/hết robot, hết trận không hồi sinh, timeout/hòa, join/leave và hai client nhận cùng kết quả. Thiết lập replay/telemetry trước khi so sánh cảm giác.

**P1 — Beacon Rush và Domination:** dùng cùng map/capture nhưng khác tập spawn. Test beacon mất quyền sau khi mở menu, bị contest, vị trí spawn có vật cản, team giả mạo và RPC deploy lặp. Test tiêu hao roster và end condition. Công thức thanh beacon và capture chưa đo phải ghi rõ pending, không hardcode theo suy đoán. Map có tuyến vào beacon và đường vòng, tránh một vị trí khống chế toàn bộ spawn; dùng trace/capsule và playtest hai phía để kiểm chứng.

**P1 — TDM:** score kill/change robot, spawn theo mode và điều kiện hết giờ theo nguồn được chốt; regression test không cộng đôi do callback chết hoặc disconnect. HUD không hiện mục tiêu beacon gây nhầm.

**P2 — mode khác:** FFA/token, custom room, Push/checkpoint, Extermination/modifier và rotating presets là các phạm vi riêng. Mỗi mode cần server state, HUD, bot objective và integration test riêng. Không giả định backend ranked/economy đã có vì client lưu profile được.

**Mobile/network — tiêu chí đề xuất, chưa đạt:** chọn thiết bị đích và budget trước; đo trận đủ 12 robot đang bắn, smoke và vụ nổ cùng lúc. Chạy render build/cooked build, không NullRHI; test mất gói/độ trễ bằng network emulation và dedicated/listen server phù hợp, nhiều client riêng. Phải báo p95 frame/GPU time, replication traffic và số effect đang sống; không công bố 30/60fps nếu chưa đo.

## Bàn giao

Chỉ tạo file này. Đã đọc chọn lọc GameMode/GameState/MatchRules/Arena, test liên quan; truy cập nguồn bằng web và ghi rõ redirect/lỗi. Không sửa source, asset, config, không build, không commit/push. Phần cần bổ sung là quan sát live có version và gameplay render thực tế để đo các thông số chưa có tài liệu.
