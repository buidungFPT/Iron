# redo-sunthread — thiet-ke-2

Đã làm lại model bằng hình học Collada Front/Mid/Rear nguồn, thay cho thân hoàn toàn primitive của bản cũ. Đã xuất Blender và FBX; kiểm tra kỹ thuật tự động đạt. Blender 4.5.15 LTS. Không import hoặc build Unreal.

Cải thiện cụ thể so với old_preview.png:
- Dùng lại mặt và UV DAE thật cho receiver/shroud/barrel; bỏ mặt thuộc báng/tay cầm và vertex không dùng. Số mặt nguồn giữ trước bevel: {'Rear': 98, 'Mid': 2990, 'Front': 3660}.
- Thêm thấu kính lớn, vòng phát mở với ba cánh giáp, hai conduit Bezier cong, năm lớp vây tản nhiệt, khe vàng và tấm dịch vụ bất đối xứng có rãnh boolean đã apply. Cạnh được bevel 3 mm/2 segments, Weighted Normal và sharp theo góc 30 độ.
- Bake albedo/normal/roughness/metallic/emissive nguồn cùng vật liệu bổ sung vào atlas 2048 mới; giữ một UV Atlas khi export, không dùng nhầm UVMap mặc định. Normal dùng Normal Map tangent OpenGL, không dùng Bump.
- ORM đúng R=AO, G=Roughness, B=Metallic; verify đọc lại PNG và so với từng ảnh kênh, sai số lớn nhất 0.0. Sửa bake emission trắng của vật liệu không phát sáng.
- Gốc tại tâm mặt sau ngàm, mesh hướng +X; thêm ảnh ngang và ba phần tư sau-trên. Giữ preview cũ trong old_preview.png, ảnh so sánh cũ trái/mới phải.

Nguồn bắt buộc: /home/hiepcao/Downloads/3D game game/sci-fi-gun/source/model.zip; dùng bản đã giải nén tại source/model/model.dae và textures Front_*, Mid_*, Rear_*. Không tìm thấy thông tin license trong bộ nguồn đang có: **CHƯA RÕ LICENSE**.

Lệnh đã chạy từ /home/hiepcao/IronDawn:
- `/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b --factory-startup --python Assets/Models/W_Sunthread/build_W_Sunthread.py` — exit 0 (build đầy đủ, bake sáu lượt và render).
- `/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b --factory-startup --python Assets/Models/W_Sunthread/build_W_Sunthread.py -- --repair-emission` — exit 0 (dùng lại atlas khác, bake lại emissive và render đủ góc).
- `/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b --factory-startup --python Assets/Models/W_Sunthread/build_W_Sunthread.py -- --finalize-uv` — exit 0 (dọn layer UV mặc định còn thừa, lưu blend và xuất lại FBX).
- `/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b --factory-startup --python Assets/Models/W_Sunthread/verify.py` — exit 0; import FBX vào scene trống. Chi tiết do script sinh trong verification.json.

Đo FBX: 16514 tam giác; 1 slot M_W_Sunthread_Hull; bbox [1.519999987352088, 0.39958930015563965, 0.36747558414936066]; min X -0.000000006 m (sai số float); socket cách max X 0.002500 m và parent vào SM_W_Sunthread. Bốn atlas 2048 nối shader; tất cả check tự động đạt.

Đã xem trực tiếp preview.png, preview_side.png, preview_back.png, preview_compare.png. Render Cycles 64 samples, denoise, ba đèn area, nền gradient tối, 1600×1000 theo yêu cầu cụ thể của task (ưu tiên hơn mẫu hướng dẫn chung 512×512).

Phần còn tồn tại / giới hạn:
- License **CHƯA RÕ LICENSE**; chưa xác nhận quyền phân phối nguồn.
- Không kiểm chứng trong Unreal theo lệnh cấm import/build; shader kiểm chứng trong blend, hình học/socket kiểm chứng qua FBX import lại. FBX không đảm bảo giữ đầy đủ mạng node ORM khi đưa vào Unreal, cần gán các atlas vào material tại bước tích hợp.
- Các tỷ lệ mỹ thuật 60/30/10 và màu nhìn dưới ánh sáng là đánh giá thị giác, không phải phép đo tự động. Chưa có kiểm tra tự động UV overlap/độ kín mesh; không tuyên bố các phép kiểm này đã đạt.
- Không thay dữ liệu gameplay Laser/Beam, tầm 8500, băng 32 vì ngoài phạm vi model.
