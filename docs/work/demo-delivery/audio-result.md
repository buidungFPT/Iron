# Kết quả lane audio

Đã triển khai audio thủ tục nguyên bản, không dùng file âm thanh ngoài, dependency mới hoặc bản sao âm War Robots. Chỉ thay đổi ba file trong phạm vi được giao:

- `/home/hiepcao/IronDawn/Source/IronDawn/IDCombatAudio.h`
- `/home/hiepcao/IronDawn/Source/IronDawn/IDCombatAudio.cpp`
- `/home/hiepcao/IronDawn/docs/work/demo-delivery/audio-result.md`

## API / tích hợp

```cpp
#include "IDCombatAudio.h"
IDCombatAudio::PlayShot(GetWorld(), WeaponId, MuzzlePoint);
IDCombatAudio::PlayImpact(GetWorld(), WeaponId, ImpactPoint, SplashRadius);
IDCombatAudio::PlayDeath(GetWorld(), DeathPoint);
```

Gọi từ **game thread**, đúng một lần trong cosmetic event đã multicast tới client. Utility không RPC, không damage/collision, không tự phát event. Bắn dùng WeaponId chụp tại thời điểm bắn; projectile impact dùng ID snapshot, không lấy vũ khí đang equip khi impact. Không gọi cả server combat logic và multicast trên listen server vì sẽ phát đôi. Không cần thay Build.cs: các API dùng Engine/Core hiện có.

## Hành vi

- PCM mono signed int16, 22050 Hz, queue vào transient USoundWaveProcedural. Oscillator hạ pitch + noise lọc, attack/tail mượt. Family đổi tần số; beam/chain có tiếng energy, impact có splash và death có tiếng trầm dài hơn. Chưa phải bộ sound design riêng cho cả 300 cấu hình.
- Shot dài .15/.23 s, impact .18/.48 s tùy splash, death .9 s. Timer world dừng/destroy component sau signal +.2 s vì FIFO hết mẫu không đảm bảo procedural source tự finish. Component dùng auto-destroy, timer giữ weak pointer; world teardown quản lý component, không root UObject.
- Spatial attenuation hình cầu, bán kính gần 200 cm, falloff 4500 cm thường / 6500 cm nổ. Đây là lựa chọn demo nội bộ, không phải thông số WR. Radius chỉ phân biệt impact có splash; chưa scale loudness theo bán kính. Không có obstruction/occlusion audio ở lượt này.
- Cap chung toàn process gồm các PIE world: tối đa 16 component đang phát; token bucket 40 admissions/s, burst tối đa 8. Event vượt cap bị bỏ trước khi sinh PCM/UObject. Tối đa khoảng 40 KB PCM cho một death. Không có hàng đợi âm kéo dài hay cache toàn bộ catalog.
- Bỏ qua world null/invalid, dedicated server, non-game world, thread khác game thread, vị trí không hữu hạn, ID vũ khí ngoài catalog. Các sự kiện death cũng chịu cap và có thể bị bỏ khi combat dày.

## Kiểm chứng đã làm / còn lại

- Đọc handoff và catalog API; xác minh chữ ký và field bằng engine **UE5.4.4 đang cài**: SoundWaveProcedural QueueAudio/PCM int16, SoundWave SetSampleRate/NumChannels, SoundAttenuation.Attenuation, GameplayStatics SpawnSoundAtLocation, AudioComponent Stop/auto-destroy, TimerManager cleanup.
- Rà source: đúng ba API, không external asset/path/download, không DrawDebug, không Robot/Projectile/VFX/config edits, cap trước allocation, cleanup giữ weak pointer.
- **Chưa build, chưa chạy automation và chưa nghe** theo phân công coordinator build serial. Không tuyên bố compile/pass hay chất lượng nghe đã đạt. Chưa kiểm chứng GC/world teardown, pause/resume và thiết bị mobile thực tế.
- Coordinator cần build rồi chạy demo với audio device: shot→impact→death, hai loại energy/ballistic, đảo trái/phải và chạy xa nguồn; spam nhiều robot để xác minh cap/không tăng component kéo dài; chuyển map/pause-resume, dedicated server không tạo audio. Xác nhận không phát đôi ở listen server và WeaponId vẫn đúng sau khi đổi súng lúc projectile đang bay. Nghe mix cùng hiệu ứng khác rồi chỉnh mức âm nếu cần.

Không commit/push, không sửa movement bị gián đoạn của phiên khác. Tình trạng Git theo handoff không usable, nên danh sách phạm vi dựa vào các thao tác tạo file trong lane, không phải git diff.
