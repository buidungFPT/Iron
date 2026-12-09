# Coverage — phiên 4 (đã chạy kiểm tra cuối; còn giới hạn thực nghiệm)

Phân biệt source, automation, mạng thực và render. Không gọi đầy đủ War Robots. Các giá trị balance là tuning IronDawn; nguồn tham chiếu: ../sources.md và các API/result của lane 1–3.

| Nhóm | Thực hiện trong source | Bằng chứng / khoảng thiếu |
|---|---|---|
| Movement / aim / cover | Character movement, mouse/touch, LOS/range targeting và projectile collision; độ nhạy/đảo trục lưu config | Targeting/Arsenal tests; chưa đo cảm giác/latency/mobile |
| Combat / hardpoint | 2 súng normal, 3 Titan; mount validation, ammo/reload/cadence từng khẩu, mesh/muzzle | Combat.HardpointValidation và Arsenal; thiếu continuous reload/heat/charge-release/fire groups |
| Shield / damage / status | damage kind, shield policy, absorber/defense, repairable hull; buildup/active/immunity CC, DOT cleanup | Combat tests; thiếu mọi ngoại lệ shield/status WR, physical shield vẫn policy hướng |
| Ability / Titan | Ba ability đại diện, Titan pawn riêng với match charge/once, roster 5+1 | Match.DeploymentLedger; thiếu nhiều ability Titan và parity mọi robot |
| Modes / map | Timed Hold giữ riêng; Domination/Beacon Rush/TDM; một map Desert Relay, bot objective | match_rules.cpp, Match/Integration; thiếu FFA/Push/Extermination, thêm map, custom room UI |
| Build / inventory | GUID robot/item, từng hardpoint sở hữu, upgrade health/damage, migration save v1→v2, restart persistence | Progression.Inventory/Persistence; online build backend chưa có |
| Support | pilot skill, drone repair/damage, specialization basic/branch/cells, active repair/boost, mothership/turret repair/cleanse | snapshot→ApplySupportBuild trong deploy standalone; thiếu full catalog/behavior; support online chưa có trusted inventory service |
| UI / input | Hangar chọn bay/chassis/mode, inventory/equip/upgrade/recruit/train/spec, workshop/task; HUD slot/spawn/ammo/reload/status/charge/result | FrontEnd.Deployment dựng Slate + chạy deploy; chưa chứng minh mọi layout bằng screenshot/mobile |
| Progression / economy | credits/XP, local component production/craft, 3-match task, reward ledger MatchId | Progression tests; local save không phải transactional backend, save failure chỉ cảnh báo; không payment/shop/black market/data pads |
| Online / server | RPC chỉ slot/spawn, match revalidate roster/charge/spawn; client không gửi stat/build; starter server roster | transient match tests chưa đủ chứng minh network; tài khoản/matchmaking/hosting/anti-cheat/telemetry chưa có |
| Reconnect | ledger theo UniqueNetId có xác thực từ provider nếu có | Không có provider tích hợp, chưa kiểm chứng reconnect thật; anonymous identity không đáng tin |
| Social / ranked | Chưa triển khai | Squad/clan/chat/friends/leagues/rating online/intel có nguồn còn thiếu; không nút giả |
| Live operations | Chưa triển khai | Event/operations/battle pass/live config/backend chưa có |
| Mobile / presentation | Touch move/look/hold-fire/ability; input settings, VFX/audio hiện có | NullRHI không chứng minh ảnh/âm thanh; APK/IPA/device perf/cook/sign chưa chạy |

Kết quả lệnh và thực nghiệm cuối được cập nhật trong result.md. Mọi coverage chưa có bằng chứng thực nghiệm giữ trạng thái chưa xác nhận.

## Bằng chứng thực nghiệm cuối
- final-regression.log: build/test exit 0, 19 automation success, không fail; final-report.json trích log riêng.
- network-server.log: hai Join succeeded; network-client-0/1.log: Welcomed; network-result.log: 3 process alive. Dedicated + 2 clients smoke thật với NullRHI, chưa đủ gameplay/latency/reconnect. Có network warning tham chiếu InstancedStaticMeshComponent.
- render.log: Vulkan descriptor/pipeline assertion, startup-render.png màn đen. Render UI chưa đạt xác nhận; không dùng screenshot này làm chứng cứ UI.
