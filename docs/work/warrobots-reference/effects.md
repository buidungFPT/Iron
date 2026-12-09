# VFX/audio vũ khí: bằng chứng, khoảng cách và lát triển khai

Ngày khảo sát: **07/12/2026**. Phạm vi nghiên cứu; chưa sửa C++/asset/config, chưa build hoặc chạy game. Kết luận chính: IronDawn đã có đường tính damage/projectile/status nhưng phần thể hiện chiến đấu vẫn là prototype: đường debug và quả cầu màu. 300 cấu hình/mesh không tương đương 300 bộ hiệu ứng hoàn thiện. Nên hoàn tất một vòng bắn–trúng–nổ–trạng thái–chết trên vài đại diện trước khi phủ toàn catalog.

## 1. Nguồn và mức chứng cứ

Tất cả URL dưới đây được tra cứu ngày 07/12/2026. “Đọc văn bản” không có nghĩa đã xem frame hoặc nghe âm thanh gameplay.

| Nguồn | Ngày/phiên bản | Điều thực sự xác nhận | Giới hạn |
|---|---|---|---|
| [Pixonic: Remastered phát hành](https://pixonic.com/news/555) | 21/10/2020 | Nhà phát triển cho biết đã cập nhật model/VFX/audio cho 81 robot, 109 vũ khí; dùng PBR, tối ưu kiến trúc VFX; có preset phục vụ thiết bị yếu | Đọc toàn văn. Số liệu lịch sử, không phải tổng arsenal hiện nay hoặc bằng chứng FPS trên máy của user |
| [Remastered First Look](https://warrobots.com/en/posts/312) | 23/04/2020 | Vũ khí có hiệu ứng/âm thanh riêng; mục tiêu giữ cảm giác và cơ chế khi đổi kỹ thuật | Đọc văn bản; đây là kế hoạch trước phát hành, không chép thông số preset làm cấu hình UE |
| [Patch 7.7.7](https://warrobots.com/news/348) | 10/12/2021 | Siren/Harpy phóng rocket tạo vùng damage + FREEZE/BLAST; tác dụng vùng và trạng thái là hai lớp cần thể hiện | Đọc toàn văn. Không khẳng định radius/thời lượng hiện tại. Bản vá cũng sửa thời điểm nổ khi Luchador chạm đất: VFX phải đồng bộ sự kiện gameplay |
| [Patch 12.4](https://warrobots.com/news/1001-war-robots-12-4-update-notes) | Tiêu đề 12.4; trang ghi 26/10/2026 nhưng nội dung event ghi 22/9 | Có vũ khí charge-up Iaraghi; Ultimate Shell tăng tốc rồi nổ/đẩy đối phương; Ultimate Rime/Glacier gắn Freeze + explosive | Đọc toàn văn. Ngày nội dung không nhất quán; không lấy làm mốc phát hành chính xác hay bộ stat live bắt buộc |
| [Scald chính thức](https://warrobots.com/en/equipments/84) | Không ghi ngày; nguồn legacy | Search index chính thức mô tả projectile cháy và nổ sau nhiều hit gây damage xung quanh | **Chỉ snippet**; mở URL chuyển về homepage. Cơ chế nên xác minh trong client hiện hành trước khi sao đặc tả |
| [Ember library chính thức](https://warrobots.com/base/robot-weapons/ember) | Thư viện hiện hành, ghi released 3.2 trong snippet | Snippet phân loại Flamethrower; Splash Damage là vùng nhỏ của projectile, giúp trúng mục tiêu | **Chỉ snippet**, trang không mở được qua công cụ. Không suy từ ngọn lửa thành burn DoT bắt buộc |
| [Weapon Mechanics, wiki cộng đồng](https://warrobots.fandom.com/wiki/War_Robots_Wiki:Weapon_Mechanics) | Không xác lập phiên bản live; mở được | Phần Freeze mô tả meter/snowflake và tinh thể băng; Blastcharge mô tả tích lũy, báo vòng phạm vi rồi phát nổ | Nguồn thứ cấp, có thể cũ. Đây là **mô tả văn bản**, chưa trực tiếp nhìn thấy. Không dùng radius/giây từ wiki làm số chuẩn |
| [Pixonic: Sound Designer](https://pixonic.com/news/818) | Index tin Pixonic ghi 06/10/2026 | Snippet xác nhận bài của Lead Sound Designer Ilya Viktorov, công việc audio rộng hơn đưa file vào game | Trang mở lỗi; không suy diễn quy trình mixing/codec/engine War Robots từ tiêu đề |

**Video cần xem có kiểm chứng ở vòng sau:** [trailer Remastered](https://www.youtube.com/watch?v=fY6glEiLQ-g) là video nhúng trong bài phát hành Pixonic; [new weapon Ember](https://www.youtube.com/watch?v=5rU5uZUOytc) là kết quả tìm kiếm, cần xác minh lại chủ kênh. Embed/watch không truy cập được bằng công cụ lần này. **Chưa xem frame, chưa nghe tiếng, không có timestamp đã kiểm chứng.** Không khẳng định màu muzzle, độ dày beam, hình khói, thời lượng flash hay âm sắc chính xác của WR. Chưa có chứng cứ chính thức đủ chi tiết cho sequence robot chết hiện hành; đánh dấu chưa rõ thay vì mô tả bịa.

## 2. Đối chiếu source hiện tại

Dòng source theo snapshot khảo sát; session khác có thể đang sửa nên cần kiểm tra lại khi triển khai. Đường dẫn tương đối từ `/home/hiepcao/IronDawn`.

| Lớp thể hiện | Bằng chứng hiện có | Khoảng trống đã xác nhận qua đọc code |
|---|---|---|
| Muzzle / multi-barrel | `Source/IronDawn/IDRobot.cpp:406` lấy mesh bounds, dòng 407 đặt muzzle ở maxX + 5, tâm Y/Z | Chưa socket hay transform từng nòng. Mesh nhiều nòng và ống ở Z lệch chưa có muzzle riêng. Không có muzzle flash/âm thanh bắn trong FireWeapon |
| Tracer / beam / chain | `IDRobot.cpp:469` và `:473` dùng MulticastShot; dòng 476 DrawDebugLine màu catalog, 0.12 s | Beam/chain/hitscan cùng đường debug, chưa lifecycle beam start/update/stop hay hiệu ứng charge. Không dùng debug line làm sản phẩm shipping |
| Projectile / rocket / mortar | `IDWeaponProjectile.cpp:18` sphere engine; `:31` tint/scale; `:66` sweep bằng trace | Có vật thể replicate và va chạm server; chưa rocket body riêng, trail, khói, âm thanh bay. Đổi màu sphere chưa thể hiện loại delivery |
| Impact / shield / splash | `IDRobot.cpp:374` ResolveWeaponImpact; dòng 384 gọi đường debug thẳng đứng bằng SplashRadius; `IDWeaponProjectile.cpp:73` impact rồi Destroy | Hit không mang normal/surface/shield trong RPC VFX; direct hit không splash còn return trước thông báo. Chưa spark, impact decal, shield ripple, shockwave hay tiếng nổ |
| Burn / corrosion | `IDRobot.cpp:349`–355 lưu DamageOverTime; `IDRobot.h:84` mảng thường | DoT server tồn tại; chưa trạng thái trình diễn replicate để client gắn/tắt lửa, corrosion hoặc khói. Lửa trang trí không chứng minh damage DoT và ngược lại |
| Freeze / EMP / root / suppression | `IDRobot.cpp:358`–372 cập nhật timer; `:329` OnRep_MovementEffects chỉ đổi MaxWalkSpeed; `:614`–616 replicate timer | Một số timer đã tới client nhưng chưa material/particles/status icon lifecycle trong hàm này. Không có meter tích lũy Blastcharge trong enum `IDWeaponCatalog.h:5` |
| Chết / wreck | `IDRobot.cpp:486` chết một lần, dừng di chuyển, tắt collision; `IDGameMode.cpp:57` lifespan 4 giây | Chưa death VFX/audio, debris hay wreck transition ở các đường này; `IDRobot.h:30` Health replicated thường, chưa OnRep death; cần event không mất vì actor bị unpossess/despawn |
| Pipeline / mobile | `IronDawn.Build.cs:2` chưa Niagara trong dependency; `Config/DefaultEngine.ini:12` mobile forward, `:13` MobileHDR=False | Chưa pipeline Niagara từ combat C++. Không được thiết kế hiệu ứng phụ thuộc bloom HDR/distortion rồi mặc định chạy được trên preset hiện tại |

Tìm kiếm chọn lọc `Sound|Audio|Niagara|Particle|SpawnEmitter|PlaySound|Shake|Decal` trong IDRobot/IDWeaponProjectile không thấy hook trình diễn chiến đấu tương ứng. Đây là kết quả trong phạm vi file đã đọc, không chứng minh toàn project không có bất kỳ sound/asset nào.

## 3. Thiết kế gốc đề xuất cho IronDawn

Các mục dưới đây là **đề xuất**, không phải quan sát chính xác WR. Giữ damage/hit trên server; cosmetic trên client; dedicated server không spawn VFX/audio. Không tải/copy texture, particle, tiếng hay icon từ WR.

- **Muzzle:** transform riêng theo family/nòng, flash hướng theo nòng; kinetic chớp ngắn và recoil nhỏ, energy có core sáng bằng màu vật liệu, rocket có exhaust burst. Không chỉ gán mọi loại một sprite màu khác.
- **Flight:** kinetic dùng tracer chọn lọc để giảm nhiễu; beam giữ endpoint từ trace hợp lệ và tắt ngay khi ngừng bắn; plasma dùng mesh emissive + trail ngắn; rocket trail cong bám projectile, mortar nhìn rõ quỹ đạo. VFX không quyết định damage.
- **Impact:** metal spark trên robot, dust/debris trên nền, shield ripple trên shield; dùng normal xoay decal/impact. Explosion chia core flash, shock ring, sparks, smoke tail; kích thước visual lấy SplashRadius server nhưng không dùng cạnh khói làm ranh damage giả.
- **Status:** burn có ember + flame nhỏ, corrosion chảy/giọt màu riêng, freeze phủ mask băng và icon, EMP điện gián đoạn, root vòng neo chân. Dùng silhouette/icon khác nhau ngoài màu để đọc được khi tắt bloom và trên màn nhỏ. Chỉ có hiệu ứng khi trạng thái gameplay đang active; cleanse/death/despawn phải tắt.
- **Death:** event duy nhất chạy flash/sparks, một số mảnh vụn cosmetic có cap, thân chuyển wreck cháy/khói rồi fade theo lifespan; không nhầm robot nổ do ability còn sống với robot bị tiêu diệt.
- **Audio:** thư viện âm thanh tự tạo hoặc có license: fire transient, sustain loop (beam/flame/rotary), release tail, reload, impact theo surface, explosion theo cỡ, status onset/clear, death riêng. Loop quản lý theo actor/weapon và dừng khi đổi súng/chết/mất relevance. Attenuation + concurrency ưu tiên tiếng của người chơi, hit đang nhận và cảnh báo gần; tránh 6 nòng nhân âm lượng không kiểm soát. Chưa có phép nghe/đo nên không định nghĩa pitch/EQ như WR.

Payload cosmetic nên đóng gói ID vũ khí **tại thời điểm bắn** + sequence/seed + muzzle/endpoint + impact normal/type + radius. Hiện RPC tra GetWeaponDefinition khi nhận có rủi ro đổi vũ khí giữa lúc bay/nhận event làm hiệu ứng dùng sai profile. Snapshot ID trong projectile đã có; giữ ID đó khi phát impact. Tách shot và impact events; beam/status bền cần replicated state để tái tạo khi client vào relevance giữa chừng. Unreliable event chỉ dành transient chấp nhận mất, không là nguồn duy nhất cho loop/status/death.

## 4. Thứ tự và tiêu chí nghiệm thu

| Ưu tiên | Lát triển khai | Tiêu chí nhìn/nghe và kiểm tra |
|---|---|---|
| P0.1 | Contract cosmetic + muzzle; một cannon, laser, rocket làm vertical slice | Bắn 3 loại vào robot/nền/shield: phân biệt được muzzle–flight–impact; spawn đúng nòng ở mọi góc turret; impact không xuyên tường; không còn debug line khi đóng gói |
| P0.2 | Audio tối thiểu + networking | Listen server + 2 client: một shot đúng một transient mỗi máy liên quan, không nhân đôi người bắn; rocket trúng sau đổi súng vẫn đúng profile; dedicated server không tạo cosmetic. Loop dừng khi nhả bắn, reload, chết, đổi vũ khí và actor bị hủy |
| P0.3 | Splash/death/status lifecycle | Splash radius visual tương ứng metadata gameplay và occlusion đã tính; status bắt đầu/refresh/cleanse/expiry có phản hồi đúng, không để emitter mồ côi; robot chết đúng một lần trên các client, không biến mất trước tiếng/flash; late relevance không để beam/status bị kẹt |
| P1 | Mở rộng profile theo delivery/effect, không nhân bản 300 bộ | Mọi cấu hình trỏ về profile hợp lệ; shotgun/rotary, artillery, chain, flame, cryo, acid, EMP có khác biệt hình/nhịp/âm rõ; variant thay lực/chi tiết theo thiết kế, không đổi hitbox; test nòng multi-barrel, Titan và điểm bắn gần tường |
| P1 | Scalability/performance | Android ARM64 thực tế ở mobile HDR off: ghi model máy, API, preset, độ phân giải, nhiệt độ/thời gian test. Scene stress 12 robot đồng loạt bắn, nhiều death/status; log frame time p50/p95/p99, CPU/GPU, overdraw, instance/voice count. Chốt ngân sách sau baseline; chưa có số đo để tuyên bố đạt 30/60 FPS |
| P2 | Polish có kiểm soát | Charge-up telegraph, reload animation, camera impulse có setting, near-miss/occlusion mix, wreck/debris LOD. So sánh clip cùng góc/khoảng cách với bản mẫu được phép xem, đo timing thay vì “trông giống” |

## 5. UE 5.4/mobile: lựa chọn có căn cứ

[Epic Niagara 5.4 Scalability and Best Practices](https://dev.epicgames.com/documentation/en-us/unreal-engine/scalability-and-best-practices-for-niagara?application_version=5.4) xác nhận instance/emitter overhead, Effect Types để cull/scale theo platform, pooling giảm allocation, và lựa chọn CPU/GPU phải dựa profile thiết bị. Áp dụng: tái sử dụng vài system có user parameters; pooled impact, culling theo khoảng cách/tầm nhìn; Low giảm smoke/debris/lights, vẫn giữ tín hiệu hit/status; kiểm soát bounds để beam không mất ở góc nhìn. Fixed bounds cho effect nhỏ, không mặc định bounds khổng lồ cho tracer dài. VFX geometry tắt collision/shadow nếu không cần; tránh translucent layer phủ toàn màn hình.

[UE 5.4 release notes](https://dev.epicgames.com/documentation/de-de/unreal-engine/unreal-engine-5.4-release-notes?application_version=5.4) ghi Niagara Data Channels là experimental và không khuyến nghị ship ở 5.4. Không lấy ví dụ Systems-as-a-Service của UE mới làm dependency bắt buộc. Bắt đầu bằng pooled systems ổn định; Lightweight Emitters/Data Channels chỉ thử sau khi baseline đã đo. Không đề xuất Niagara Fluids/GPU-heavy smoke làm mặc định cho mobile.

## 6. Kiểm tra đã thực hiện và phần chưa xác nhận

Đã đọc handoff, dùng rg/sed chọn lọc các file nêu trên, kiểm tra không có `graphify-out/graph.json`; đọc quy tắc graphify và dùng fast path tra source có mục tiêu, không tạo graph mới. Đã browse nguồn chính thức và wiki, ghi rõ trang mở lỗi/redirect và snippet. Không tải asset có bản quyền. Chỉ ghi file **`/home/hiepcao/IronDawn/docs/work/warrobots-reference/effects.md`**.

Chưa chạy game, build, automation, profiler, audio playback, Android capture hoặc xem frame WR. Chưa thể xác nhận màu/độ sáng/tốc độ/âm sắc, chất lượng visual thực tế, mobile GPU support, hoặc parity với client WR hiện hành. Bước tiếp cần capture mẫu được phép truy cập, có version/preset/thiết bị và timecode thật; sau đó mới chốt art/audio target và budget bằng measurement.
