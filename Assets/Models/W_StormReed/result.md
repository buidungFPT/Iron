# redo-stormreed — thiet-ke-3

Trạng thái chung: **CHƯA ĐẠT toàn bộ chuẩn mỹ thuật**. Build và verifier kỹ thuật exit 0; không đồng nghĩa nghiệm thu mỹ thuật.

Cải thiện so với old_preview:
1. Thay silhouette ống đơn bằng receiver từ model.dae đã cắt phần báng/tay cầm trong tọa độ nguồn, làm sạch, đổi trục và ghép giáp; có ngàm mech dày, bốn lỗ khoan boolean và cáp cấp nguồn.
2. Dây đồng xoắn thật 9 vòng bằng curve chuyển mesh; tách màu đồng metallic, đĩa sứ ngà và vùng emissive tím xanh. Không dùng coil trắng phát sáng như băng quấn.
3. Ba điện cực cong hội tụ với ba tip phát sáng riêng; hai tụ hai bên bố trí lệch dọc, nắp kim loại, vạch đo cyan và dấu cảnh báo vàng.
4. Bevel, weighted normal, smooth by angle, UV Smart Project margin .004 và bốn atlas 2048; material cuối một slot M_W_StormReed_Hull nối BaseColor, OpenGL Normal, ORM và Emissive. ORM R=AO/G=roughness/B=metallic; AO chưa được nhân vào basecolor của material cuối (grime đã bake vào basecolor).
5. Ba camera thực, Cycles 64 samples denoise, 1600×1000; comparison trái=cũ/phải=mới. Đã tự xem preview, side, back, compare và old_preview. Ảnh so sánh co ngang mỗi ảnh để ghép vào 1600×1000.

Nguồn bắt buộc: /home/hiepcao/Downloads/3D game game/gun-leonel/source/model.zip. Giải nén nguyên archive tại source/model/. Dùng cả Material_001_albedo và Material_002_albedo trong shader hull; các map nguồn còn lại giữ nguyên trong source, không dùng hết. Không tìm thấy license trong archive: **CHƯA RÕ LICENSE**.

Kiểm chứng thực tế (Blender 4.5.15 LTS):
```bash
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b --python-exit-code 1 --python Assets/Models/W_StormReed/build_W_StormReed.py
# exit 0; build.log có BUILD COMPLETE, lưu blend và export FBX
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b --python-exit-code 1 --python Assets/Models/W_StormReed/verify.py
# exit 0; verify.log và verification.json do chính verifier sinh
```
Verifier import FBX vào scene trống để đo hình học, sau đó đọc thêm material từ .blend để kiểm tra đầy đủ bốn atlas. **Không** khẳng định bốn map tự nối khi import FBX: FBX giữ BaseColor/Normal/Emissive, mất graph Separate Color của ORM; field fbx_orm_auto_connection=false ghi rõ điều này. Pass trong JSON chỉ là các check kỹ thuật được liệt kê, không là pass toàn bộ brief.

Số liệu: 18.892 triangles, một mesh, một material slot, bbox 1.605 × 0.410 × 0.343 m; min X gần 0; khoảng cách socket tới max X=0 m. Socket parent mesh; mesh origin ở tâm mặt sau ngàm. Không có W_StormReed.blend1; save_version=0. Không import/build Unreal, không commit/push, chỉ sửa trong thư mục task. Thư mục làm việc không có Git repository khả dụng.

Phần còn tồn tại:
- **CHƯA ĐẠT** màu hull xanh than và độ thuôn của khối chính: render còn thiên xám kim loại, giáp trên vẫn khá vuông, độ bất đối xứng chưa mạnh; thân nguồn bị giáp mới che nhiều.
- **CHƯA ĐẠT** mức wear rõ ràng ở cạnh và phân bố 60/30/10 được nghiệm thu: có node pointiness/AO/noise và bake nhưng hiệu ứng chưa nổi bật, chưa có phép đo tỷ lệ silhouette.
- **CHƯA ĐẠT** tự nối ORM sau import FBX; phải dùng atlas ORM đúng kênh ở bước tích hợp Unreal. Chưa kiểm chứng trong Unreal theo lệnh cấm của task.
- Smart UV đã chạy nhưng chưa có audit hình học UV overlap độc lập; chưa chứng nhận mesh watertight/manifold toàn bộ sau crop nguồn. Các chi tiết là nhiều shell ghép trong một object.
- Preview chọn 1600×1000 theo brief chi tiết; không đồng thời tạo preview.png 512×512 theo hướng dẫn chung mâu thuẫn.
