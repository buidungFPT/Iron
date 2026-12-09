# redo-copperstorm — thiet-ke-1

Đã dựng và xuất asset, nhưng tổng thể **CHƯA ĐẠT** toàn bộ chuẩn mỹ thuật bắt buộc. Các check kỹ thuật được verify.py thực hiện đều PASS; không đồng nghĩa đã đạt toàn bộ đặc tả.

## Đã làm
- Dùng source/gun.obj (bản sao nguyên gốc từ /home/hiepcao/Downloads/3D game game/gun.obj). Giữ vùng lõi receiver/handguard, cắt phần ngoài, decimate 35.514 → 1.599 tam giác, solidify 8 mm và bọc giáp; silhouette cuối không còn báng, tay cầm, cò hay băng thẳng.
- Sáu nòng rỗng hướng +X, ba đai đồng, vỏ đầu nòng, trống trái, máng cong phân đoạn, motor/quạt phía sau, giáp trên và ngàm sau. Một mesh chứa toàn bộ các bộ phận; các đảo hình học không hàn thành một khối kín duy nhất.
- Bevel 3–12 mm, hai segment, angle limit 30°, Weighted Normal apply; shader noise và mask Pointiness, AO bake; không emissive. Smart UV margin 0.004, ba texture 2048 BaseColor/Normal OpenGL/ORM; một slot M_W_Copperstorm_Hull nối đủ ba texture trong .blend.
- Cycles 64 samples, denoise, key/fill/rim; ba ảnh 1600×1000 và preview_512.png. Đã trực tiếp xem đủ bốn ảnh, model không bị cắt khung.
- FBX import lại: 19.000 tam giác; bbox 1.487008 × 0.378506 × 0.399039 m; min X khoảng -0.00000001 m; socket cách max X 0.000008345 m, parent đúng mesh.

## Lệnh và kiểm chứng
Chạy từ /home/hiepcao/IronDawn bằng Blender 4.5.15 LTS:

```bash
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b -t 8 --factory-startup --python Assets/Models/W_Copperstorm/build_W_Copperstorm.py > Assets/Models/W_Copperstorm/build.log 2>&1
# exit 0 (lượt cuối)
/home/hiepcao/.cache/game-dua-xe/blender/blender-4.5.15-linux-x64/blender -b -t 8 --factory-startup --python Assets/Models/W_Copperstorm/verify.py > Assets/Models/W_Copperstorm/verify.log 2>&1
# exit 0
```

verification.json và build_stats.json do script chạy sinh ra. Lượt đầu build lỗi material OBJ không có node link; đã sửa bằng xóa slot gốc khi gán shader. Các lượt cuối chạy thành công. Không import/build Unreal, không commit/push, không sửa ngoài thư mục task.

## Nguồn và license
Nguồn donor do user chỉ định ở đường dẫn trên; không có thông tin license được cung cấp cùng task: **CHƯA RÕ LICENSE**. Hình học bổ sung và script được dựng riêng cho task này, không dùng texture tải ngoài.

## Phần còn tồn tại
- **CHƯA ĐẠT** yêu cầu khoét rãnh/khe/lỗ bu lông bằng boolean hoặc inset: khe tối và đầu bu lông hiện là hình học ghép; lỗ nòng là ring rỗng dựng trực tiếp. Chưa có ống dây.
- **CHƯA ĐẠT** shade smooth by angle: hiện smooth toàn bộ mặt với Weighted Normal đã apply. Chưa kiểm chứng độc lập overlap UV và mọi mặt tự giao sau decimate.
- **CHƯA ĐẠT** độ thuôn thân và tỷ lệ khối 60/30/10 chưa được đo định lượng; khối giáp chính còn khá hộp. Mask mòn đã giảm sau kiểm ảnh, nhưng chưa xác nhận tương đương curvature/AO wear chuẩn mỹ thuật ở mọi cạnh.
- **CHƯA ĐẠT** bảo toàn shader qua FBX: importer Blender chỉ phục hồi texture Normal; BaseColor và ORM được nối đầy đủ trong .blend nhưng graph multiply/separate channels không được FBX chuyển đầy đủ. Khi tích hợp cần tạo material đọc BaseColor/Normal/ORM từ textures/. Không tuyên bố FBX tự nối đủ texture trong Unreal.
- Không xác minh gameplay hitscan/băng 90/tầm 4500 vì đây là asset thuần hình học và không được sửa gameplay.
