# Lane 8 API
- `UIDTasks : UGameInstanceSubsystem`, save slot `IronDawnTasks_v1` (local, chưa chống gian lận).
- `bool OnMatchAwarded(bool bWon, int32 Kills)`, `bool ClaimTask(int32 Index)`, `bool ClaimCampaignMilestone(int32 Index)`.
- `int32 GetClaimableCount() const`, `GetTasks()`, `GetCampaignMilestones()`, `GetCampaignScore()`.
- `void SetTimeSource(TFunction<FDateTime()>)` và `ResetForTests()` để test UTC ghi đè.
- UI: `TSharedRef<SWidget> IDMakeTasksScreen(TWeakObjectPtr<UIDTasks>)`, `SIDTasksScreen` có 2 tab.
## Yêu cầu gửi lane 6/11
Lane 6 nối delegate `OnMatchAwarded(bool,int32)` vào `UIDTasks::OnMatchAwarded`; lane 11 dùng `GetClaimableCount` để gắn badge và mở `IDMakeTasksScreen`. API `ClaimLocalTask` cũ vẫn giữ nguyên.
