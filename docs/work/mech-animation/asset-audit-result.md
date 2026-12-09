# Asset audit result

## Lệnh đã chạy

- `rg`/`sed` đọc `Source/IronDawn/IDWalkingMesh.cpp/.h`, `IDRobot.cpp`, các script và docs pipeline.
- `find` liệt kê nguồn: Scorpion/Hawk/Kid FBX; Fenrir BLEND và converted FBX.
- Python đọc `docs/work/model-import/result.json` để xác nhận loại mesh import: Hawk/Fenrir skeletal, Kid static.
- `strings` chỉ đọc FBX để tìm part names khi Blender không khả dụng.
- Đã thử Blender headless với script tạm `/tmp/audit_blender.py` cho cả 6 file (source/converted). `/snap/bin/blender` không chạy: snap báo `cannot create transient scope: DBus error ... kernel thread, refusing`; không có dữ liệu Blender runtime cho bones/tri/actions.

## Kết quả / giới hạn

Scorpion có dữ liệu xương thật từ `docs/work/scorpion-walking/import.json` và part/pivot/vertex records từ `rig.json`: 20 bones, đúng `B`, `Head`, 2×4 solver joints, rigid weights 100% theo part. Ba chassis còn lại có bằng chứng loại asset và một phần tên part từ nguồn, nhưng không thể tuyên bố số bone/tri/animation clip chính xác vì Blender headless bị môi trường chặn. Không chạy Unreal theo yêu cầu.

Không tìm thấy license/README cấp phép trong bốn thư mục nguồn; không suy đoán license. Cần chạy lại `/tmp/audit_blender.py` trên môi trường Blender hoạt động để hoàn thành số liệu Hawk/Fenrir/Kid và xác nhận hierarchy/action list trước khi rig tiếp.
