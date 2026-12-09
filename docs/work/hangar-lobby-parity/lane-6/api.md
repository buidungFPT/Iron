# Lane 6 API contract

## Currency wallet
- `enum class EIDCurrency : uint8 { Credits, Core, Token };`
- `int32 GetBalance(EIDCurrency Currency) const;`
- `bool CanAfford(EIDCurrency Currency, int32 Amount) const;` — false for negative amount or insufficient balance.
- `bool Spend(EIDCurrency Currency, int32 Amount);` — atomic, never makes a balance negative; broadcasts `OnWalletChanged` only on success.
- `void Grant(EIDCurrency Currency, int32 Amount);` — ignores non-positive amounts; broadcasts on a positive grant.
- `bool IsTokenUnlocked() const;` Token unlocks at progression level **10**; before unlock balance remains inaccessible to spending.
- `DECLARE_MULTICAST_DELEGATE(FOnWalletChanged); FOnWalletChanged OnWalletChanged;`

## Robot ownership and empty bays
- `bool OwnsRobot(FName Archetype) const;`
- `bool GrantRobot(FName Archetype);` — idempotent; returns true only when newly granted.
- Empty bay is `INDEX_NONE` (`int32`); `EquipRobot(BayIndex, INDEX_NONE)` clears a bay, while non-empty archetypes require ownership.
- `bool GetCombatBuild(int32 BayIndex, FIDCombatBuild& OutBuild) const;` returns false for an empty bay; deploy/roster callers must skip empty bays. Lane 1/11 should update `IDController`/`IDGameMode` if their integration still assumes every bay is occupied.

## Match and XP events
- `DECLARE_MULTICAST_DELEGATE_TwoParams(FOnMatchAwarded, bool, int32); FOnMatchAwarded OnMatchAwarded;`
- `AwardMatchOnce(bool bWon, int32 Kills)` emits `OnMatchAwarded` exactly once for the accepted award.
- `float GetXPProgress() const` returns normalized progress in the current level's XP interval [0,1].

## Save compatibility decisions
- Legacy `credits` migrates to `Credits`.
- A robot present in a legacy equipped slot becomes owned during migration.
- New saves default to ownership of the three existing starter frames; empty bays remain supported.

## Yêu cầu gửi lane khác
- Lane 1/11: verify deploy/roster paths skip `INDEX_NONE` bays and preserve empty-bay behavior.
- Lane 7–10: use the wallet and delegates above; do not mutate progression save fields directly.
