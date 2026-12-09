# Lane 11 — câu hỏi/blocker

1. Lane 1 chưa ghi `READY`, nên chưa được phép sửa/tích hợp `IDFrontEnd.*`, `IDController.*`, `IDFrontEndTests.cpp` theo context.
2. Lane 2–4 và 6–10 chưa có `api.md`; chưa thể chốt chữ ký widget/API để nối mà không tự đoán.
3. Chưa thấy yêu cầu module/plugin mới trong source hiện tại; nếu lane khác cần Niagara hoặc module khác, lane đó cần ghi rõ dependency và lý do vào api.md để lane 11 cập nhật Build.cs/uproject.
