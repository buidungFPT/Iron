# Phiên 2 — bàn giao

## Đã triển khai
- Save schema v2 ở cùng slot v1, migration giữ tên/credits/XP/selected slot/chassis/level, tạo GUID slot/robot/item ổn định và lưu migration ngay. Từ chối ghi đè save phiên bản tương lai. Sanitize item level/catalog/duplicate GUID/mount và dữ liệu specialization/components.
- Inventory weapon + pilot/drone/mothership/turret; 5 builds, mỗi build 2 hardpoint đúng catalog hiện có. Validate ownership, double equip cùng/cross slot và unknown instance. Legacy APIs tương thích.
- Upgrade robot health và weapon damage thành snapshot stat thật; support recruitment/equip/upgrade, pilot train/retrain một skill trong ba lựa chọn, drone repair/damage, orbital repair + turret, specialization base/cell/permanent/passive/active module.
- Snapshot được trả theo bản sao, không sửa output nếu invalid. Robot runtime và controller adapter thuộc lane 1/4; source hai lane đã có ApplySupportBuild/GetCombatBuild/AwardMatchOnce khi kiểm tra bàn giao, chưa xác nhận chạy thực tế.
- Workshop components/weapon crafting local tức thời, local task ba trận/claim một lần. Reward ledger match ID giữ qua save/reload, duplicate không thưởng lại. AwardMatch cũ giữ nguyên để tương thích; luồng tích hợp phải dùng AwardMatchOnce.
- Support catalog đại diện 8 entry; một số entry cùng hiệu ứng, không tuyên bố parity. Không online rating/intel giả, không payment/backend/shop.

## File thuộc phạm vi
Source/IronDawn/IDProgression.h
Source/IronDawn/IDProgression.cpp
Source/IronDawn/IDProgressionTests.cpp
Source/IronDawn/IDProgressionInventory.cpp (mới)
Source/IronDawn/IDInventoryTypes.h (mới)
Source/IronDawn/IDInventoryCatalog.h (mới)
Tài liệu chỉ trong docs/work/wr-four-sessions-20261207/lane-2/; originals trong before/, hash bàn giao trong source.sha256. Git không hoạt động; không init/repair/commit/push. Đã so diff file cũ và đọc file mới; không sửa Robot/Controller/HUD/frontend/build dependency.

## Kiểm chứng
- Khóa chung /tmp/irondawn-wr-four-sessions.lock được dùng cho mọi build/test.
- Lượt build đầu: Scripts/build.sh exit 6 do UBT khác đang chạy (build.log).
- Lượt build + test: exit 6 linker IDGameMode.cpp FUniqueNetIdWrapper::ToString; phần progression biên dịch, test chưa chạy (verification.log).
- Retry script: conflict UBT; sau đó chạy Build.sh IronDawnEditor Linux Development /home/hiepcao/IronDawn/IronDawn.uproject -NoHotReload -WaitMutex && bash Scripts/test.sh dưới khóa. Exit 6: compile IDProgression.cpp, IDProgressionInventory.cpp, IDProgressionTests.cpp thành công; IDRobot.cpp:249 lỗi auto* từ TObjectPtr (verification-final.log). CoreOnline đã được lane khác thêm, lỗi linker trước cần xác nhận lại sau khi compile hoàn tất.
- Automation mới IronDawn.Progression.Inventory bao phủ migrate v1, mount/duplicate/ownership, stat upgrade/support, specialization unlock/deselect/permanent, reward replay, local task, crafting, GUID/weapon level persistence và insufficient funds. Hai automation Rules/Persistence cũ được giữ. CHƯA CÓ KẾT QUẢ CHẠY TEST, không gọi pass.
- Không kiểm chứng runtime, nhiều client, visual/audio/mobile. Đây là kết quả interim trên workspace sửa song song, không phải kiểm chứng cuối sản phẩm.

## Nguồn và quyết định
Đã đọc context.md, sources.md, gameplay.md phần progression/support, catalog và source thực tế. Đã mở lại https://warrobots.com/news/388 và https://warrobots.com/news/395-war-robots-110-update-notes ngày 2026-12-07. Specialization theo base unlock/permanent vs selected passive; không dùng hệ module cũ. Pilot skill có chọn/retrain; không mô phỏng random roll cũ. Mọi cost, level cap, multiplier, starter grant, component threshold, task reward trong implementation/API là thiết kế IronDawn, không balance live WR.

## Gap và bước phiên 4
P0: chạy lại build/test sau khi owner sửa compile IDRobot.cpp; nối đầy đủ snapshot trên authority và kiểm runtime. API/type dùng đúng tên trong api.md/header. Save local không là authority multiplayer; chỉ standalone/prototype đáng tin trong phạm vi local.
P1: workshop chưa có timer queue; pilot chỉ một skill/chưa cây nhiều rank; specialization chỉ attack/defense, chưa class tree/module alternatives từng cell; support đại diện repair/damage, chưa mọi hiệu ứng/catalog WR. Titan inventory/upgrade riêng chưa có. Robot ID hiện theo robot của slot, EquipRobot là đổi chassis giữ level (legacy behavior), không hệ giao dịch robot riêng. Một mothership/turret mỗi build thay vì fleet account-wide. Không UI inventory riêng trong lane này.
P2: account/backend inventory, trusted economy, matchmaking/clan/league/shop/payment/telemetry/anti-cheat/reconnect hosting chưa triển khai. Rating/intel online không giả lập; chỉ task/match ledger local thật.
Save failures cảnh báo, không đảm bảo giao dịch bền vững như DB; reward ledger không prune để giữ chống replay. Các giới hạn này phải giữ trong coverage cuối.

Đã ngừng sửa source; READY là bàn giao phạm vi, không nghĩa test pass.
