# Phiên 4 — kết quả tích hợp

## Đã triển khai
- Hangar Slate giữ style hiện có, thêm cuộn hai panel: inventory theo hardpoint, upgrade robot/súng/support, recruit support, huấn luyện pilot, specialization/cell/module, workshop/components/craft và task local. Có phản hồi lỗi khi thiếu credits/mount/sở hữu. Thông số hull/speed preview lấy build snapshot.
- Bốn mode có luật thật: Timed Hold, Domination, Beacon Rush, TDM. Controller reset preview, đăng ký roster GUID từ 5 build hợp lệ, chọn slot và spawn qua match authority; áp dụng weapons rồi support/stat snapshot trên pawn mới. Build local chỉ dùng standalone. Multiplayer chỉ dùng roster server/base stat, không nhận dữ liệu save/stat tùy ý từ client.
- HUD: per-hardpoint ammo/reload, status buildup/active/immunity, hull/repairable shield, ability/module/orbital cooldown và Titan charge match-owned; mode score phù hợp, TDM ẩn beacon. H mở bảng roster/spawn, chỉ chọn slot chưa dùng khi pawn đã chết, charge đủ cho Titan; server recheck toàn bộ điều kiện. Human không tự respawn; bot giữ auto-deploy. Legacy equip/cycle không đổi súng ngoài build khi controller đã có roster.
- Kết quả thưởng local đi qua Tick → AwardMatchOnce(MatchId), không từ HUD; custom và online không nhận local reward. Save migration/persistence do lane 2, runtime support do lane 1, match validation do lane 3.
- Cài chất lượng, độ nhạy mouse/touch, đảo trục dọc, lưu config. Không thêm nút dịch vụ online giả.
- README cập nhật hành vi và giới hạn, coverage.md liệt kê combat/modes/build/support/progression/online/social/economy/mobile cùng P0/P1/P2 còn thiếu.

## Phạm vi sửa
Source/IronDawn/IDFrontEnd.h/.cpp, IDController.h/.cpp, IDHUD.h/.cpp, IDFrontEndTests.cpp, IDIntegrationTests.cpp; README.md.
Sau khi đọc đủ ba READY/DONE: IDRobot.cpp thêm guard legacy equip khi đã có roster; IDGameMode.cpp chỉ auto-deploy bot trong death timer. Không đổi art/map/engine hoặc source khác của lane 1–3. before/ và before-integration/ lưu bản gốc; review.diff ghi diff đối chiếu vì Git không hoạt động. Có thay đổi TargetTouch từ phiên khác trong HUD được giữ lại; không nhận là công việc phiên 4. Không commit/push, không thêm subagent.

## Kiểm chứng
- Lệnh dùng khóa chung: `flock /tmp/irondawn-wr-four-sessions.lock bash -lc 'cd /home/hiepcao/IronDawn && bash Scripts/build.sh && bash Scripts/test.sh'`.
- ui-check.log: build và test exit 0, 18 Success/0 Fail (interim).
- final-check.log, final-regression.log: sau ba DONE, build/test exit 0. final-regression.log có 19 Success/0 Fail, gồm FrontEnd.Deployment kiểm tra upgraded snapshot, mode, request giả/live, chặn equip ngoài build, không auto-deploy human, cấm slot chết và deploy build kế tiếp. match_rules.cpp cũng chạy qua Scripts/test.sh.
- Lượt xác nhận source cuối sau dọn biến dư/scroll panel ghi final-verification.log; cập nhật trạng thái chốt bên dưới. Report chung Saved/TestReports có thể bị phiên ngoài khóa ghi lại; final-report.json được trích từ log riêng, không lấy số test từ report chung.
- Network smoke: chạy dedicated server port 17877 và hai Unreal game client riêng (NullRHI) bằng network-check.py dưới khóa. network-server.log có hai `Join succeeded`; cả hai client có `Welcomed by server`; network-result.log ghi cả 3 process sống trước khi dừng các process do script tạo. Không đóng editor/process của người khác. Chỉ xác nhận kết nối/khởi tạo trận trong bài smoke ngắn; chưa xác nhận toàn bộ combat/roster bằng tương tác hai client, listen-server, reconnect hay latency/loss.
- Có cảnh báo lặp `FNetGUIDCache::SupportsObject: InstancedStaticMeshComponent ... NOT Supported` trong network-client logs. Đây là giới hạn replication tham chiếu component cảnh quan cần chẩn đoán riêng; không sửa arena ngoài phạm vi. Không gọi mạng hoàn chỉnh/không cảnh báo.
- Render attempt: render-check.py tạo Xvfb riêng và mở game với Vulkan trên GTX 1650. Game crash trước capture: `Assertion failed: Value < TNumericLimits<T>::Max()` trong VulkanRHI.cpp:1659, stack descriptor layout/pipeline. render.log và render-result.log (`game alive before capture: False`) là evidence. startup-render.png chỉ là màn hình đen, KHÔNG là screenshot UI đạt. Không sửa engine/renderer ngoài phạm vi. Slate đã dựng/điều hướng bằng automation nhưng hình ảnh và thao tác thực còn chưa xác nhận.
- Chưa chạy Android/iOS/cook/device/FPS/audio capture. NullRHI không chứng minh các mục này.

## Backlog và giới hạn
P0: khắc phục/chẩn đoán Vulkan render, playtest đầy đủ các màn UI/touch; xác nhận hai client tương tác combat/deploy/result, listen server, network component warnings; server build inventory đáng tin nếu cần progression online; thiết bị mobile/hiệu năng.
P1: continuous reload/heat/charge-release, stealth/blast/full Titan ability, fire groups, thêm chassis/map, FFA/Push/Extermination/custom lobby. Support entries đại diện chia sẻ hành vi, workshop tức thời, task local đơn giản; không phải full catalog WR. Local save không transactional, failed disk save chỉ cảnh báo.
P2: account/auth provider, matchmaking/squad/clan/friends/leagues/ranked/intel online, shop/payment/black market/data pads, live event/operations/pass, telemetry/anti-cheat/reconnect hosting chưa triển khai. Không dịch vụ bên ngoài, không deploy production, không tuyên bố WR hoàn chỉnh.

## Chốt kiểm chứng source cuối
`final-verification.log`: bash Scripts/build.sh && bash Scripts/test.sh **exit 0**, **19 Success / 0 Fail**, sau sửa source cuối. final-report.json trích 19 kết quả từ log riêng; source.sha256 ghi hash file bàn giao. Rà diff chỉ có UI/controller, regression tests, README và hai điểm nối tối thiểu đã nêu. Logic tích hợp đã kiểm chứng; nghiệm thu render/mobile/gameplay nhiều client đầy đủ còn các giới hạn/blocker ghi trên.
