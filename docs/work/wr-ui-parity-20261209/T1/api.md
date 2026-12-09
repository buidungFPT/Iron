# T1 — API bàn giao

- `enum class EIDUIIcon : uint8 { Star, Gear, Crate, Chevrons, Check, Trophy, Envelope, Cart, Gift, Lock, Flag, Plus, User, Wrench, Ammo };`
- `class IRONDAWN_API SIDUIIcon : public SLeafWidget`: `Kind(EIDUIIcon)`, `Color(TAttribute<FLinearColor>)`, `HitTestInvisible(bool=true)`. Desired size 40×40, co giãn nét theo vùng vẽ. Include `IDUIIcons.h`.
- `SIDUIButton`: thêm `SLATE_DEFAULT_SLOT(FArguments, Content)`; dùng `SNew(SIDUIButton)[Content]`. Có content thì ưu tiên content, nếu không giữ Label. API Label/Primary/World/OnClicked/TriggerClickForTest giữ nguyên.
- `enum class EIDUIButtonStyle : uint8 { Primary, Quiet, Tile };` Chọn `.Style(EIDUIButtonStyle::Tile)`. `.Primary(false)` cũ vẫn chọn Quiet nếu không chỉ định style khác. Tile: #1A2630, radius 6, viền xanh mờ. Style được sở hữu bởi widget.
- Giữ nguyên `FIDLobbyActions`, `IDLobbyTokenLocked(int32)` và bốn factory trong `IDLobbyPanels.h`.

## Kích thước để codex-5 đặt vị trí (tham chiếu 1280×720)

| Factory | Kích thước | Vị trí đề nghị |
|---|---|---|
| IDMakeLobbyTopBar | cao 64; rộng theo parent | stretch cạnh trên |
| IDMakeLobbyLeftColumn | rộng 180; cao 394 | trái, dưới top bar |
| IDMakeLobbyRightColumn | rộng 64; cao 204 | phải, dưới RA TRẬN |
| IDMakeLobbyShopButton | 200×72 | góc dưới phải |

LeftColumn: banner 180×90; ba ô 84×84 cách 6; nút 18+ 44×28 cách 6. RightColumn: ba ô 64×64, khoảng cách 6. Icon trái 36, phải 24. Profile ring đặt trong vùng 52×52. Chip tiền tự co theo text, icon 20, nút cộng 26×26.

Callback: Core/Token cộng → OpenShop; CR cộng → OpenEarnCredits. Token dưới cấp 10 thay icon bằng Lock, ghi “Token · Cấp 10”, ẩn cộng. Event dùng Title/EndUtc của UIDEvents; offer chưa có EndUtc nên LocalScheduleEnd gom fallback local theo chu kỳ 4 giờ. Badge hòm hiện “!” khi GetPoints() >= 100. Các lambda giữ GI bằng weak pointer, chịu được GI/subsystem null.

Lưu ý: SIDXPProgressRing hiện có chỉ vẽ nền trong implementation ngoài phạm vi T1; T1 tái sử dụng nguyên API này. Cần kiểm thử build và hình ảnh bởi tầng kiểm thử.

- `SIDUIButton` đặt render transform pivot tại `(0.5, 0.5)` để scale khi nhấn co quanh tâm.
- `SIDUIReveal(Content, Duration)` trả về widget reveal có nội suy opacity từ 0→1 và scale 0.94→1 trong `Duration` giây.
