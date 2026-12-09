# Lane 4 API

## Công bố
- `enum class EIDUISound : uint8`: `Ambience`, `ButtonClick`, `PanelOpen`, `PanelClose`, `Lift`, `Reward`, `Error`, `Count`.
- `IDUIAudio::Play(UWorld*, EIDUISound, float Volume=1.f)`, `StartAmbience`, `StopAmbience`, `CreateWave(UObject*, EIDUISound)`, `GetMasterVolume/SetMasterVolume`.
- `SIDUIButton`: Slate button với `.Label`, `.Primary`, `.World`, `.OnClicked`; scale nhấn 0.95, màu hover/pressed, phát `ButtonClick`. `SIDUIReveal(Content, Duration)` là helper bọc widget reveal.

## Gửi lane 11
Dùng `SNew(SIDUIButton).Label(...).Primary(true/false).World(World).OnClicked(...)`; gọi `IDUIAudio::StartAmbience(World)` khi mở sảnh và `StopAmbience` khi đóng. Âm lượng UI có thể nối slider vào `SetMasterVolume` (giá trị 0..1).

## Gửi lane 7–10
Các widget độc lập có thể dùng `SIDUIButton`, truyền callback đóng/mở và `World`; không cần sửa `IDFrontEnd`.
