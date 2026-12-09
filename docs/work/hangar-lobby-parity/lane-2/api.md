# Lane 2 API

- `AIDHangarDisplay::PlayBayTransition(int32 Bay)` bắt đầu hiệu ứng bệ nâng ~0.6 giây; an toàn khi bay không hợp lệ/trống.
- `SetIdleEnabled(bool)` bật/tắt idle; mặc định bật, tự tắt khi scalability quality 0.
- `IsBayTransitionActive(int32)`, `GetBayTransitionProgress(int32)` dùng cho test/UI.
- `GetDisplayedArchetype()` trả `INDEX_NONE` cho bay trống; `GetPadTop()` vẫn trả điểm neo nút `+`.
- Actor tick khi world pause (`bTickEvenWhenPaused`).

## Yêu cầu gửi lane 3
Khi `lane-3/api.md` READY, cần thay `BuildStage()` bằng API `IDHangarStage` theo hợp đồng context; hiện chưa có API để tích hợp.
