# Model 3D đã nhập

Nguồn ZIP được giữ nguyên tại `/home/hiepcao/IronDawn/MODEL 3D`.
Asset Unreal tại `/home/hiepcao/IronDawn/Content/Models` (Content Browser: `Content > Models`).

| Gói nguồn | Mesh Unreal | Kiểu |
| --- | --- | --- |
| cryptic-fenrir-rig | `/Game/Models/cryptic_fenrir_rig/Robot_cryptic_fenrir_rig` | SkeletalMesh |
| eldritch-khepri-scene | `/Game/Models/eldritch_khepri_scene/Robot_eldritch_khepri_scene` | StaticMesh |
| fujin-rig | `/Game/Models/fujin_rig/Robot_fujin_rig` | SkeletalMesh |
| kid-war-robots | `/Game/Models/kid_war_robots/Robot_kid_war_robots` | StaticMesh |
| kitsune-harpy-rig | `/Game/Models/kitsune_harpy_rig/Robot_kitsune_harpy_rig` | SkeletalMesh |
| wr-ao-jun | `/Game/Models/wr_ao_jun/Robot_wr_ao_jun` | StaticMesh |
| wr-boa | `/Game/Models/wr_boa/Robot_wr_boa` | StaticMesh |
| wr-cerberus | `/Game/Models/wr_cerberus/Robot_wr_cerberus` | SkeletalMesh |
| wr-hawk | `/Game/Models/wr_hawk/Robot_wr_hawk` | SkeletalMesh |
| wr-jaeger | `/Game/Models/wr_jaeger/Robot_wr_jaeger` | StaticMesh |
| wr-limited-edition-dread-shell | `/Game/Models/wr_limited_edition_dread_shell/Robot_wr_limited_edition_dread_shell` | SkeletalMesh |
| wr-natasha | `/Game/Models/wr_natasha/Robot_wr_natasha` | SkeletalMesh |
| wr-scavenger-griffin | `/Game/Models/wr_scavenger_griffin/Robot_wr_scavenger_griffin` | StaticMesh |
| wr-scorpion | `/Game/Models/wr_scorpion/Robot_wr_scorpion` | StaticMesh |
| wr-titan-ao-ming | `/Game/Models/wr_titan_ao_ming/Robot_wr_titan_ao_ming` | StaticMesh |
| wr-titans-kid | `/Game/Models/wr_titans_kid/Robot_wr_titans_kid` | StaticMesh |

## Phạm vi

- Đã nhập mesh, texture PNG và gán material vào từng slot. Các mesh có rig được giữ dạng Skeletal Mesh khi nguồn có bộ xương.
- Bản giải nén, FBX chuyển đổi và manifest material ở `MODEL 3D/Extracted`. Blender gốc không bị sửa; Fenrir được thêm root chung chỉ trong FBX xuất ra.
- Khepri là một scene nguồn, nhập thành Static Mesh kết hợp các mesh của scene; chưa tách riêng robot/phụ kiện.
- Đã gắn Scorpion/Hawk/Fenrir/Kid vào ba lớp robot (Hawk sau đó được RONIN thay ở khung Scout, xem mục "RONIN — khung Scout") và Titan trong gameplay; dùng cho cả người chơi và bot. Chưa tạo Animation Blueprint hoặc retarget animation. Scorpion (Assault) và Fenrir (Heavy) được điều khiển xương bằng `UIDWalkingMesh`: chân ba đoạn dùng IK, điểm trụ giữ trong world space, nhấc chân luân phiên, thân trên giữ hướng ngắm; không sửa asset nguồn. Hawk và Kid chưa có bước đi.
- Material được chuyển sang shader Unreal cơ bản (base color, normal riêng và emissive). Các hiệu ứng Blender, transparency, wireframe và packed MNAO chưa được tái tạo đầy đủ; texture nguồn vẫn được giữ. Roughness tạm đặt 0.65; các texture _S chưa được giải mã vì chưa rõ quy ước kênh.
- Kiểm chứng bằng commandlet không dựng hình; chưa xác nhận hình ảnh hiển thị, animation hay hiệu năng mobile.

## Tái nhập

1. `python3 Scripts/Models/prepare_models.py`
2. Chạy Blender với `--background --disable-autoexec --python Scripts/Models/convert_models.py` (thêm `-- --refresh` để xuất lại FBX).
3. Chạy `UnrealEditor-Cmd IronDawn.uproject -run=pythonscript -script=<đường dẫn tuyệt đối>/Scripts/Models/import_models.py -unattended -NullRHI -nosound -nop4 -SCCProvider=None -useeventloop=false -ddc=IronDawnLocalDDC -NoZenAutoLaunch`.
4. Dùng cùng lệnh với `verify_models.py` để nạp lại và kiểm tra asset đã lưu.

Import script giữ mesh hợp lệ đã tồn tại, xây lại material sinh tự động và gán lại slot; không dùng nó để ghi đè chỉnh sửa material thủ công. Muốn thay đổi model đã nhập, dùng Reimport trong Unreal theo đúng source tương ứng.

## Bằng chứng

- `result.json`: nguồn và danh sách asset từng gói.
- `verification.json`: kết quả nạp lại ở một tiến trình Unreal mới.
- Log nhập: `/tmp/irondawn-model-import.log`.
- Log kiểm chứng: `/tmp/irondawn-model-verify.log`.

Kết quả kiểm chứng lần cuối: 16/16 gói, 9 Static Mesh, 7 Skeletal Mesh, 89 texture, 42 material, 29 slot material; không có lỗi. Lệnh commandlet kiểm chứng trả mã 0.

## Scorpion walking skin

Scorpion trong gameplay dùng asset skeletal bổ sung `/Game/Models/wr_scorpion/Walking/Robot_ScorpionWalking`, tạo từ các part và pivot gốc của FBX; bản static và source tải về giữ nguyên. Mỗi part có rigid weight 100%, dùng lại material `M_standard59`. Chạy Blender với `--background --disable-autoexec --python Scripts/Models/rig_scorpion.py`, sau đó chạy commandlet Python như trên với `Scripts/Models/import_scorpion_walking.py`. Script nhập lại **chỉ asset walking sinh tự động**, để cập nhật pivot/weight sau khi sinh lại FBX. Chi tiết kiểm chứng: `docs/work/scorpion-walking/`.

## FORGE mecha (7 robot có animation, CC0)

Nguồn: repo `/home/hiepcao/Documents/atlas-09` (`public/models/*.glb`, commit ghi trong `MODEL 3D/forge-mecha/SOURCE_COMMIT.txt`), chép vào `/home/hiepcao/IronDawn/MODEL 3D/forge-mecha` kèm `LICENSE.txt` (CC0 1.0, dùng thương mại không cần ghi công).

| Robot | Mesh Unreal | Animation |
| --- | --- | --- |
| AETHER / 02 | `/Game/Models/forge_mecha/aether_02/Robot_aether_02` | 11: Sentinel, Walk, Run, PunchCombo, KneelFire, Backflip, DodgeRoll, HitChest, HitHead, Knockback, Collapse |
| ATLAS / 09 | `/Game/Models/forge_mecha/atlas_09/Robot_atlas_09` | 10: Sentinel, Walk, Run, PunchCombo, KneelFire, Backflip, HitChest, HitHead, Knockback, Collapse |
| RONIN / 04 | `/Game/Models/forge_mecha/ronin_04/Robot_ronin_04` | 12: Sentinel, Run, PunchCombo, KneelFire, Backflip, SwordSlash, SwordCombo, SwordBlock, BladeSalute, HitChest, HitHead, Knockback |
| SCORPIO / 05 | `/Game/Models/forge_mecha/scorpio_05/Robot_scorpio_05` | 6: Sentinel, Run, KneelFire, Backflip, ClawSlash, StingerStrike |
| SERAPH / 03 | `/Game/Models/forge_mecha/seraph_03/Robot_seraph_03` | 9: Sentinel, Run, KneelFire, Backflip, Flight, WingDeploy, HitChest, HitHead, Knockback |
| TITAN / 06 | `/Game/Models/forge_mecha/titan_06/Robot_titan_06` | 6: Sentinel, Run, KneelFire, Backflip, RocketPunch, ChestBeam |
| VANGUARD / 07 | `/Game/Models/forge_mecha/vanguard_07/Robot_vanguard_07` | 7: Sentinel, Run, KneelFire, Backflip, RifleBurst, ShieldGuard, BoostJump |

- Nhập qua Interchange glTF: mỗi robot một SkeletalMesh + Skeleton + PhysicsAsset, AnimSequence theo tên clip, MaterialInstance glTF và texture (BaseColor/Normal/ORM/Emission). Tên asset đã đổi sang ASCII; mesh đặt `Robot_<slug>`.
- Kích thước giữ theo thiết kế gốc (cao 14–18 m, SERAPH/SCORPIO tính cả cánh/đuôi); gameplay scale theo capsule bằng `FitModel`.
- Hiệu ứng muzzle flash/đạn/beam trong viewer gốc làm bằng Three.js, không nằm trong GLB.
- Nhập lại: chạy commandlet như trên với `Scripts/Models/import_forge_mecha.py` (bỏ qua thư mục đã có; xóa thư mục robot để nhập lại), kiểm chứng bằng `Scripts/Models/verify_forge_mecha.py`. Kết quả: `docs/work/forge-mecha-import/result.json`, `verification.json`.
- Kiểm chứng lần cuối (commandlet NullRHI, tiến trình mới): 7/7 mesh, 61/61 clip gắn đúng skeleton, độ dài clip khớp GLB nguồn (sai lệch ≤ 0.04 s); chưa xem hình ảnh/animation trong viewport.

## RONIN — khung Scout

RONIN thay Hawk làm hình ảnh khung Scout (frame 1) trong trận và Hangar; chỉ số/súng/save giữ nguyên, asset Hawk vẫn còn.

- `UIDRoninAnimInstance` (`Source/IronDawn/IDRoninAnimInstance.*`): đọc dữ liệu đã replicate của `AIDRobot`, tự lấy mẫu và crossfade 0.2 s. Ưu tiên: chết → `Knockback` giữ khung cuối; kỹ năng lướt → `SwordSlash` (x1.5, phát hết); trúng đòn vào hull → `HitChest`/`HitHead` xen kẽ, không khởi động lại khi đang phát; di chuyển > 30 cm/s → `Run` (tốc độ phát theo vận tốc, 0.5–1.5); đứng → `Sentinel`. Bắn súng không có clip riêng.
- `/Game/Models/forge_mecha/ronin_04/ABP_Ronin`: Animation Blueprint có parent là lớp trên, mở/chỉnh được trong Editor; thiếu asset thì robot dùng thẳng lớp C++. Tạo lại (và gỡ PhysicsAsset tự sinh khỏi `Robot_ronin_04` để bounds khớp capsule) bằng commandlet với `Scripts/Models/create_ronin_abp.py`.
- Hangar: bay Scout phát `Sentinel` lặp (tick cả khi game pause).
- Súng gắn vào xương tay RONIN: súng thứ nhất ở `hand_R` (tay cầm kiếm), các súng còn lại ở `hand_L`. Súng đi theo tay khi lướt chém, còn hướng ngắm vẫn theo tháp pháo. Khi RONIN chết thì ẩn súng. Test: `IronDawn.RoninAnim.GunsInHands`.
- Test: `IronDawn.RoninAnim.*` (ưu tiên trạng thái, clip, gắn vào robot + trúng đòn/chết, ẩn súng khi chết), `IronDawn.Hangar.Display` (RONIN tick khi pause), `IronDawn.Integration.ImportedRobotAppearance` (cao 260 cm, chân chạm sàn capsule).
- Chưa kiểm chứng hình ảnh/animation trong viewport; cần Play để xem.
