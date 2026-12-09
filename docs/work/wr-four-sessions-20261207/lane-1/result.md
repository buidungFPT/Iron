# Phiên 1 — combat runtime

## Phạm vi và thay đổi
- Chassis 0 Medium/Medium, 1 Light/Light, 2 Heavy/Heavy, Titan Beta/Beta/Alpha. Validate loadout nguyên khối trên authority; mỗi súng có magazine/reload/cadence/spin riêng, mesh/muzzle riêng. Legacy WeaponIndex/Ammo/ReloadRemaining phản chiếu slot 0. Bot chọn súng đúng mount.
- Aiming server kiểm LOS/range cho homing acquisition, clamp điểm bắn từ muzzle; giữ sweep projectile/substep/gravity/chain/cover đang có. Turret pitch theo base aim; giữ camera/movement/gait hiện có, không thay art.
- Damage kind kinetic/energy/explosive; shield policy Aegis/Ancile/physical hướng trước/absorber theo thời gian, shieldbreaker giữ capacity và xuyên energy absorber, defense points, green ceiling/grey repair. Đây là policy/tuning IronDawn đại diện; không phải mọi ngoại lệ WR.
- Status control buildup/active/immunity riêng, catalog CC 25/hit, instant source vẫn cho phép 100; cleanse xóa DOT/control + immunity. DOT refresh theo nguồn, cleanup khi chết; vòng tick dùng bản sao tránh invalid reference khi DOT gây chết.
- Ability scout dash khóa primary trong .5s; heavy timed absorber 3s; assault repair theo grey ceiling. EMP chặn active skill/module/orbital.
- Titan legacy không biến pawn sống. InitializeTitan chỉ authority, pawn chưa possess; match lane 3 chịu charge/roster/once-per-match.
- ApplySupportBuild tiêu thụ snapshot lane 2 một lần, validate nonfinite/range/mount/weapon count. Upgrade/pilot/specialization ảnh hưởng health/damage/speed, từng weapon có upgrade damage scale; module repair/cleanse hoặc buff có timer; drone chỉ repair nếu build chọn; mothership chọn mới kích hoạt được, heal ally/grey + cleanse. Bỏ drone heal hardcode luôn bật.

## File sửa
Source/IronDawn/IDRobot.h
Source/IronDawn/IDRobot.cpp
Source/IronDawn/IDWeaponCatalog.h
Source/IronDawn/IDWeaponCatalog.cpp
Source/IronDawn/IDCombatTests.cpp
Source/IronDawn/IDArsenalTests.cpp
Tài liệu chỉ lane-1. Không commit/push; Git không nhận repository nên chỉ có snapshot Robot ban đầu và hash nguồn bàn giao, không có Git diff tin cậy. Không sửa file ownership lane khác.

## Kiểm chứng
- Test-first HardpointValidation: red-build.log, build exit 6, lỗi đúng API chưa tồn tại.
- build.log: phần Robot compile, linker bị chặn bởi lane 2 đang triển khai AddItem/MigrateInventory.
- check.log: build hoàn tất, full Scripts/test.sh exit 255: 12 success/3 failed trên source đang thay song song. Đã sửa nguyên nhân Arsenal/Demo: fixture spawn trước BeginPlay chưa có slot; khởi tạo trong PostInitializeComponents. Integration test cũ phải cập nhật Titan và loại weapon mesh khỏi kiểm tra imported hull (lane 4 ownership).
- check-final.log: build qua, Arsenal/Demo đã qua; chỉ ImportedRobotAppearance còn fail do assertion cũ của lane 4. verification.log kiểm tra lại sau bổ sung attribution/ma trận shield/defense: BUILD + full Scripts/test.sh EXIT 0, 18 automation Success, 0 Fail. Match standalone C++ rules cũng qua trong Scripts/test.sh. Source các lane thay đổi song song nên đây vẫn là kiểm chứng interim, lane 4 phải kiểm cuối sau tất cả READY. Mọi lượt có flock chung; do có UBT bên ngoài khóa, lượt cuối thêm -WaitMutex thay vì dừng tiến trình khác.

## Nguồn và giới hạn
Đã đọc context/sources/gameplay/movement và effects theo phạm vi. Dùng hành vi khái quát đã ghi nguồn trong tài liệu tham chiếu; không đưa con số balance live mới. Mount chassis hiện có, 35% grey damage, defense formula, immunity 3s, buildup 25, charge và ability timing là thiết kế IronDawn chưa đo WR live.
P0 còn cần lane 4: nối trusted inventory snapshot vào deployment, HUD per-slot/status/grey cap, cập nhật integration assertions, kiểm chứng cuối khi các READY xong. Server inventory snapshot là API tin cậy nội bộ, KHÔNG cho client gửi stat. Repair/ApplyCombatLoadout là server APIs không phải RPC.
P1 chưa có continuous reload, heat/charge-release weapon, BLAST riêng, stealth phase, hardpoint fire selection từng khẩu, nhiều ability riêng Titan, homing lock acquisition delay. Status chỉ CC có buildup/immunity; DOT burn/corrosion vẫn một channel mỗi nguồn. Source DOT được giữ bằng weak pointer, status control lưu Source replicated, xóa khi cleanse/hết immunity. Physical shield policy dùng hướng attacker thay vì volume va chạm riêng. Support có hiệu lực theo snapshot nhưng không tuyên bố parity mọi pilot/drone/module.
P2 chưa có accounts/matchmaking/backend/anti-cheat/dedicated hosting/payment/live events; không triển khai dịch vụ hoặc production. Chưa chạy >=2 client, Android/mobile, rendered/audio capture, FPS/parity đo thực tế. NullRHI chỉ kiểm logic. Không gọi sản phẩm hoặc WR parity hoàn tất.

## Bàn giao cuối
Đã ngừng sửa source. Hash sáu file trong source.sha256 đã kiểm lại OK. verification.log là evidence cuối: build thành công và 18/18 automation qua, exit 0. Assertion Integration cũ đã được lane 4 cập nhật trong phạm vi sở hữu của họ trong lúc kiểm; lane 1 không sửa test Integration/Demo. Bản sao report lưu verification-report.json để tránh report chung bị ghi đè. API runtime hoàn tất trong api.md; READY nghĩa bàn giao phạm vi với các giới hạn trên, không phải xác nhận toàn sản phẩm/WR parity.
