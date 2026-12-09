# Phát hiện cần bổ sung vào đặc tả

Ngày 07-12-2026. Đây là nghiên cứu, chưa thay đổi code. Chi tiết nguồn Sxx trong sources.md; phạm vi coverage trong mechanics.md.

## Các cơ chế không được gộp sai

1. **Deploy theo mode.** All-hangar access mở rộng nguồn chọn robot; không tự tăng giới hạn deploy trận chuẩn. FFA có recovery token theo tài liệu lịch sử S21; do đó roster rule phải là policy theo mode. Không áp “chết là cấm dùng lại” cho tất cả mode. Chưa xác minh token price/scoring hiện tại.
2. **Drone mới khác drone cũ.** Overhaul S20 gắn drone vào robot với bộ kỹ năng định sẵn; Microchips trở thành tài nguyên upgrade. Không xây lại chip sockets/merge theo guide cũ rồi gọi là hiện hành.
3. **Specialization có hai lớp.** Permanent Effects và module ở specialization đang chọn không cùng điều kiện kích hoạt. Base luôn hoạt động; Titan Base không được suy là có active-module slot giống robot. Căn cứ S02; stat/cost tùy version.
4. **Ship và turret khác cấp tiến trình.** Support S15 nói turret có loại slot nhưng không upgrade; tháo turret bị hủy. “Mothership + turret upgrade” trong brief trước phải hiểu tách hệ, không tự thêm level turret. Nếu chọn giữ destructive unequip cho IronDawn phải có preview/confirm như một quyết định gameplay cụ thể.
5. **Stealth/Invisibility/Phase Shift/PhaseThrough không một flag.** Cần bảng targetability, collision, damage, fire, capture cho từng trạng thái; S08/S09/S23 là điểm tra. PhaseThrough hiện chỉ có nội dung search xác nhận ở đợt này, chưa chốt toàn bộ ngoại lệ.
6. **HP không chỉ một thanh.** Repairable HP, grey damage, extra HP, maximum-durability damage cần phân biệt. Tách physical shields, Aegis capacity, Absorber timed, Forcefield, Defense Points và Reflector. Căn cứ S07/S08/S23/S25; công thức chung chưa được xác minh.
7. **Ability là state machine.** Activation, active phase, chuyển stance, reactivation/cancel, end, cooldown, charges và quyền fire/capture khác nhau theo chassis. Có skill teleport đi/về, melee, ally link, built-in weapon và deployable; không thay bằng 3 nút generic.
8. **Tactical Shift là luật môi trường.** Factory hazard và Ground Zero buff zone là hai kiểu có điều kiện map/mode và giai đoạn cảnh báo. Đừng coi hiệu ứng trang trí là gameplay hoặc bật cho mọi mode theo suy đoán. S07/S08.
9. **Intel là progression ảnh hưởng combat.** Cần account scope, item identity và Collection; không chỉ danh sách sưu tập. Special Editions và Ultimate không đồng nhất cách gom ID. S06.
10. **Matchmaking không được mô tả như gear-score matching.** Support S12 xác nhận MMR là yếu tố chính, có widening và ưu tiên squad. Backend nội bộ không công bố đầy đủ; một thuật toán IronDawn phải được ghi là thiết kế riêng.

## Hai hệ nâng cấp và các biến thể đang thử nghiệm

S10 (23-11-2026) xác nhận Spare Parts còn ở thử nghiệm theo account. Tách upgrade profile timer và profile Spare Parts; không cộng cả timer lẫn Spare Parts thành chi phí kép mặc định. Nguồn S11 mở lỗi, nên chưa chốt bảng cost/cap đầy đủ. Premium support S16 còn mô tả lợi ích timer, S10 nói cần điều chỉnh Premium cho hệ mới: đây là khác biệt theo rollout, chưa đủ kết luận nguồn nào sai.

Black Market có báo cáo cộng đồng về UI/cohort mới, nhưng nguồn chính thức đọc được S13 mô tả monthly reset/Superchest. Không gọi cơ chế chest mới là đã rollout toàn bộ; cần capture account/platform/version. Không dùng xác suất/pity tự nghĩ làm tỷ lệ chuẩn WR.

12.6 có trang được search trả nội dung ngày 02-12; event ghi 08-12. Ngày nghiên cứu là 07-12 nên phần event đó chưa được coi đã diễn ra. Open trang vẫn lỗi trong đợt này. Không suy published = mọi platform/account đã bật.

## Economy/liveops phải có lifecycle, không chỉ màn hình

Đề xuất cho IronDawn: mọi thưởng/tiêu gắn account, transaction ID và version rule; tách match result, reward calculation, grant và claim UI. Event, Operation, chest, task và clan upkeep dùng clock server, không clock client. Các yêu cầu này là thiết kế kỹ thuật đề xuất, không mô tả implementation của WR.

S13 có auto-open key dư theo tháng và exception progress; S14 có auto-open Data Pad khi event hết và notification. Cần test reset/claim/retry/concurrent login. Rollover không được làm mất reward hoặc cấp hai lần. Pool, price, odds và thời hạn là dữ liệu versioned; chưa có bảng đầy đủ hiện hành.

Starbase cần permission, treasury, section active, upkeep và personal capacity (S05). Delay nhận clan bonus khác eligibility weekly collective task (S03); không một biến JoinedDays quyết định tất cả. Shipyard được nói là kế hoạch trong bài clan 2024 không đủ chứng minh đã live; Hank's Drifting Shipyard trong support S15 là tên khác, không tự đồng nhất.

Crossplay, cross-progression, cross-platform clan và chuyển account là bốn khả năng khác nhau. Support S18/S19 có ngoại lệ Steam/console; không áp câu “mọi nền tảng đồng bộ được” cho sản phẩm.

## Đối chiếu với tiến độ 4 phiên — snapshot đọc lúc nghiên cứu

Chỉ đọc lane-2/result.md, lane-2/api.md, lane-3/api.md và tìm các declaration header liên quan. Không chạy build/test khi các phiên khác đang sửa; không sửa source và không kiểm chứng lại các claim của lane. Tài liệu có thể đổi sau snapshot này.

- Lane 2 ghi đã có inventory/progression prototype, nhưng mỗi build 2 hardpoint, không profile đúng từng chassis. Coverage B01/D01 phải kiểm số slot của chassis thật, không dùng một sơ đồ hai nòng cho tất cả.
- Lane 2 ghi workshop local tức thời, pilot một skill, support catalog đại diện, specialization chưa đủ class tree; đây là bản lát cắt, không parity Workshop/pilot/drone/module.
- Lane 2 ghi ship/turret mỗi build và chưa có Titan inventory/progression riêng. Cần xác minh scope ship theo account/loadout của bản mục tiêu trước khi mở rộng schema, tránh migration sai.
- Lane 2 ghi nguồn stat/cost đang là thiết kế IronDawn và test bị chặn lúc bàn giao; không đánh dấu đạt theo “compile một phần”. Phiên 4 phải chạy kiểm chứng sau tích hợp. Không coi lỗi trong log cũ còn tồn tại khi chưa kiểm tra lại.
- Lane 3 contract mới có TimedHold/Domination/BeaconRush/TDM, chưa FFA/Push/PvE hoàn chỉnh. Sự tồn tại của enum hay menu không chứng minh rule set đúng.
- Cả roster, snapshot combat và save local cần được đánh giá lại khi có account backend; không mở quyền tin dữ liệu client vì standalone chạy được.

## Phần chưa thể khẳng định đã nghiên cứu đầy đủ

Chưa kiểm kê từng robot/Titan/weapon/pilot/drone/module/mothership/turret/map/skin; chưa có mọi phiên bản level/stat/cost. Chưa đo live all shield/status exceptions, targeting weights, capture radii, reset windows, charge coefficients, drop odds, pity hay pricing cohort. Chưa xem video frame-by-frame/chơi live hoặc dùng account game để audit UI. Danh sách 171 mục là nền đối chiếu để không bỏ nhóm hệ thống, không là tuyên bố đã tìm hết mọi thứ trong WR.
