# redo-stillwatch — thiet-ke-1

Đã dựng lại và kiểm tra bằng Blender 4.5.15 LTS. Chỉ thay đổi trong `/home/hiepcao/IronDawn/Assets/Models/W_Stillwatch`.

## Cải thiện so với bản cũ
- Import OBJ thật, cắt bỏ báng/tay cầm/cò/băng đạn; giữ phần receiver và sight làm lõi dưới giáp thay vì chỉ ghép hộp. Thêm giáp má thuôn, khe khoét, vít, cáp bất đối xứng, bipod gập và ngàm sau.
- Nòng bát giác dài với vòng tản nhiệt, phanh nòng khoét ba khe và lỗ miệng nòng; cạnh bevel 3–12 mm, weighted normals được apply; smooth với sharp angle 30°.
- Bake atlas UV Smart Project mới margin 0.006, bốn map PNG 2048: BaseColor, tangent Normal OpenGL, ORM (R AO/G roughness/B metallic), Emissive. BaseColor/normal nguồn được sử dụng; vật liệu cuối một slot M_W_Stillwatch_Hull nối map vào Principled (ORM tách G/B, AO lưu trong R; cavity grime cũng bake vào BaseColor).
- Gốc ở mặt sau ngàm, toàn bộ mesh về phía +X; socket parent vào mesh đúng mặt trước, không treo ngoài nòng.
- Ba góc Cycles 64 samples, adaptive sampling và denoise, 1600×1000; nền studio xám có gradient ánh sáng, ba softbox. Đã tự mở xem cả preview, side, back và compare. Compare ghép ảnh cũ bên trái, mới bên phải, không phải bản sao preview.

## Nguồn và license
Nguồn: `/home/hiepcao/Downloads/3D game game/weapon-gun/source/Weapon_Mesh_SK.obj` và ba texture `Low_smooth_04_Scope_Gun_PBR_*.png` trong thư mục textures của gói nguồn, đã copy vào source/. Downloads chỉ đọc.
**CHƯA RÕ LICENSE**: không tìm thấy file license trong phạm vi gói nguồn đã khảo sát. OBJ tham chiếu MTL không có; script tự dựng material và gắn texture nguồn.

## Lệnh đã chạy
Từ `/home/hiepcao/IronDawn`:
```bash
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b -t 16 --factory-startup --python-exit-code 1 --python Assets/Models/W_Stillwatch/build_W_Stillwatch.py
# exit 0 — dựng đầy đủ từ OBJ, bake, FBX, render, blend, comparison
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b -t 16 --factory-startup --python-exit-code 1 --python Assets/Models/W_Stillwatch/build_W_Stillwatch.py -- --resume --no-render
# exit 0 — hoàn thiện sharp angle 30°, dọn vertex rời, xuất lại; giữ preview đã render
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b --factory-startup --python-exit-code 1 --python Assets/Models/W_Stillwatch/verify.py
# exit 0 — nhập FBX trong scene trống; kiểm tra node texture riêng trong blend
```
`build.log`, `finalize.log`, `verify.log` giữ output thực tế. verification.json do verify.py sinh, không viết tay.

## Số đo cuối
- Kích thước: 1.5500 × 0.3352 × 0.4280 m.
- Min X: -0.0000000059 m (sai số float), 17847 triangles, 1 slot.
- Socket tới max X: 0.0000001192 m.
- Vertex rời: 0; face trùng: 0; tất cả checks tự động đạt.

## Giới hạn kiểm chứng
Không import/build Unreal theo phạm vi giao. FBX không bảo toàn graph ORM/emissive tùy chỉnh của Blender; bốn map được giao riêng, graph chuẩn nằm trong blend. Verify phân biệt kiểm tra hình học FBX và nối texture trong blend.
Tỉ lệ 60/30/10 và sắc độ được đánh giá qua ảnh, không phải phép đo diện tích pixel. UV Smart Project pack tạo atlas mới; chưa có kiểm tra độc lập giao nhau UV bằng thuật toán. Preview ưu tiên tiêu chí riêng 1600×1000 của task thay cho hướng dẫn chung 512×512.
