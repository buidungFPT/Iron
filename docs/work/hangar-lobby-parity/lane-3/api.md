# Lane 3 API
`IDHangarStage` dựng hiệu ứng sân khấu độc lập: `Build(AActor* Owner, const TArray<FVector>& PadLocals, int32 Quality)`, `SetSelectedPad(int32)`, `SetSeasonal(bool)`. Quality 0 không tạo spot light/hạt; quality >=1 tạo đèn theo bệ và hạt bụi. Màu IronDawn cyan #70B8C4 và cam #F59C29.

## Asset
Hiện dùng mesh cơ bản Engine, không cần asset cook mới. `Scripts/Hangar/README.md` ghi cách mở rộng asset.

## Yêu cầu gửi lane 2
Trong `AIDHangarDisplay::BuildStage`, tạo `IDHangarStage` với các vị trí bệ cục bộ và chuyển `SetSelectedPad` khi chọn bệ; giữ stage sống cùng actor.
