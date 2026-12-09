# T5 kết quả

## SHA-256 trước khi sửa
8470631d367912c2934412e3ea416916c24547cd7a1c4aded61476748401e33a  Source/IronDawn/IDEvents.h
a5db0f5a61cc9e1699c4697a55f96289748d6e887d2a5795eb9eeec7405f9906  Source/IronDawn/IDEvents.cpp
3c620f11004ae3c0e3dc7a50e6c9edd0e8798211be33615ec5f51a085cacd5a8  Source/IronDawn/IDRewards.h
f8c324a8ddeffa316af3e1061e671390fc52ba3694f03337df3f0ef844a67c41  Source/IronDawn/IDRewards.cpp
d019164f18af12177000edd20209ebfff8103168d1231c0f0fd35ea07f16172b  Source/IronDawn/IDUIProfile.h
31328f1cb0f02a2a6c912e8cdba1b86613971aa0803c49f2932b9d2239c45152  Source/IronDawn/IDUIProfile.cpp
cf0b0cc2acf8d1f2bcdcf3a1280ed7afcc3e01e25f8dbfdaa2a49aed3ba38ba0  Source/IronDawn/IDLobbyPanels.cpp
006594eca0918d5a222a4635d5c56a78ecc6f864e43d3a24db1db0e7a19c1706  Source/IronDawn/IDLobbyPanelsTests.cpp

## Phạm vi và kiểm chứng
- Đang sửa đúng các file trong phạm vi T5; không build Unreal theo yêu cầu.
- Chưa chạy được kiểm thử engine; sẽ ghi kết quả cuối lượt.

## Đã sửa
- Sửa include UE 5.4.4 cho `SLeafWidget`, `SBoxPanel`, `SProgressBar` và thêm `Engine/GameInstance.h` cho factory sự kiện.
- Banner/thẻ sự kiện dùng biểu tượng Flag, tiêu đề và `SIDCountdown(EndUtc)`; thẻ sự kiện đang hoạt động dùng viền cam.
- Hòm tiếp tế có tiến độ điểm, nút mở hòm và hiển thị kết quả `FIDRewardResult`.
- Ưu đãi có giá, nút MUA bị vô hiệu hóa (chưa có API mua) và đếm ngược chu kỳ 4 giờ vì `FIDOffer` hiện chưa có `EndUtc`.
- `SIDXPProgressRing` nhận Slate attributes, vẽ vòng nền/vòng tiến độ và cấp; lobby truyền lambda đọc `UIDProgression`.
- Bổ sung test factory null và XP attribute lambda trong `IDLobbyPanelsTests.cpp`.

## Kiểm tra
- Không build Unreal theo yêu cầu task.
- Đã đối chiếu chữ ký `FSlateDrawElement::MakeText` trong Engine 5.4.4.
- Chưa xác nhận biên dịch/runtime trên Unreal Editor.

## Lưu ý
- Call site trong `IDFrontEnd.cpp` hiện nằm ngoài phạm vi T5 và vẫn gọi overload không có `UGameInstance`; overload có GI đã giữ nguyên để nơi tích hợp trong phạm vi khác chuyển sang dùng dữ liệu subsystem.

## Trạng thái bàn giao chính xác
- Đã sửa: `IDEvents.cpp`, `IDRewards.cpp`, `IDUIProfile.h/.cpp`, `IDLobbyPanels.cpp`, `IDLobbyPanelsTests.cpp` và hai tài liệu T5. Không sửa subsystem logic, không sửa file codex-5/6.
- Đã đọc log `docs/work/hangar-lobby-parity/lane-10/build-test.log`: lỗi macro `_Percent`/constructor được sửa bằng thân constructor và giá trị mặc định; lỗi `Widgets/Layout/SVerticalBox.h` được sửa thành `Widgets/SBoxPanel.h`.
- XP paint đọc attribute mỗi lần vẽ, widget volatile để cập nhật trong invalidation panel. Test kiểm tra lambda trả dữ liệu mới sau khi thay Percent/Level và tương thích giá trị hằng.
- Lobby dùng trực tiếp factory banner mới; FrontEnd cần codex-6 sửa 3 call site sang overload `(GameInstance, nullptr)`. Không được coi tích hợp runtime dữ liệu màn modal là xong trước khi việc này được xử lý.
- `FIDEvent` không có Description/Rewards; không bịa phần thưởng. `FIDOffer` không có EndUtc/Name/API mua; lịch 4 giờ là fallback local, không phải thời hạn server. Nút MUA bị vô hiệu hóa, có thông báo chưa khả dụng. Phần mua ưu đãi chưa xong vì yêu cầu giữ nguyên subsystem và chưa có hợp đồng mua.
- Bash exec tại lane này chạy được. Không kiểm chứng được quyền Bash của kiểm thử viên khác; trưởng phòng cần xác nhận trước khi giao build/test. Chưa build/chạy Automation/UI vì task cấm build/UnrealEditor.
- Không có Git: `git diff` không khả dụng, không có kết quả diff check. Rà soát source có giới hạn và kiểm tra include trực tiếp thay thế.
