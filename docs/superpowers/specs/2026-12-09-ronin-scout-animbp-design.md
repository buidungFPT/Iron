# RONIN thay Hawk cho khung Scout, có Animation Blueprint

## Mục đích
RONIN (FORGE mecha, CC0, `/Game/Models/forge_mecha/ronin_04`) xuất hiện thật trong trận với animation chạy theo gameplay, thay Hawk đang đứng im ở khung Scout (frame 1). Người chơi và bot đều dùng.

## Mục tiêu / Không làm
- Có: RONIN là hình ảnh của frame 1 trong trận và trong Hangar; animation đứng/chạy/lướt/trúng đòn/chết; chạy được trên mọi client (chỉ dựa vào dữ liệu đã replicate).
- Không: đổi chỉ số Scout, súng, hardpoint, save, roster; thêm khung mới; súng lắp vẫn là mesh hardpoint hiện tại gắn theo thân.
- Coi là hỏng nếu: robot khác (Scorpion/Fenrir/Kid) đổi hành vi, hoặc test hiện có bị fail.

## Cách tiếp cận (đã chọn: 1)
1. **Thay Hawk ở frame 1.** Hawk đứng im; chỉ đổi hình ảnh. Ít rủi ro. *Được chọn.*
2. Thay Kid (Titan): khó thấy/khó test vì cần charge Titan.
3. Thêm khung thứ 5: đụng stats, mount, Hangar, save, test.

## Thiết kế
- **AnimInstance C++ `UIDRoninAnimInstance`** (lựa chọn của Claude): UE 5.4 không dựng graph AnimBP bằng script, nên logic nằm trong C++ — `NativeUpdateAnimation` đọc owner `AIDRobot`, proxy tự lấy mẫu và blend AnimSequence (crossfade ~0.2 s). Asset **`ABP_Ronin`** (Animation Blueprint, parent = lớp C++ trên, skeleton RONIN) được tạo bằng Python để mở/chỉnh trong Editor; robot dùng `ABP_Ronin`, thiếu asset thì dùng thẳng lớp C++.
- **Trạng thái → clip** (hàm thuần, có automation test):
  - Đứng: `Sentinel` (loop).
  - Di chuyển (tốc độ ngang > ~30 cm/s): `Run` loop, play rate theo tốc độ/MaxWalkSpeed (kẹp 0.5–1.5) — RONIN không có Walk.
  - Kỹ năng Scout (lướt, `AbilityActiveRemaining > 0`): `SwordSlash` một lần.
  - Trúng đòn (Health giảm, không đang phát hit): `HitChest`/`HitHead` xen kẽ, một lần; không ngắt lướt.
  - Chết (`Health <= 0`): `Knockback`, giữ khung cuối. Ưu tiên: Chết > Lướt > Trúng đòn > Chạy > Đứng.
  - Bắn: không có clip riêng (bắn là giữ liên tục; KneelFire dài 8 s không hợp).
- **Gắn vào `AIDRobot`**: `ImportedSkeletalMeshes[1]` = `Robot_ronin_04`; khi frame 1 dùng skeletal thì đặt anim class cho `GetMesh()`. Fit theo capsule như cũ (`FitModel`); nếu hướng mặt của glTF khác Hawk thì thêm yaw riêng cho RONIN.
- **Hangar**: bay Scout hiện RONIN, phát `Sentinel` loop (không cần ABP).
- Hawk không bị xóa, chỉ thôi được tham chiếu.

## Kiểm chứng
- Automation test mới cho hàm chọn trạng thái; `bash Scripts/test.sh` toàn bộ đạt.
- Build `Scripts/build.sh` đạt; commandlet xác nhận `ABP_Ronin` tồn tại, parent đúng, skeleton đúng.
- Chưa xem được hình trong viewport (render Xvfb đang lỗi theo README) → user tự Play kiểm tra hướng mặt, tỉ lệ, animation.

## Để lại cho người làm
Ngưỡng tốc độ, thời gian blend, play rate cụ thể.
