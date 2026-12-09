# Independent presentation review

Đã đọc lại context trước khi review. Chỉ đọc IDCombatVisual.h/.cpp và IDCombatAudio.h/.cpp. Không chỉnh source, build/test hoặc đọc phần integration của các lane khác.

## Kết luận

Không phát hiện lỗi compile/GC/lifetime **chắc chắn** chặn demo qua đọc source. Điều này chưa thay thế kết quả UBT của coordinator, cook hoặc chạy có hình/âm thanh. Không khẳng định hiệu ứng đã đẹp/nghe được chỉ từ source.

## Điểm cần lưu ý theo mức độ

### P2 — Ngân sách visual còn lớn đối với mục tiêu mobile

Vị trí: `Source/IronDawn/IDCombatVisual.cpp:13`, `:59`, `:70`, `:75`.

Giới hạn hiện tại là 80 actor × tối đa 12 mesh component, mỗi component một material instance; tổng trần 960 component/material đang sống, kèm actor/component tick và register/unregister khi bắn. Đây là bounded allocation đúng yêu cầu demo, **không phải memory leak**. Tuy nhiên nó chưa chứng minh phù hợp mobile; nhiều người cùng bắn nhanh có thể khiến chi phí game/render-thread tăng mạnh, nhất là vì mỗi lần admission còn đếm actor trong world.

Hướng xử lý: giữ nguyên cho demo nếu đo thấy đạt; trước khi gọi mobile-ready, capture frame-time ở burst 12 robot, ghi số actor/component/draw calls, rồi hạ cap hoặc dùng pool/instancing khi số đo yêu cầu. Không nên thêm pool/refactor chỉ vì lo ngại chưa đo.

### P2 — Budget audio không ưu tiên death/impact quan trọng

Vị trí: `Source/IronDawn/IDCombatAudio.cpp:34`–`:38`, `:42`.

Mọi loại event dùng chung admission token và 16 voices. Khi đã đầy, death event cũng bị bỏ hoàn toàn. Đây là chính sách drop hiện hữu, không phải vấn đề GC; nếu tiêu chí boss demo yêu cầu mọi destruction có âm thanh thì cần quyết định rõ.

Hướng xử lý: nếu thấy death bị mất âm trong demo thực tế, dành một phần budget cho death hoặc thay voice shot cũ khi death đến. Hiện không đủ bằng chứng để coi đây là blocker, vì giới hạn concurrency và khả năng drop là tradeoff của bounded cosmetics.

## Kiểm tra source đã đạt

- **Dedicated server:** visual factory từ chối NM_DedicatedServer (`IDCombatVisual.cpp:39`), audio từ chối tại `IDCombatAudio.cpp:26`.
- **GC visual:** mesh/material asset refs và Pieces được UPROPERTY trong `IDCombatVisual.h:37`; material được gắn vào mesh component (`IDCombatVisual.cpp:73`). FPieceMotion chỉ chứa value, không giữ UObject raw pointer.
- **Cleanup visual:** SetLifeSpan 0.06–1.5s (`IDCombatVisual.cpp:49`), cap actor/piece. Không collision, overlap, shadow hoặc navigation của từng piece (`:62`–`:65`). Không replication/gameplay damage.
- **Cook:** ConstructorHelpers hard reference engine primitive và M_Mech trên CDO (`IDCombatVisual.cpp:28`–`:34`), có fallback material. Không runtime file download/load đường dẫn ngoài content. Chưa chạy cook để xác nhận artifact thực tế.
- **Shipping:** không có DrawDebug hay editor-only branch trong các file này. Hiệu ứng dựa trên mesh/material runtime. Chưa chạy Shipping.
- **Audio GC:** Wave/Attenuation transient được chuyển cho AudioComponent bằng SpawnSoundAtLocation; Voices giữ weak refs, tránh giữ component chết qua world. PCM được queue trước khi local array giải phóng (`IDCombatAudio.cpp:67`–`:82`).
- **Audio cleanup:** bAutoDestroy=true và timer fallback Duration+0.2s dùng weak component (`IDCombatAudio.cpp:88`–`:97`), tránh procedural FIFO im lặng sống vô hạn. Callback Stop rồi kiểm tra weak validity trước khi DestroyComponent.
- **Bounded work:** audio có 16 voice cap, token bucket 40/s, wave tối đa 0.9s ở 22050Hz mono; visual cap 80 actor, 12 piece/actor.
- **Snapshot:** các factory nhận WeaponId từ caller; helper không đọc pawn current weapon. Đảm bảo event capture đúng ID vẫn phụ thuộc integration của coordinator, ngoài phạm vi review này.
- **Khác biệt:** có nhánh beam/chain/hitscan/rocket flight, shield impact, explosive lobes/smoke/debris và death. Chưa đủ kết luận 30 family đều có presentation độc nhất; nhiều family chia sẻ cấu trúc cùng màu/thông số khác nhau. Smoke là mesh sphere opaque có tăng kích thước, không phải mô phỏng volumetric/translucent particle.

## Kiểm chứng còn cần coordinator

1. UBT compile current integration; build thành công không đồng nghĩa audio device thực sự phát tiếng.
2. Render beam/chain/muzzle/shield/blast/death trên nền sáng/tối, gần/xa; đo overlap/visibility và thời gian tồn tại.
3. Nghe shot/impact/death bằng audio device thật; kiểm tra pause/resume, travel và GC sau burst. Xác nhận attenuation, âm lượng và số voice quay về 0.
4. Cook/Shipping smoke check cho primitive/material refs và procedural sound; hai client xem local cosmetic nhận đúng WeaponId sau đổi súng.
5. Effect cap stress test: spawn vượt cap vẫn không collision/damage/nav, actor cleanup đúng, frame-time đo được. Đây là acceptance cần chạy, chưa có kết quả từ reviewer.
