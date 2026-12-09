# HUD rework

## Initial checksums
- IDHUD.h `b9b858b7faa7e2ee23d5525b8b47aedb74a471d44aa58d6ece4a7ceb98b0b70d`
- IDHUD.cpp `a64ddeb3047d63411405ce4720672233ca8a8507a992499cfb602809e8eb417a`
- IDRobot.h `f06ac9c3facf3980ad5650c832d886f79264a4b089e7094d1d64b328e5d27b8a`
- IDRobot.cpp `9e3210819137b80f5260d0bcb06109c51295db0889b0b671cb9acd446612909e`
- IDHitFeedbackTests.cpp `632d4a5f67ff1124069767139f912e792ed98ab19d2bcd6e9995e038ae59b7c7`

Implemented Slate font, Vietnamese labels, ammo panels and pure formatting helpers/tests, plus client damage RPCs. Weapon catalog display-name API was not present, so current code uses `.Name` (TODO for codex-3 integration). Unreal build/playtest intentionally not run per task.

## Vòng sửa — checksum trước khi sửa (sha256sum trực tiếp)
```text
992b5dcb78611f86d9358d619e0b02db110fe7472454c382d093d9ac907929c1  Source/IronDawn/IDHUD.h
759e1b951778797b746e1d1643bb21280b237e5e2524bc2aa387b55616f3036e  Source/IronDawn/IDHUD.cpp
b587101f57b8d23c5f8e2ef34a57456fff0413dee1950beb857267653e946099  Source/IronDawn/IDRobot.h
1d75422a5a188eedb837c26a8dc66152bc6d57c8e8107227db3eae847ee0ca21  Source/IronDawn/IDRobot.cpp
632d4a5f67ff1124069767139f912e792ed98ab19d2bcd6e9995e038ae59b7c7  Source/IronDawn/IDHitFeedbackTests.cpp
c5b66b9ae76ca8040eee352282a4b0bbec8c020dc7858405f79fa35413ec5603  Source/IronDawn/IDHUDTests.cpp
```
