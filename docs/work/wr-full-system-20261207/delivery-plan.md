# Đưa toàn bộ mục tiêu vào kế hoạch sản phẩm

User đã mở rộng mục tiêu nghiên cứu: trong War Robots có hệ thống nào thì IronDawn cũng cần có hệ thống tương ứng. Đây là mục tiêu coverage toàn sản phẩm; ưu tiên chỉ quyết định thứ tự, không loại bỏ online/economy/social khỏi mục tiêu cuối. Không có ước lượng ngày/chi phí khi chưa audit độ lớn và đội ngũ.

## Các mốc kiểm chứng đề xuất

| Mốc | Kết quả chơi được | Điều kiện hoàn thành |
|---|---|---|
| M1: lõi chiến đấu | Build robot đúng hardpoint, weapon/shield/status/ability, Titan và support | Logic test + gameplay capture; ít nhất một build đại diện mỗi kiểu hành vi; không đồng nghĩa đủ mọi item |
| M2: vòng trận | Domination/Beacon Rush/TDM/FFA/Push/PvE/custom và roster theo mode | Test rule độc lập; death/deploy/end/reward; giữ Timed Hold cũ |
| M3: progression | Inventory, upgrade profiles, pilot/drone/specialization, ship/turret, Intel, Workshop | Save migration + stat runtime + economy consistency; không chỉ UI |
| M4: online/social | Account, authoritative inventory, matchmaking, parties, clan/Starbase, ranked | Nhiều client thật, reconnect/permissions, ledger server và dịch vụ chạy được |
| M5: live economy | Tasks, Operations/events, leaderboard/chest/pads, Premium/ads/store | Server clock, cohort, pool/odds hiển thị, retry/expiry; payment sandbox trước payment thật |
| M6: nội dung và phát hành | Catalog item/map đầy đủ theo version đã chốt, animation/VFX/audio, mobile/PC | Manifest không thiếu, capture, profile thiết bị thật, build/cook/package và kiểm thử chất lượng |

Các mốc có phần song song nhưng quan hệ dữ liệu phải thống nhất. Không đánh dấu hoàn thành M4/M5 bằng mô phỏng local. Việc deploy, gửi store, thanh toán thật vẫn cần quyền cụ thể theo quy tắc user.

## Trách nhiệm 4 phiên hiện có

- Phiên 1: nhóm A/B/C và runtime D; giữ quyền file đợt trước. Nhận definition từ phiên 2, không tự tạo catalog cùng tên.
- Phiên 2: nhóm D/F/G và Intel progression H04; social economy chỉ thiết kế hợp đồng khi chưa có backend. Catalog/scope ship/upgrade cohort phải audit trước đổi schema.
- Phiên 3: nhóm E/H (ngoại trừ Intel data) và match result events. Online/social được đưa vào backlog có dependency, không sửa mọi file ngoài quyền được giao.
- Phiên 4: nhóm I/J, kết nối 1–3, coverage toàn 171 mục và content manifest. Backend/social cần file mới/phân công tiếp rõ ràng; không phá quy tắc độc quyền file lúc các phiên còn đang sửa.

Đây là phân công chủ sở hữu thiết kế, không tự mở quyền sửa file ngoài hợp đồng cũ hoặc ép cả 171 mục vào một lần build. Mỗi phiên chọn lát có dependency đã sẵn sàng, nghiệm thu rồi mở rộng.

## Hợp đồng dữ liệu cần chốt trước khi mở rộng

Đề xuất: AccountId/PlayerId; DefinitionId + Revision; ItemInstanceId; RobotBuildId; HangarDeckId; MatchId + RuleSetVersion; EventId/SeasonId; TransactionId; ClanId; ExperimentCohort; server timestamps. Đây là thiết kế IronDawn, không tên API nội bộ WR.

Definition cần phân biệt damage channel, weapon delivery, effect accumulation và shield interaction. Build snapshot là immutable khi server chấp nhận deploy. Catalog source và runtime snapshot phải dùng cùng revision, không áp balance mới giữa một trận mà không có rule rõ.

## Không đánh dấu “có” bằng số lượng giả

Một family có nhiều mount/variant không thay thế nhiều cơ chế. Một menu/tab không thay thế dịch vụ. Một automation test không thay thế chơi UI hoặc multiplayer. “100% coverage” chỉ có ý nghĩa với tập item/version được freeze và manifest đã audit; hiện chưa có tập đó đầy đủ.

Mỗi requirement cần các field: implementation_status (chưa làm/đang làm/đã implement/chưa verify/verified), code evidence, tests, runtime evidence, blockers, source version, cohort. Không đổi evidence của WR thành implementation_status của IronDawn.

## Thu thập nội dung còn thiếu

Dùng content-manifest-template.json để thêm từng item/map thực tế sau khi tra nguồn. Không có entry giả để làm đầy catalog. Mỗi item cần ít nhất tên nguồn, ID nội bộ riêng, type/tier/variant, compatible slots, abilities/effects, level profile, cost profile, platform/version/cohort và mức xác minh. Dùng tên/model/icon/audio gốc của IronDawn; tham chiếu WR dùng để đối chiếu hành vi.

Capture cần: version/platform/account cohort, map/mode/build/level, góc camera, khoảng cách, input, observed outcome và timestamp thật. Đo từng biến: target retention, shield bypass, status threshold/immunity, cooldown, charge, reload, upgrade cost, reset. Không bịa video timestamps hoặc thông số khi chưa có capture.
