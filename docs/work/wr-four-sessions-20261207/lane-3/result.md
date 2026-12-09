# Phiên 3 — bàn giao match

## Đã triển khai
- Giữ Timed Hold làm mặc định: capture/contest/điểm-giây cũ, không dùng điểm này giả ticket WR.
- Domination/Beacon Rush: thanh ticket riêng, hết ticket/loại hết robot có thể dùng/timeout, hòa khi bằng nhau. TDM: điểm chết cho đội đối phương (kể cả tự hủy), callback chết không cộng lặp; timeout theo kill. Scoreboard replicated Mode/tickets/kills/hold tách riêng.
- Roster authority: tối đa 5 robot và 1 Titan, slot ổn định + GUID instance; chống trùng slot/instance, spent ngay khi deploy thành công, không dùng lại. Reject live deploy, slot giả, cooldown, charge thiếu, Titan lần hai và trận đã kết thúc. Spawn collision không tiêu slot nếu thất bại; base có retry.
- Beacon Rush revalidate ownership tại request, không từ chối chỉ vì contested. Các mode khác chỉ base.
- Titan là pawn mới qua InitializeTitan lane 1; charge match-owned: +1/s khi đang triển khai, +15 kill đối phương, threshold 100. Đây là tuning prototype IronDawn. Beacon drain 2 ticket/giây/beacon đối phương cũng là tuning IronDawn, không được xác nhận là hằng số live WR.
- Reconnect: lưu ledger/charge/Titan/stats/team/cooldown theo UniqueNetId hợp lệ phía server; disconnect hủy pawn cũ. Không dùng tên/IP để nhận diện. Chưa có provider xác thực và test hai client, vì vậy không khẳng định reconnect online an toàn.
- ResetRound đổi MatchId, reset roster/điểm/Titan/cứ điểm, respawn bot; timer chết cũ kiểm MatchId nên không deploy lạc sang round mới. ResultSerial chỉ phát một lần mỗi kết quả, MatchId để khóa reward; không tự phát currency.
- Bot controller chọn beacon chưa sở hữu/đang contested, TDM đuổi địch; trace tránh vật cản, thoát kẹt, movement mỗi tick, fire chỉ khi trong range/LOS, dùng public fire/ability/module/orbital APIs. Chung roster với human, không bật legacy AI của robot để tránh chạy hai AI.
- Lát custom chạy thực: ConfigureMatch(mode,true,duration), luật các mode đã có, không phát reward event. Chưa có room/map/team/invite UI.

## File trong phạm vi
Source/IronDawn/IDGameMode.h/.cpp, IDGameState.h/.cpp, IDMatchRules.h, IDBotController.h và file mới IDBotController.cpp, IDMatchTests.cpp; Tests/match_rules.cpp. Snapshot trước sửa tại lane-3/before. Không sửa controller/robot/progression/arena/art/build config; không commit/push.

## Nguồn
Đọc context.md, sources.md, modes-maps.md; mở lại https://warrobots.com/news/154 và https://warrobots.com/news/403-recap-recent-changes ngày 07-12-2026. Nguồn Game Modes xác nhận spawn beacon còn sở hữu kể cả đang bị địch giải phóng; TDM kill/change robot, timeout; Recap xác nhận 5 robot + 1 Titan. Công thức capture/ticket/charge/timeout tie là quy tắc prototype được công bố của IronDawn, không tuyên bố parity live.

## Kiểm chứng
- RED: Tests/match_rules.cpp thêm API luật chưa có, compile exit 1; lane-3/red.log.
- GREEN: c++ -std=c++17 Tests/match_rules.cpp -o /tmp/irondawn-lane3-tests && /tmp/irondawn-lane3-tests: exit 0.
- Build đầu lỗi link UniqueNetId wrapper, đã đổi sang virtual ToString trên underlying ID. Hai lượt bị UBT khác đang chạy (exit 6), không can thiệp process. Lượt tiếp gặp FDamageEvent incomplete ở IDArsenalTests.cpp ngoài scope; phiên combat đã bổ sung include.
- lane-3/verification.log: Unreal build exit 0; Scripts/test.sh exit 255; 19 test, 16 success, 3 fail: IronDawn.Arsenal.Combat, IronDawn.Demo.CombatPresentation, IronDawn.Integration.ImportedRobotAppearance. Match.DeploymentLedger, Integration.ServerMatch, Integration.TimedDesert success. Đây là workspace đang sửa song song, không suy kết quả ổn định toàn sản phẩm.
- verification-2.log: build exit 0, Scripts/test.sh exit 255; 18/19 success, chỉ IronDawn.Integration.ImportedRobotAppearance fail. Runtime Domination timeout/ticket, Beacon Rush depletion, TDM death/duplicate/timeout đều nằm trong DeploymentLedger và success.
- Cuối cùng verification-3.log: lệnh khóa chung chạy build.sh && test.sh exit 0. Build target up to date/success; test luật C++ success; 19/19 Unreal automation success, 0 fail. Bao gồm bot gọi ability thật, roster exhausted, Titan riêng một lượt, spawn contested/ownership đổi, duplicate death, custom không reward, reset, Domination timeout/ticket, Beacon Rush depletion, TDM death/timeout. Lỗi các lượt trước đã được các lane phụ trách xử lý trong workspace chung.
- Đã thêm chọn cover khi bot yếu máu (giữ cover có sẵn hoặc tìm điểm ngang bị vật cản che); lựa chọn/di chuyển cover chưa playtest render.
- Rà diff phạm vi tại review.diff; 7 file gốc thay đổi và 2 source mới. source.sha256 kiểm tra 9/9 file OK sau lượt cuối. Không sửa source sau khi chốt kết quả này.

## Phần cần phiên 4 nối / giới hạn
API đầy đủ tại lane-3/api.md. Controller phải gọi RequestDeployment với chính controller sở hữu RPC, resolve inventory trên authority; không nhận chassis/stats/charge tùy ý client. Reward consumer dùng MatchId + ResultSerial, bỏ custom; backend không có. Front-end standalone có thể ResetRound rồi ConfigureMatch và RegisterRoster trước tick kế tiếp; không dùng thao tác reset toàn trận đó cho client multiplayer.
P0 chưa kiểm chứng: listen/dedicated hai client, authenticated reconnect thật, quan sát bot tránh kẹt/cover trên game render và mobile. Test server transient không chứng minh mạng/UX. Human RestartPlayer tương thích tự chọn robot tiếp theo; lane 4 có thể giữ menu chọn explicit thay vì gọi tự động.
P1: chỉ custom rules slice trên; FFA/token, Push/payload/checkpoint, Extermination/swarm/modifier chưa triển khai, không tạo enum/nút giả. Chưa có thay robot khi còn sống trong TDM/UI; chỉ score khi callback death. Không tự thay arena/art.
P2: account/matchmaking/squad/clan/ranked/events/hosting/anti-cheat/telemetry và economy backend chưa có; không gọi local persistence/reward là backend bảo mật.

## Trạng thái bàn giao
READY/DONE nghĩa đã ngừng sửa source phiên 3 và bàn giao với các giới hạn nêu trên; không phải tuyên bố parity toàn bộ WR hoặc hoàn thành P1/P2. Phiên 4 cần chạy lại kiểm chứng cuối sau tích hợp các lane.
