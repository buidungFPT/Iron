# Kiểm kê cơ chế toàn sản phẩm War Robots

Ngày 07-12-2026 — 171 mục đối chiếu, 10 nhóm. Đây là danh sách coverage mở rộng, **không phải danh sách toàn bộ item** hoặc xác nhận IronDawn đã có các tính năng này.

E = có tài liệu chính thức xác nhận sự tồn tại; H = nguồn chính thức lịch sử; T = thử nghiệm/cohort; U = cần kiểm tiếp; D = tiêu chí kỹ thuật đề xuất cho IronDawn, không mô tả code nội bộ WR. E không đồng nghĩa đã xác minh mọi con số live. Nguồn Sxx tra trong sources.md. Cột nghiệm thu là đề xuất triển khai của đợt này.

Các phiên triển khai đang thay đổi source. Không dùng snapshot trước để chấm trạng thái thiếu/đạt hiện tại. Mọi mục bắt đầu ở “chưa audit”; phiên tích hợp phải gắn file/test/evidence trước khi đánh dấu hoàn thành.

## A. Điều khiển và cảm giác robot — phiên 1 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| A01 | Move/strafe/turn | D · S23 | Đo tốc độ, gia tốc, leo dốc và scale cm/m. |
| A02 | Chân, thân và turret độc lập | D · S30 | Bước chân khớp vận tốc; ngắm không xoay sai chân. |
| A03 | Camera third-person và va chạm | D · S30 | Cover sát tường không gây bắn xuyên vật cản. |
| A04 | Auto/manual target và cycle | E · S23 | Giữ/chuyển mục tiêu ổn định, UI rõ lựa chọn. |
| A05 | Ưu tiên mục tiêu | E · S23 | Có setting; trọng số tự chọn phải ghi đề xuất. |
| A06 | LOS, range, lock acquisition/loss | D · S23 | Server kiểm tra lại mục tiêu tại phát bắn. |
| A07 | Touch và keyboard/mouse | D · S04 | Thao tác tương đương; tránh input kẹt khi mở menu. |
| A08 | Remap/scale combat HUD | E · S04 | Lưu layout, reset default, safe area. |
| A09 | Jump/dash/flight/hover | H · S22 | Test collision, landing và không vượt ranh map. |
| A10 | Teleport đi/về, cancel | E · S07 | Vị trí đích hợp lệ; không teleport vào vật cản. |
| A11 | Melee và va chạm trong ability | E · S07 | Một đòn không nhân hit từ cùng contact. |
| A12 | PhaseThrough xuyên chassis | U · S09 | Kiểm rõ xuyên robot hay cả môi trường; không tự suy. |

## B. Vũ khí và sát thương — phiên 1 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| B01 | Light/Medium/Heavy hardpoints | E · S07 | Chặn sai mount; mỗi nòng có transform đúng. |
| B02 | Titan Alpha/Beta | H · S22 | Không cho lắp sang chassis thường. |
| B03 | Magazine/reload từng hardpoint | D · S25 | Bắn/nạp một khẩu không reset khẩu khác. |
| B04 | Salvo/burst/pellets | D · S08 | Đếm projectile và damage không nhân ngoài định nghĩa. |
| B05 | Reload cả băng và từng viên | E · S08 | Kiểm partial reload và giữ nút fire. |
| B06 | Reload while firing | U · S30 | Tra theo family, không áp chung mọi súng. |
| B07 | Heat/overheat/cooldown | E · S25 | Meter, pause và cooldown được server quản lý. |
| B08 | Hitscan/beam/projectile/guided | D · S30 | Mỗi delivery có bài test travel/occlusion riêng. |
| B09 | Arc/artillery và indirect fire | D · S30 | Min range, lock, vật cản cần đo riêng. |
| B10 | Chain/ricochet | E · S25 | Giới hạn target, bounce và duplicate hit. |
| B11 | Mines và delayed detonation | E · S07 | Owner chết/đổi round phải cleanup đúng. |
| B12 | Splash radius và shielding | D · S07 | Không coi mọi AoE đều bỏ qua mọi cover/shield. |
| B13 | Kinetic/energy/explosive/sonic | H · S03 | Damage channel và exception theo weapon definition. |
| B14 | Distance/continuous-fire scaling | U · S30 | Tách modifier khỏi damage gốc; tra từng family. |
| B15 | Life-steal/repair-on-hit | E · S25 | Không hồi từ hit không hợp lệ hoặc đồng đội. |
| B16 | Percentage/max-durability damage | E · S07 | Tách base damage, cap và damage type. |
| B17 | Weapon destruction và bảo vệ súng | E · S08 | Có ngoại lệ item; xác suất/ngưỡng chưa xác minh. |
| B18 | Damage chân/limp | U · S30 | Chưa có nguồn đủ chắc; cần capture, không bịa threshold. |
| B19 | Counterplay theo lớp weapon | D · S30 | Mỗi family cần profile shield/range/status thật. |

## C. Phòng thủ và trạng thái — phiên 1 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| C01 | HP hiện tại / grey / maximum HP | E · S23 | Tách damage thường, grey và giảm maximum. |
| C02 | Physical shield và hướng chắn | E · S07 | Trace theo hình học và hướng, không thanh shield toàn thân. |
| C03 | Ancile | U · S30 | Tra loại damage bị chặn và ngoại lệ hiện tại. |
| C04 | Aegis capacity/regeneration | E · S15 | Break, regen delay và owner lifecycle. |
| C05 | Absorber theo thời gian | E · S08 | Không giản lược thành Aegis nhiều HP. |
| C06 | Forcefield nhiều lớp | E · S07 | Giảm damage theo trạng thái, không lẫn physical shield. |
| C07 | Defense Points / mitigation | E · S02 | Tra công thức/cap; phân biệt giảm DP và xuyên DP. |
| C08 | Reflector và damage redirection | E · S25 | Không phản xạ đệ quy; tách blocked và returned damage. |
| C09 | Stealth / Invisibility | E · S08 | Không dùng chung flag; đo quy tắc lock/hit riêng. |
| C10 | Quantum Radar/Sensor | E · S02 | Range/active window và counter tương ứng. |
| C11 | Shieldbreaker | H · S23 | Tách bypass energy shield khỏi phá capacity. |
| C12 | Phase Shift/invulnerability | U · S30 | Test trạng thái mục tiêu, damage và capture khi phase. |
| C13 | DoT / corrosion | E · S25 | Stack, tick, source credit và expiry. |
| C14 | Freeze / Lock-down | E · S02 | Accumulation, active và immunity là ba state. |
| C15 | Suppression | E · S02 | Không chặn hoàn toàn fire nếu chỉ giảm damage. |
| C16 | EMP | E · S23 | Danh sách hành động bị khóa theo nguồn; không khóa tất cả. |
| C17 | Blind / Rust / Slowdown | E · S23 | Từng effect có counter, timer và icon riêng. |
| C18 | Blast accumulation/trigger | E · S25 | Không nổ mỗi viên nếu chưa đạt ngưỡng. |
| C19 | Deathmark / Taunt / Gravity | U · S30 | Tra semantics/source/counter trước khi triển khai. |
| C20 | CLEANSE / Anticontrol / immunity | E · S23 | Gỡ effect nào, tiêu charge nào, còn immunity nào. |
| C21 | Last Stand/Amplifier stacks | E · S02 | Ngưỡng, rearm, stacking và one-life/battle scope. |
| C22 | Repair ally / self / grey repair | E · S23 | Không vượt cap; source reward đúng. |
| C23 | Buff stacking và thứ tự tính damage | D · S02 | Đặc tả thứ tự riêng, test kết hợp nhiều nguồn. |

## D. Build, hỗ trợ và tiến trình trang bị — phiên 2 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| D01 | Nhiều Hangar Decks | E · S25 | Chọn từ kho hangar; giới hạn deploy do mode quản lý. |
| D02 | Stable item instance và inventory | D · S30 | Hai khẩu cùng definition vẫn là hai instance. |
| D03 | Equip/unequip/filter/sort/sell | D · S03 | Không mất nhầm item đang dùng; validate transaction. |
| D04 | Tier và MK1/MK2/MK3 | E · S06 | Mốc level/bonus khác nhau theo item/version. |
| D05 | Upgrade robot/weapon có stat thật | D · S10 | UI và snapshot combat dùng cùng dữ liệu. |
| D06 | Timer upgrade cũ | H · S11 | Giữ profile timer tách với cohort Spare Parts. |
| D07 | Spare Parts / instant upgrade | T · S10 | Cohort/config riêng, không tự bật cho mọi account. |
| D08 | Pilot tier/Training Center | E · S03 | Lọc tương thích, không gộp mọi pilot. |
| D09 | Pilot skill/rank/retrain | U · S26 | Cần xác minh level/cost/pool và Titan pilot riêng. |
| D10 | Legendary/Ultimate pilot compatibility | U · S08 | Tra đúng build/version, không suy theo tên. |
| D11 | Drone gắn robot, predefined skill | H · S20 | Không xây hệ chip tùy ý theo guide trước 8.8. |
| D12 | Drone level và unlock ability | H · S20 | Upgrade phải đổi hiệu lực runtime, không chỉ số level. |
| D13 | Specialization Base/additional | E · S02 | Permanent effects khác active module cell. |
| D14 | Active/passive module và Power Cells | E · S02 | Cost/cooldown/ownership phải server xác thực. |
| D15 | Titan Hull/Engine/Core và pilot | H · S22 | Tách progression Titan, tra pilot hiện hành bổ sung. |
| D16 | Mothership charge/ability | E · S23 | Charge source cần đo riêng; không chỉ một nút AoE. |
| D17 | Turret Support/Protection/Attack | E · S15 | Mỗi ship có slot compatibility. |
| D18 | Turret unequip destruction | E · S15 | Nếu giữ luật này phải có preview/confirm; đo lại live. |
| D19 | Mothership upgrade / turret không upgrade | E · S15 | Không nâng turret theo một level giả. |
| D20 | Components/crafting Workshop | E · S03 | Có sản xuất/nhận/lắp thực, không nút placeholder. |
| D21 | Special Edition vs Ultimate | E · S06 | Variant và Intel identity không được gộp sai. |
| D22 | Paintjob/skin và stat bonus | U · S30 | Tra license, bonus theo item; dùng asset riêng. |

## E. Mode, deployment và bản đồ — phiên 3 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| E01 | Domination | H · S01 | Base spawn; đo ticket/capture hiện tại, không dùng hold-score thay thế. |
| E02 | Beacon Rush | H · S01 | Spawn beacon theo ownership server tại thời điểm xử lý. |
| E03 | Team Deathmatch | H · S01 | Kill/replace/timeout và tie có test riêng. |
| E04 | FFA và token recovery | H · S21 | Không áp luật robot chết cấm dùng lại tuyệt đối. |
| E05 | Skirmish preset và ngoại lệ mount | H · S21 | Loadout do mode cấp, không làm hỏng inventory thường. |
| E06 | Rotating experimental queue | E · S04 | Rule set/reward/rating flags theo rotation. |
| E07 | Push payload | E · S24 | Majority, checkpoints, speed và terminal win. |
| E08 | Extermination PvE | E · S04 | Stages, wave AI, modifier, reward; không đổi bot 6v6 rồi gọi PvE. |
| E09 | Custom game/lobby | H · S01 | Roster/map/mode và reward policy tách ranked. |
| E10 | Quick match và mode selection | D · S12 | Queue là service, không giả timer tìm trận local. |
| E11 | 5 robot + 1 Titan / all-hangar | E · S25 | Rule chuẩn tách exception của FFA/Skirmish/PvE. |
| E12 | Titan charge/deploy một lần | H · S22 | Không biến robot đang sống thành Titan. |
| E13 | Capture/neutralize/contested | D · S01 | Xác minh radius/time/height/ability exception. |
| E14 | Spawn delay/protection/selection | U · S30 | Chưa chốt hằng số, không tự gọi chuẩn WR. |
| E15 | Mech-out / timeout / tie | D · S01 | Server kết thúc đúng một lần, reward không lặp. |
| E16 | Tactical Shift hazards/buff zones | E · S07 | Warning/active/recovery và mode eligibility tách nhau. |
| E17 | Ground Zero modifiers | E · S08 | Map rules có lifecycle, không buff toàn trận. |
| E18 | Map cover, elevation, LOS, boundaries | D · S30 | Đo đường đi, lane, cover và range bằng capture. |
| E19 | Map variants / seasonal environments | E · S03 | Content inventory riêng; không đổi collision do skin. |
| E20 | Spectate/elimination/redeploy flow | E · S07 | Report dismiss/reopen không làm tiêu slot. |
| E21 | Bots, waves và objective AI | D · S04 | Bot phải theo đúng luật loadout/ability/mode. |

## F. Kinh tế và tài nguyên — phiên 2 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| F01 | Silver / Gold / Platinum | E · S26 | Wallet typed, không dùng chung một credits cho mọi sink. |
| F02 | Modules currency | E · S26 | Tách khỏi module definition/instance. |
| F03 | Microchips / Memorium | E · S26 | Tách drone upgrade và pilot progression. |
| F04 | Power Cells / Keys | E · S26 | Consumption và chest transaction không trừ hai lần. |
| F05 | Thorium / Upgrade Tokens | E · S26 | Tách clan treasury, personal wallet và milestone costs. |
| F06 | D-Gems / premium offers | E · S26 | Receipt/entitlement online; không tự nối thanh toán. |
| F07 | Item components và Spare Parts | T · S10 | Hai loại nguyên liệu khác nhau; không gộp. |
| F08 | Source/sink ledger | D · S26 | Mỗi cấp phát/tiêu có transaction ID và lý do. |
| F09 | Battle rewards / Honor Points | E · S04 | Authoritative result và claim idempotent. |
| F10 | Workshop production slots | E · S03 | Server time; cycle/claim/stop và ad bonus đúng profile. |
| F11 | Daily/bonus tasks | H · S24 | Reset rõ UTC, không dựa clock client. |
| F12 | Battle Crates theo league | E · S04 | Tiến độ và reset riêng với Black Market. |
| F13 | Supply Center | U · S29 | Có cơ chế nhưng chưa xác minh pool/cooldown/ads live. |
| F14 | Boosters theo trận | U · S26 | Chưa chốt loại, auto-use và refund khi chưa deploy. |
| F15 | Premium entitlement | E · S16 | Expiry và bonus, chồng ngày; tra cohort upgrade khác nhau. |
| F16 | Black Market chest/Superchest | E · S13 | Version/cohort theo account; pool/odds chưa xác minh. |
| F17 | Black Market month reset | E · S13 | Auto-open key dư; không tăng sai leaderboard progress. |
| F18 | Hank shipyard / orbital store | E · S15 | Reward pool và cost phải cấu hình theo event/version. |
| F19 | Ultimate Luck / Supergame | U · S28 | Có công bố lịch sử; chưa xác minh quan hệ UI hiện hành. |
| F20 | Sell/scrap/resource compensation | D · S30 | Preview kết quả, tránh bán item đang equip. |

## G. Live events và vòng giữ chân — phiên 2 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| G01 | Event Hub | E · S03 | News, daily, tasks và extra rewards cùng event ID. |
| G02 | Event points / task milestones | E · S03 | Điểm theo lịch, không claim lại sau reconnect. |
| G03 | Operations free/premium tracks | E · S25 | Mốc free/paid và quest theo operation. |
| G04 | Data Pads categories/pools | H · S27 | Pool rõ, reward và duplicate policy chưa chốt. |
| G05 | Data Pad expiry auto-open | E · S14 | Cấp phát một lần và inbox notification. |
| G06 | Leaderboards points/milestones/ranks | U · S17 | Cần tra scoring/tie/reset/pool hiện hành. |
| G07 | Leaderboard account eligibility | E · S17 | Không trộn ban/eligibility với mất dữ liệu UI. |
| G08 | Daily login / event daily gifts | E · S03 | Calendar, missed day và UTC rule theo event. |
| G09 | Limited offers / discounts | E · S16 | Expiry, cohort và purchase history do server quyết định. |
| G10 | Gift codes / web daily rewards | U · S18 | Cần tra redemption/cooldown/platform hiện hành. |
| G11 | Ads và ad skips | E · S16 | Reward callback một lần; không tự thêm ad SDK. |
| G12 | Titles/achievements/profile badges | E · S25 | Unlock condition và equip cosmetic profile. |
| G13 | News, inbox và compensation | E · S14 | Thông báo có trạng thái đọc/claim riêng. |
| G14 | Catalog/balance/event remote config | D · S10 | Versioned config và rollout, không hardcode lịch event. |

## H. Ranked, social và clan — phiên 3 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| H01 | MMR matchmaking / widening | E · S12 | Không giả WR dùng gear score; algorithm không công khai đầy đủ. |
| H02 | Solo/squad queue policies | E · S12 | Ưu tiên đối đầu squad, không hứa luôn squad-vs-squad. |
| H03 | Leagues/rating floor/return adjustment | E · S04 | Xác minh season/reset và reward; không chỉ số local. |
| H04 | Intel collection và item progression | E · S06 | Kiểm duplicate event, variant identity và account scope. |
| H05 | Profile / stats / collection viewer | E · S06 | Không lộ dữ liệu riêng; public/private fields rõ. |
| H06 | Friends/invites/squad lobby | D · S12 | Presence và invitation lifecycle online thật. |
| H07 | Cross-platform clan membership | E · S05 | Identity thống nhất, không trùng account/player ID. |
| H08 | Clan creation/search/join/recruitment | E · S05 | Membership có transition, invite và role checks. |
| H09 | Leader/Senior Officer/Officer roles | E · S05 | Permission server-side, không chỉ ẩn nút. |
| H10 | Treasury/Thorium donation | E · S05 | Donation atomic, log và chống double spend. |
| H11 | Starbase sections và maintenance | E · S05 | Server scheduler, cap/claim/offline states. |
| H12 | Personal clan resource capacity | E · S05 | Không dùng một kho cap chung cho mọi thành viên. |
| H13 | Join delay / inactive leader transfer | E · S05 | Điều kiện theo loại bonus, không một delay dùng chung. |
| H14 | Collective weekly clan tasks | E · S03 | Eligibility khác bonus join delay; không backfill sai. |
| H15 | Clan Shipyard và mothership components | U · S05 | Bài 2024 chỉ nói dự kiến; phải xác minh nguồn mới. |
| H16 | Clan competition/chat/social tools | U · S05 | Cần kiểm client/role/moderation; không bịa rule. |

## I. Trải nghiệm sản phẩm và nội dung — phiên 4 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| I01 | Tutorial/onboarding/unlocks | D · S30 | Luồng mở khóa item/hệ thống có thể test từ save mới. |
| I02 | Hangar preview / equipment cards | E · S03 | Hiện đúng build, không chỉ model trang trí. |
| I03 | Combat HUD / status / damage feedback | E · S25 | Chỉ báo shield/HP/status theo state đã replicate. |
| I04 | Elimination Report | E · S07 | Đọc build đối thủ tại thời điểm chết. |
| I05 | Result scoreboard và inspect loadout | D · S07 | Kết quả server, hiển thị reward/rating đúng nguồn. |
| I06 | Graphics quality / FPS / battery | D · S30 | Đo thiết bị thật, không xác nhận bằng NullRHI. |
| I07 | Music/SFX/UI/master audio | E · S25 | Settings persist, loop cleanup và concurrency. |
| I08 | Language / accessibility / safe area | D · S30 | Không phụ thuộc màu duy nhất cho trạng thái. |
| I09 | Account/settings/help/report navigation | D · S18 | Không dựng nút hỗ trợ không có đường xử lý. |
| I10 | Robot/Titan/item catalog đầy đủ | U · S30 | Cần manifest từng item; đợt này chưa kiểm kê hết. |
| I11 | Map catalog và seasonal variants | U · S30 | Danh sách + version + gameplay layout còn phải thu thập. |
| I12 | VFX/audio/animation per mechanic | D · S30 | Tín hiệu có tác dụng gameplay phải đọc được ở preset thấp. |

## J. Online và vận hành — phiên 4 phụ trách chính

| ID | Mục đối chiếu | Căn cứ | Nghiệm thu đề xuất / câu hỏi còn thiếu |
|---|---|---|---|
| J01 | Account authentication/link/cloud save | E · S18 | Server identity, migration và conflict resolution. |
| J02 | Cross-device/crossplay restrictions | E · S19 | Không mặc định Steam/console có cùng quyền transfer. |
| J03 | Dedicated server / session allocation | D · S12 | Cần kiểm thật >=2 client và server process. |
| J04 | Authoritative damage/loadout/economy | D · S12 | Không nhận stats/ownership/charge do client tự khai. |
| J05 | Reconnect / disconnect / match recovery | D · S12 | Không reset roster/charge/reward khi reconnect. |
| J06 | Transaction ledger / receipt validation | D · S16 | Giải quyết retry/refund/duplicate grant trước thu tiền thật. |
| J07 | Anti-cheat/report/penalty/appeal | E · S17 | Chính sách và review server; không chỉ nút report. |
| J08 | LiveOps scheduler / UTC / cohort | D · S10 | Event và experiment có version, không nhầm account test với live chung. |
| J09 | Telemetry/crash/performance monitoring | D · S30 | Có evidence test và privacy boundaries. |
| J10 | Customer support/account recovery | D · S19 | Có luồng xử lý mất account/item/reward. |
| J11 | Android/iOS/PC distribution/update | D · S19 | Build/signing/store/version compatibility xác minh riêng. |
| J12 | Load testing và economy reconciliation | D · S12 | Kiểm concurrency, claim retry, reset season và clock skew. |
