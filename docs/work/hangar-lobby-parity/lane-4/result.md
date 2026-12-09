d0449b1b8b2f13fc2f42e645f669d0f60edadad2de63015b6b83161db6e3234d  Source/IronDawn/IDCombatAudio.cpp
6eb115b795f84dfabdb97e1bfb5bf5f53570a15b8a3ae571add4d4e93ff2ce4f  Source/IronDawn/IDCombatAudio.h

## Thay đổi
- Tạo `IDUIAudio.h/.cpp`: 7 âm thanh procedural PCM an toàn biên độ, âm lượng master, ambience loop, bỏ qua commandlet/không có world.
- Tạo `IDUIButton.h/.cpp`: Slate button style chính/phụ, hover/pressed tint, scale 0.95 khi nhấn, click callback + âm thanh; helper reveal.
- Tạo `IDUIAudioTests.cpp`: kiểm tra wave hợp lệ cho mọi enum và callback/âm thanh của button.

## File
- Mới: `Source/IronDawn/IDUIAudio.h`, `IDUIAudio.cpp`, `IDUIButton.h`, `IDUIButton.cpp`, `IDUIAudioTests.cpp`.
- SHA256 trước sửa file có sẵn: `IDCombatAudio.cpp`, `IDCombatAudio.h` (ghi ở đầu file này).

## Kiểm tra
- `flock /tmp/irondawn-lobby-parity.lock bash -lc 'cd /home/hiepcao/IronDawn && bash Scripts/build.sh'` — BLOCKED bởi lỗi có sẵn ngoài phạm vi: `IDShop.h(7)` trùng enum `EIDCurrency` với `IDProgression.h(9)` trong UHT.
- Chưa chạy automation test vì build/UHT bị chặn.

## Vấn đề còn lại
- Cần lane sở hữu `IDShop.h` và `IDProgression.h` hợp nhất tên enum trước khi build/test toàn dự án.
