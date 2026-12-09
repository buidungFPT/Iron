# redo-bastion — thiet-ke-3

Nguồn gốc: tự dựng, không dùng asset bên thứ ba.

Thiết kế: nòng lớn thuôn, phanh nòng hai khoang mở hai bên, giáp nhiều lớp vát, hai piston kim loại, hộp đạn lệch bên có nắp/bản lề, khe sáng cam, viền cyan, sọc vàng gần đầu nòng và ngàm phía sau. Bevel và Weighted Normal đã apply; có boolean rãnh service trên lõi. Smart UV margin 0.006; bốn atlas PNG 2048, normal tangent OpenGL, ORM R=AO/G=roughness/B=metallic. Material cuối M_W_Bastion_Hull nối bốn texture. Cycles 64 samples, denoise, ba đèn, nền gradient. Đã tự xem cả bốn preview.

## Kiểm chứng thực chạy
Blender 4.5.15 LTS. Từ /home/hiepcao/IronDawn:

```bash
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b -t 8 --factory-startup --python Assets/Models/W_Bastion/build_W_Bastion.py > Assets/Models/W_Bastion/build.log 2>&1
# exit 0
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b -t 8 --factory-startup --python Assets/Models/W_Bastion/verify.py > Assets/Models/W_Bastion/verify.log 2>&1
# exit 0
```

verification.json do verify.py sinh từ import FBX vào scene trống: một mesh, 18,500 tam giác, một slot; bbox 1.592 × 0.406 × 0.310 m; min X gần 0; socket cách max X khoảng 0.0000011 m, parent vào mesh. Bốn texture tồn tại, 2048 và đã nối trong blend. Không build/import Unreal, không commit/push.

## Phần còn tồn tại
- CHƯA ĐẠT toàn bộ chuẩn mỹ thuật: còn gợn phản xạ ở vòng kim loại và lòng phanh nòng sau giảm polygon; chưa có bước shade smooth by angle riêng (hiện smooth + weighted normals).
- CHƯA ĐẠT chi tiết lỗ bu lông khoét chìm: có đầu fastener nhưng chưa khoét socket bu lông. Rãnh boolean ở lõi bị giáp ngoài che phần lớn.
- Muội ở đầu nòng hiện là vòng vật liệu tối; CHƯA ĐẠT lớp muội chuyển sắc tự nhiên. Mask mòn curvature/AO đã bake nhưng cần tinh chỉnh mỹ thuật thêm.
- FBX không lưu đầy đủ mạng shader ORM; verify xác nhận kết nối texture trong blend, không khẳng định Unreal tự tạo đúng vật liệu.
- Yêu cầu kích thước preview mâu thuẫn: giữ preview.png/side/back 1600×1000 theo spec chi tiết, bổ sung preview_512.png. Ảnh 512 hiện dùng góc sau.

Đầu ra nằm hoàn toàn trong /home/hiepcao/IronDawn/Assets/Models/W_Bastion/. Kỹ thuật kiểm tra tự động đạt; chưa tuyên bố đạt toàn bộ mỹ thuật.
