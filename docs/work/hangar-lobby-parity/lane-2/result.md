# Lane 2 result

## SHA-256 trước khi sửa
- Source/IronDawn/IDHangarDisplay.h: a942bd88505d52c888dfa4b92a1dbb4dd776808b8c2b19ad48eb8b4e1a6ef145
- Source/IronDawn/IDHangarDisplay.cpp: 5e1b8f3233a0c80e2ba3ef4d2f743af13bff4cdd9391e2e6099c21994a2cfd5e
- Source/IronDawn/IDHangarTests.cpp: aec6fefc94cec62808f996c757344967d719ef9814524803272257e647913fb3
- Source/IronDawn/IDRobotVisuals.h: 8913aaaccfb629a1e0f2b1f8de89552f55594cbf50b780213f7fb2c001ebb8de
- Source/IronDawn/IDRobotVisuals.cpp: 6d4bc970bebf9fb62d092c9d83405dd87935ee078e7e54d7b7fa55cfc9cb91c5
4c0de00c55c63b51b7b40af9ebaed43cc4c6f298781a89a966931b4a35c47fa4  Source/IronDawn/IDHangarDisplay.h
5d58bab48a46a7fde11af91414cb805a126b5bf52123699258986058252ed3de  Source/IronDawn/IDHangarDisplay.cpp
0bd3fe1bc238c854947f54e7c7fc4249b33db6f80ba1d61797bace1392b2abd9  Source/IronDawn/IDHangarTests.cpp
8913aaaccfb629a1e0f2b1f8de89552f55594cbf50b780213f7fb2c001ebb8de  Source/IronDawn/IDRobotVisuals.h
6d4bc970bebf9fb62d092c9d83405dd87935ee078e7e54d7b7fa55cfc9cb91c5  Source/IronDawn/IDRobotVisuals.cpp

## Thay đổi
- Thêm tick khi pause, idle thở/lắc model và súng, tự tắt theo quality 0.
- Thêm PlayBayTransition/tiến độ/trạng thái; rebuild tự kích hoạt hiệu ứng hạ/nâng 0.6 giây.
- Bay `INDEX_NONE` không tạo robot, nhưng vẫn giữ pad top làm neo nút `+`.
- Thêm test chuyển bệ và neo bệ vào IDHangarTests.cpp.

## Kiểm tra
- Đã chạy `flock ... bash Scripts/build.sh`: FAIL ngoài phạm vi do EIDCurrency trùng trong IDShop.h và MD_Surface thiếu trong IDHangarStage.cpp.
- Chưa chạy test Unreal vì build bị chặn.
