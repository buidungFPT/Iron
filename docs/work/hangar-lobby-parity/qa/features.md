# QA đối chiếu tính năng ví và sảnh (lane 6–10)

Đối chiếu source hiện tại với `lobby-inventory.md`. `S` = cần backend/server; các triển khai local hiện tại phải được xem là giả lập. Không có lane 7–10 nào nối delegate `UIDProgression::OnMatchAwarded` vào subsystem tương ứng trong source đã đọc.

| mục | trạng thái | bằng chứng | đã nối sảnh? | test | vấn đề |
|---|---|---|---|---|---|
| T1 Hồ sơ + vòng XP | Một phần | `Source/IronDawn/IDUIProfile.cpp:5-8` có tính XP/ring và factory; `Source/IronDawn/IDFrontEnd.cpp:347-356` chỉ mở hồ sơ cũ | Chưa: factory độc lập, FrontEnd chỉ `EScreen::Profile` | Chưa thấy test tương ứng; `IDProgressionTests.cpp:24` chỉ test level | Ring chưa được dùng trong màn hồ sơ; màn chỉ tiêu đề “HỒ SƠ PILOT”; thống kê chưa có |
| T2 Core | Đạt một phần | `IDProgression.h:26-29,46-55`; `IDProgression.cpp:80-101` | Chưa: top bar chỉ hiển thị CR (`IDFrontEnd.cpp:359-366`) | `IDProgressionTests.cpp:18,21-23,60-64` | Ví local; nạp thật là S; không có nút `+`/Cửa hàng nối sảnh |
| T3 CR | Đạt | `IDProgression.h:26,45-49`; `IDProgression.cpp:79-101` | Có hiển thị số CR, nhưng không có hành động kiếm/mua nối nút `+` (`IDFrontEnd.cpp:359-366`) | `IDProgressionTests.cpp:17,20-23,60-61` kiểm tra không âm/chi tiêu | local save, không server authoritative |
| T4 Token khóa theo cấp | Đạt một phần | `IDProgression.cpp:85,88-90`; `IDProgressionTests.cpp:19,62-63` | Chưa hiển thị Token/ổ khóa trong sảnh | Có test khóa/mở cấp 10 và spend | Không có UI Token; local only |
| C3 Bay trống + | Đạt một phần | `IDProgression.cpp:142-143` hỗ trợ `INDEX_NONE`; `IDProgression.h:61-67` | Chưa: `IDFrontEnd.cpp:321` ép type `Clamp(...,0,2)` và hotspot không có nút “+” | `IDProgressionTests.cpp:28,31-33` có sentinel/EquipRobot nhưng chưa test UI bay trống | Display/UI có thể vẫn coi bay trống là robot; cần lane 11 nối |
| C4 Banner mua robot | Chưa có | Không thấy banner/mua robot trong `IDFrontEnd.cpp`; shop entry chỉ tồn tại độc lập | Chưa | `IDShopTests.cpp:6-14` chỉ helper mua/duplicate/thiếu tiền | `PurchaseRobot` không gọi `OwnsRobot/GrantRobot` lane 6; chưa có callback mở shop từ bay trống |
| L1 Thông báo tuổi | Đạt một phần | `IDUINotice.cpp:4` render AgeLabel/PlayTimeWarning; `IDUINotice.h:6` factory | Chưa nối vào FrontEnd | Chưa thấy `*Tests.cpp` cho notice | Nội dung pháp lý cần user xác minh; UI độc lập, chưa ghi “local” (đây là cấu hình local, S khi yêu cầu tuân thủ phát hành) |
| L2 Banner sự kiện | Đạt một phần | `IDEvents.cpp:4-5` lịch local; `IDEvents.cpp:9-10` banner/screen factory | Chưa nối | `IDRewardsTests.cpp:23-31` test active/expired | Lịch phải server authoritative (S); banner không hiển thị countdown dù nhận `EndUtc`; UI không ghi rõ local |
| L3 Chiến dịch | Đạt một phần | `IDTasks.cpp:7-21` milestones/campaign score; `IDUITasks.cpp:9-10` tab Chiến dịch | Chưa nối | `IDTasksTests.cpp:16` test milestone claim | Thưởng mốc chưa grant vào ví lane 6; không subscribe `OnMatchAwarded`; UI độc lập và không ghi local |
| L4 Sự kiện giới hạn | Đạt một phần | `IDEvents.cpp:4-5` active window; `IDEvents.h:9-10` factories | Chưa nối | `IDRewardsTests.cpp:23-31` | Cần server time (S); banner callback bỏ qua `EndUtc` (`IDEvents.cpp:9`), không countdown thực |
| L5 Hòm tiếp tế | Đạt một phần | `IDRewards.cpp:5-7,11` points/crate + screen | Chưa nối | `IDRewardsTests.cpp:6-20` test seed, tiêu điểm, reset tháng | Không save slot `IronDawnRewards_v1`; phần thưởng chỉ trả struct, không `Grant` vào ví; UI không ghi local |
| L6 Ưu đãi | Đạt một phần | `IDRewards.cpp:8,12` chu kỳ 4 giờ + offers screen | Chưa nối | `IDRewardsTests.cpp:34-45` test chu kỳ 4 giờ | Không save riêng; giá/tiền local, thanh toán thật là S; UI “Ưu đãi” không ghi local |
| R2 Nhiệm vụ ngày | Đạt một phần | `IDTasks.cpp:14-20` reset theo UTC source/claim; `IDTasks.h:13` slot `IronDawnTasks_v1`; `IDUITasks.cpp:9` màn | Chưa nối | `IDTasksTests.cpp:4-12` reset/progress/claim | Không nối `OnMatchAwarded`; claim không grant ví lane 6; UI không ghi local dù API là local |
| R3 Xếp hạng | Đạt một phần | `IDRanking.cpp:2-3`; `IDRanking.h:6` online status cần server | Chưa có widget/factory nối sảnh | Không thấy `IDRankingTests.cpp` | Không save; không subscribe delegate lane 6; chỉ bảng 1 người local; S online |
| R4 Hộp thư | Đạt một phần | `IDMail.cpp:4-8`; `IDMail.h:8` slot `IronDawnMail_v1` | Chưa có màn/factory và chưa nối sảnh | Không thấy `IDMailTests.cpp` | `Claim` gọi `AwardMatch(false,0)` thay vì `Grant(Credits,...)`, sai API ví và sai semantics; UI thư chưa có; local, thưởng thật có thể S |
| R5 Cửa hàng | Một phần | `IDShop.cpp:5-20`; `IDUIShop.cpp:8-11` có tab/mua local | Chưa nối sảnh | `IDShopTests.cpp:6-14` chỉ test helper, không test subsystem/persistence/bay | Shop tự giữ `Data.Credits/Core/Token`, `GetBalance` và `Purchase` không dùng `UIDProgression::Spend/Grant/OwnsRobot/GrantRobot`; `PurchaseRobot` chỉ kiểm tra Bay>=0 rồi mua; token khóa không kiểm tra; local payment là S |

## Đối chiếu API ví lane 6

- `UIDProgression` công bố `Spend`, `Grant`, `OwnsRobot`, `GrantRobot`, `OnMatchAwarded`, `OnWalletChanged` (`IDProgression.h:46-55`). Logic ví có kiểm tra số âm và broadcast (`IDProgression.cpp:88-101`), test có kiểm tra (`IDProgressionTests.cpp:54-65`).
- Lane 7 không dùng API ví: tự khai báo `EIDCurrency` tương thích và lưu ba số dư trong `UIDShopSave`; xem `IDShop.cpp:12,17-20`. Đây là kiểu dữ liệu/ví trùng và có thể lệch dữ liệu progression.
- Lane 8 có hàm cùng tên `OnMatchAwarded` nhưng không bind delegate lane 6; xem `IDTasks.cpp:19` và không có `OnMatchAwarded.Add...`. Claim không gọi `UIDProgression::Grant`.
- Lane 9 không dùng ví lane 6: rewards trả `FIDRewardResult`/điểm nội bộ (`IDRewards.cpp:5-8`), không gọi `Grant`; events chỉ lịch.
- Lane 10 không dùng `OnMatchAwarded` lane 6; ranking tự có `OnMatchAwarded` (`IDRanking.cpp:2`) và mail claim dùng `AwardMatch` (`IDMail.cpp:7`) thay vì `Grant`.
- `IDFrontEnd.cpp:190-194` chỉ có Welcome/Profile/Hangar/Detail/Settings; không có route nào cho shop/tasks/rewards/events/mail/ranking/notice.

## Lỗi compile hoặc tích hợp khả dĩ nhìn thấy

1. Lane result đã ghi build fail ở `IDUIProfile`, `IDUINotice`, `IDMail` generated types và `IDShop`; chưa có build xanh xác nhận các TU mới.
2. `IDMail.cpp:7` gọi `P->AwardMatch(false,0)`; dù biên dịch được, đây là tích hợp sai API và không cộng `FIDMailMessage::Credits`.
3. `IDShop.cpp:17-20` phụ thuộc enum lane 6 nhưng vẫn dùng save fields riêng; dễ gây lỗi/không nhất quán khi kiểu/field catalog thay đổi.
4. `IDRewards.cpp:8` gán `FIDOffer::Currency` bằng chuỗi (`TEXT("Core")/TEXT("CR")`), trong khi shop dùng `EIDCurrency`; nếu struct được hợp nhất sẽ là lỗi kiểu compile.
5. `IDProgression.cpp:67` và các hàm wallet có thể chạy khi `Data` null nhưng shop/tasks/rewards không đồng bộ lifecycle/save slot; đây là rủi ro runtime hơn compile.
6. `IDUIProfile.cpp:7` vẽ “ring” bằng `WhiteBrush` hình hộp, không phải vòng XP thực; không phải lỗi compile nhưng không đáp ứng UI.
7. `IDEvents.cpp:9` nhận `TAttribute<FDateTime>` nhưng bỏ qua tham số; không lỗi compile, nhưng countdown không hoạt động.
8. Không thấy test tương ứng cho mail/ranking/notice; không thể xác nhận build/test logic các màn này.

Phần local cần hiển thị rõ trong UI: shop có chữ `MUA (local)` (`IDUIShop.cpp:10`) và purchase message `Đã mua (local)` (`IDShop.cpp:19`); các màn tasks/rewards/events/profile/notice/mail/ranking chưa gắn nhãn local/server trong widget hiện tại.
