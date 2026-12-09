# Lane 2 questions / blockers

- Build/test bị chặn bởi thay đổi lane khác trong shared tree: `IDShop.h` khai báo trùng `EIDCurrency` với lane 6 (`IDProgression.h`), và `IDHangarStage.cpp` dùng `MD_Surface` chưa khai báo. Lane 2 không sửa các file ngoài phạm vi.
- `lane-3/api.md` chưa READY nên chưa thể thay `BuildStage()` bằng `IDHangarStage`.
