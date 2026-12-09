# Hit feedback result

## Checksum trước sửa

- IDHUD.h: `187bca2f1a566971a7cea975ee08f2a1413cc32ed0c0e8e6e049e5820ba3fe4c`
- IDHUD.cpp: `c890f332233cefe4c8d278c754433b8ca1aac351fcdd7d59ad856a21955d72f2`
- IDCombatVisual.h: `92db79894cab773d681a79a22d3782494eed41a6dea3d613bb8503fbaee3c903`
- IDCombatVisual.cpp: `ab92919b7265482df70c1607799a892ecf3090ec6f8156a1c12ed64a76c0616f`
- IDCombatAudio.h: `6eb115b795f84dfabdb97e1bfb5bf5f53570a15b8a3ae571add4d4e93ff2ce4f`
- IDCombatAudio.cpp: `d0449b1b8b2f13fc2f42e645f669d0f60edadad2de63015b6b83161db6e3234d`

## Đã đổi

- Thêm logic gộp damage 0,3 giây, tính góc hướng bị bắn và bảng màu hit marker IronDawn; test automation `IronDawn.HitFeedback.*`.
- HUD hiển thị khung khóa mục tiêu, máu/khiên, khoảng cách, trạng thái ngoài tầm; viền cảnh báo khi máu thấp.
- VFX impact tự giảm ở scalability thấp; giữ tia lửa/nổ procedural hiện có.
- Audio hit/death tiếp tục dùng `USoundWaveProcedural`, có giới hạn voice và attenuation theo cài đặt hiện có.

## Yêu cầu gửi mech-feel

Chưa cần API mới từ IDRobot. Hiện dùng `Health/Shield`, `GetWeaponDefinition().Range` và `Targeting->GetSelectedTarget()` công khai.

## Cần playtest

- Bắn khiên/thân/hạ gục để cân chỉnh màu, nhịp hit marker và độ rõ số damage.
- Kiểm tra target frame khi mục tiêu ngoài tầm, đổi mục tiêu, chết và ở xa.
- Kiểm tra hướng cảnh báo khi nhận sát thương từ nhiều hướng và preset scalability 0–3.
- Kiểm tra âm lượng hit/death với cài đặt người chơi và nhiều robot cùng lúc.

Không chạy Unreal build/editor theo yêu cầu task.
