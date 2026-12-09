# Rig / chân audit 4 chassis

Ngày 2026-12-09. Phạm vi chỉ đọc; không sửa C++/Content và không chạy Unreal.

## Hợp đồng solver hiện tại
`UIDWalkingMesh::Configure` tìm đúng 10 xương: `B`, `Head`, và hai chân, mỗi chân bốn xương `L1-L`, `L2-L`, `L3-L`, `L4-L` và `L1-R`…`L4-R`. `L1` là gốc gần hông, `L4` là bàn chân; hierarchy phải nối theo chuỗi để `SetPoseBone` cập nhật subtree. `SolveLeg` dùng ba đoạn cứng (4 joint), `UpdateWalking` chỉ có `Feet[2]`: đúng 2 chân, không hỗ trợ thêm chân. Mesh phải là skeletal; animation clip không bắt buộc vì solver tạo pose procedural.

## Bảng kết luận

| Khung | Nguồn dùng bởi pipeline | Asset hiện tại | Xương / part đọc được | Mesh/tri | Clip | Kết luận | Ước lượng/rủi ro |
|---|---|---|---|---|---|---|---|
| 0 Scorpion | `MODEL 3D/Extracted/wr-scorpion/source/[WR] Scorpion.fbx`; sinh `converted/scorpion_walking.fbx` bằng `Scripts/Models/rig_scorpion.py` | Skeletal walking asset riêng; import report có 20 bones, 1 material | Đã chuẩn hóa `B`, `Head`, `L1-L..L4-L`, `L1-R..L4-R`; part hierarchy trái/phải thigh→upper leg→lower leg→foot; tail/door giữ parent | 20 part records, vertices từng part trong `docs/work/scorpion-walking/rig.json`; tổng tri chưa được đo trong lượt này | Không có clip; bake_anim=False | **Dùng solver ngay** (đã đúng contract) | S; rủi ro thấp, chủ yếu pivot/weight và stale reimport |
| 1 Hawk | `MODEL 3D/Extracted/wr-hawk/source/[WR] Hawk.fbx` | SkeletalMesh (`result.json`) | FBX string table cho thấy `hawk.left thigh`, `hawk.left leg stretch part`, `hawk.right leg stretch part` và nhiều part `hawk.*`; chưa có bằng chứng đủ 8 tên L1–L4 hoặc `B/Head` | Chưa đo được do Blender headless không khởi chạy (DBus transient-scope lỗi) | Chưa xác minh; pipeline import không có animation import | **Chưa dùng được**; cần inspect rig, nhiều khả năng đổi tên/chuẩn hóa như Scorpion | M nếu đã đủ 2×4 joints; L nếu nguồn không có 4 khớp/chỉ 2 đoạn. Rủi ro thiếu joint/pivot |
| 2 Fenrir | `MODEL 3D/Extracted/cryptic-fenrir-rig/source/CrypticFenrirRig/CrypticFenrirRigged.blend`, xuất `converted/cryptic_fenrir_rig.fbx` | SkeletalMesh (`result.json`); converter thêm `IronDawn_Root` khi nhiều root | Có Armature trong nguồn/FBX; tên xương chi tiết không đọc được vì Blender không chạy; README `Hello there.txt` nói nguồn chưa sẵn sàng dùng; runtime docs xác nhận Fenrir đang dùng procedural solver | Chưa đo được | Chưa có clip xác nhận; converter `bake_anim=False` | **Đang dùng solver**, nhưng audit xương độc lập chưa xác nhận names; cần đối chiếu skeleton UE/import report trước khi rig tiếp | M; rủi ro root/hierarchy và tên xương không đúng contract |
| 3 Kid | `MODEL 3D/Extracted/wr-titans-kid/source/[WR TITANS] Kid.fbx` | StaticMesh (`result.json`) | FBX string table cho thấy part `kid.left upper leg`, `kid.left lower leg`, `kid.left foot`, tương ứng bên phải và `kid.tower`; không có armature evidence | Chưa đo được | Không có clip; static mesh | **Không dùng solver**; cần rig mới kiểu Scorpion (tạo armature + 4 joints mỗi chân) hoặc đổi solver nếu muốn giữ cấu trúc khác | L; rủi ro static source không có joint pivots/skin và Titan có thể khác 3 đoạn |

## Chi tiết và thứ tự đề xuất

1. **Fenrir (P0)**: lấy skeleton/reference bone list từ asset đã import để xác nhận contract; nếu thiếu tên thì map/đổi tên trong nguồn converter. Đây là chassis đã bật walking nhưng còn thiếu bằng chứng audit độc lập.
2. **Hawk (P1)**: chạy Blender trên máy có Blender runtime hoạt động, đếm bones/mesh/tri và kiểm tra đủ 4 joint mỗi bên; nếu đủ thì viết converter rename/pivot tương tự Scorpion.
3. **Kid (P2)**: rig mới từ part pivots, tạo rigid weights và bốn joint mỗi bên; không mở rộng solver cho một chassis 2 chân nếu không có bằng chứng cần đa chân.
4. **Scorpion** đã là mẫu chuẩn và có thể dùng làm template.

## Giấy phép / nguồn gốc

Trong các thư mục nguồn của bốn chassis không tìm thấy `license.txt`, README cấp phép, URL Sketchfab hay thông tin tác giả (chỉ có `Hello there.txt` của Fenrir, không phải license). Vì vậy báo cáo không gán giấy phép và không suy đoán quyền sử dụng. Nguồn nội bộ được giữ nguyên dưới `MODEL 3D/Extracted`; xem `docs/work/model-import/README.md` và `result.json` cho mapping import.
