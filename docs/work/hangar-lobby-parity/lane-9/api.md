# Lane 9 API

- `UIDRewards`: local subsystem. `AddMatchPoints`, `GetPoints`, `OpenCrate(int32 Seed)` (deterministic `FIDRewardResult`), `GetOffers()` (4-hour local cycle), `SetNowSource` for tests.
- `UIDEvents`: local configured schedule. `GetEvents`, `GetActiveEvent`, `SetNowSource`.
- UI factories: `IDMakeRewardsScreen`, `IDMakeOffersScreen`, `IDMakeEventBanner`, `IDMakeEventScreen`; standalone Slate widgets with optional close target. Banner/screen use IronDawn naming and colors; local schedule/offers are not server authoritative.
- Yêu cầu lane 11: nối các factories vào sảnh và dùng `GetActiveEvent`/`GetOffers`; lịch và ưu đãi hiện local, bản thật cần server.
