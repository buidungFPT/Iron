# Lane 7 API

- `UIDShop` (`UGameInstanceSubsystem`), local save slot `IronDawnShop_v1`.
- `GetOffers()`, `IsOwned(Id)`, `Purchase(Id, Bay=INDEX_NONE)`, `PurchaseRobot(Archetype,Bay)`, `GetBalance(EIDCurrency)`, `GetLastMessage()`, `Save()`.
- `IDMakeShopScreen(UIDShop*, FSimpleDelegate OnClose)` returns independent Slate shop screen. Tabs Robot/Vũ khí/Gói; all purchases display local.
- Currency enum currently declares Credits/Core/Token for compatibility with lane 6. Lane 6 should expose wallet methods with the same enum and allow shop to delegate balances/spending; integrate `Purchase` and `PurchaseRobot` when wallet API is available.
- Robot catalog IDs `robot_0..robot_2` correspond to three existing archetype slots; `PurchaseRobot` requires `Bay >= 0` and currently records ownership locally.
