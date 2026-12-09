2828cd6c8c6d5b1d388b3f91ba9cf8b69532f655c9fa58d6c06b267008bf20ca  Source/IronDawn/IDProgression.h
7924eea1ba93b6cd46ab17e7acb224e8f3835b97e9d453d80728e54b1fc67406  Source/IronDawn/IDProgression.cpp
e910f6eecff9f05586ef8f83dd2a3d0c9eda33c393cce0a535a1e16fd3249008  Source/IronDawn/IDProgressionInventory.cpp
19518bc570264dfe74b9dd64213c4919627a422127b3e786607e30233ddc20d4  Source/IronDawn/IDProgressionTests.cpp
515fe1a4f4f3bd4be298bcaa8a644216b51032698e1b57f3a6169bf67909b97d  Source/IronDawn/IDInventoryTypes.h
f128cda5450aba0d3989f90c4627226894038b6d2b6b17e436c0d257ac9423b6  Source/IronDawn/IDInventoryCatalog.h

## Thay đổi
- Công bố hợp đồng ví/sở hữu robot/delegate tại api.md.
- Thêm EIDCurrency dùng chung, số dư Credits/Core/Token, khóa Token cấp 10, Spend/Grant/CanAfford và OnWalletChanged.
- Thêm sở hữu robot, bay trống INDEX_NONE, GetCombatBuild từ chối bay trống, XP progress và OnMatchAwarded.
- Tương thích save cũ: giữ Credits, suy ra sở hữu từ archetype đã trang bị; save mới có 3 khung đầu.

## Kiểm chứng
- Lệnh: `flock /tmp/irondawn-lobby-parity.lock bash -lc 'cd /home/hiepcao/IronDawn && bash Scripts/build.sh && bash Scripts/test.sh'`
- Kết quả: build bị chặn bởi lỗi có sẵn ngoài phạm vi lane 6 (`IDUIProfile.h/.cpp`, `IDUIShop.cpp`); thêm include IDInventoryTypes cho IDShop đã xử lý lỗi enum của lane 6.
9e53db1699eeb327b39f1a27531c572885783bf4e7450f9e67151b227e6f3fd0  Source/IronDawn/IDProgression.h
1ea1dc803bdc578f1511f59e6388b5c33e8d05bb99c5e6800ce334b60f23ebe4  Source/IronDawn/IDProgression.cpp
094d1900229cb5dc67ecb9dca4ac58a1e815d3f097e45d33fd8669054608557e  Source/IronDawn/IDProgressionInventory.cpp
a4016b371cf51aba5dde6b08d257d0e0e93df903f0c8aea37dfae07321f758b8  Source/IronDawn/IDProgressionTests.cpp
4e0d5a8b0ac1479b7bb2879ba5f2993eca456682ed67fc7749dc09ad28efabb4  Source/IronDawn/IDInventoryTypes.h
f128cda5450aba0d3989f90c4627226894038b6d2b6b17e436c0d257ac9423b6  Source/IronDawn/IDInventoryCatalog.h
