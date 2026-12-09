# Lane 5 API

## SIDBadge (`Source/IronDawn/IDUIBadge.h`)
- `class SIDBadge : public SCompoundWidget`
- `SLATE_BEGIN_ARGS(SIDBadge) SLATE_ATTRIBUTE(int32, Count) SLATE_ARGUMENT(bool, bAlert) SLATE_END_ARGS()`
- `void Construct(const FArguments& InArgs)`
- `static TSharedRef<SWidget> IDWithBadge(TSharedRef<SWidget> Content, TAttribute<int32> Count, bool bAlert = false)` phủ badge góc trên phải nội dung.
- Hiển thị chấm đỏ khi `bAlert=true` và count bằng 0; số 1–99; `>99` khi lớn hơn 99; ẩn khi count bằng 0 và không alert.

## Countdown (`Source/IronDawn/IDUICountdown.h`)
- `FString IDFormatRemaining(FTimespan Remaining)` thuần, tiếng Việt gọn: ngày/giờ/phút/giây; hết hạn trả `TEXT("Đã hết hạn")`.
- `class SIDCountdown : public SCompoundWidget`
- `SLATE_ATTRIBUTE(FDateTime, EndUtc)`; `SLATE_ARGUMENT(FString, ExpiredText)`; `SLATE_ARGUMENT(TFunction<FDateTime()>, TimeSource)`
- `void Construct(const FArguments& InArgs)`; nguồn mặc định `FDateTime::UtcNow`, cho phép ghi đè trong test.

## Yêu cầu gửi lane khác
- Không có.
