# Xem ba robot mới

Map: `/home/hiepcao/IronDawn/Content/Maps/NewRobotReview.umap`.
Trong cửa sổ Unreal đang mở: Content Browser > Content > Maps > NewRobotReview, nhấp đúp để mở. Nếu có thay đổi map chưa lưu, lưu trước khi chuyển. Không cần chạy thêm editor.

- World Outliner: chọn `Catfish Mech`, `Le Pink Mech`, `Yellow Heavy Robot`, đưa chuột vào viewport rồi nhấn F để focus.
- Giữ chuột phải + WASD để bay quanh, cuộn chuột khi giữ chuột phải để đổi tốc độ. Alt + chuột trái để orbit quanh điểm focus, Alt + chuột phải để zoom.
- Mỗi mẫu có camera `Front`, `Back`, `Detail`. Chọn camera trong Outliner, chuột phải > Pilot để xem từ góc đặt sẵn; thoát Pilot để di chuyển tự do.
- Nhấp đúp mesh trong Content/Models/<tên_gói> để mở Static/Skeletal Mesh Editor, xem UV, wireframe và từng material slot.
- Play trong map này dùng GameModeBase/free-fly pawn, không sinh bot hoặc chạy trận đấu.
- Khi chưa có editor mở, dùng `bash /home/hiepcao/IronDawn/Scripts/review_robots.sh`.

## Asset
| Mẫu | Thư mục tuyệt đối | Dạng | Texture |
| --- | --- | --- | --- |
| Catfish Mech | /home/hiepcao/IronDawn/Content/Models/catfish_mech_low_poly_animated | Skeletal Mesh, giữ skeleton | 24, tối đa 4K |
| Le Pink Mech | /home/hiepcao/IronDawn/Content/Models/le_pink_mech_by_jungle_jim | Static Mesh | 5, tối đa 4K |
| Yellow Heavy Robot | /home/hiepcao/IronDawn/Content/Models/yellow_heavy_robot_8k_downloadable | Static Mesh | 17, tối đa 8K |

Đã nối BaseColor, Normal, Metallic, Roughness, AO, Emissive theo kênh nguồn có sẵn, normal không dùng sRGB. Một slot generic của Catfish không có texture gốc nên dùng màu trung tính; kênh thiếu giữ giá trị mặc định. Giữ nguyên file ZIP và độ phân giải texture, không chỉnh robot trong gameplay. Chưa nhập/retarget animation, chưa tối ưu mobile.

## Kiểm chứng
- Import commandlet exit 0; tạo 3 mesh, skeleton của Catfish, 11 material và 46 texture cùng map có 9 camera.
- Reload commandlet riêng exit 0: mesh, skeleton, material slot, base color, texture, actor và GameModeBase hợp lệ; xem verification.json cùng thư mục.
- Python compile và bash syntax check đạt. Không sửa C++, không cần build lại module.
- Nguồn Pink/Yellow thiếu smoothing-group metadata; Catfish có cảnh báo zero-length normal khi xây tangents. Cần kiểm tra trực quan trước khi dùng sản phẩm.
- Mở thêm editor render bị lỗi `Out of memory on Vulkan`; GPU GTX 1650 có 4GB, bộ nhớ đang dùng khoảng 3.6GB và một editor của user đã chạy. Đã đóng đúng tiến trình editor vừa mở thêm; giữ nguyên editor có sẵn. Chưa xác nhận hình ảnh render hoặc hiệu năng. Log /tmp/irondawn-new-review-editor.log.

Scripts riêng: Scripts/Models/import_new_robot_review.py và verify_new_robot_review.py. Import script giữ mesh có sẵn; map đã tồn tại sẽ được bảo vệ khỏi ghi đè. Không chạy lại importer sau khi sửa material thủ công vì nó tái tạo material của ba gói này.
