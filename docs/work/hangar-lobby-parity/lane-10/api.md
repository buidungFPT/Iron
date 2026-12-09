# Lane 10 API
- `UIDMail`: `GetUnreadCount`, `GetMessages`, `MarkRead`, `Claim`; local save `IronDawnMail_v1`, claim guarded one-time.
- `UIDRanking`: `OnMatchAwarded(bool,int32)`, `GetTrophies`, `GetRankName`, `GetLocalBoard`; online status says cần server.
- `IDGetXPProgress(int32)` returns level and normalized 0..1 progress; `SIDXPProgressRing` is Slate widget; `IDMakeProfileScreen` and `IDMakeNoticeScreen` are independent screens.
- Notice config is `FIDAgeNoticeConfig`; legal text must be verified by user against current regulations before release.
## Yêu cầu gửi lane 11
Include these independent widgets/screens from lane 10 in the hangar wiring. Do not modify lane 10 files.
