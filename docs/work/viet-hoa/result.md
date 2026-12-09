# Kết quả Việt hóa `viet-hoa`

## SHA-256 trước khi sửa

Checksum lịch sử trước đợt đầu không thể xác thực (có giá trị thiếu ký tự); không dùng để đối chiếu. Bảng dưới được sinh trực tiếp bằng `sha256sum` trước vòng sửa hiện tại, gồm cả file không sửa để làm mốc.

```
9da7bbfd4da74d801e90fcd4387dc06f410252b6946e4f564035b9b101dac53a  Source/IronDawn/IDWeaponCatalog.h
b39b3b48c51d6b4feeb5b8f2147c3c7fec0f74ee3bd22fe28723862f48f5ae8b  Source/IronDawn/IDWeaponCatalog.cpp
cf0b0cc2acf8d1f2bcdcf3a1280ed7afcc3e01e25f8dbfdaa2a49aed3ba38ba0  Source/IronDawn/IDLobbyPanels.cpp
1eda7f6db5d7a66a38b82bdf8a70365de0cb657571ce27341ec65525f7e74c58  Source/IronDawn/IDUIShop.cpp
6b059fc9bcbeeb1a904b8d6141d2537864a394a7f46087b133b2e4aaba9072b8  Source/IronDawn/IDUITasks.cpp
c622101e40657b54057b7ec73d281d4f3ae8dfccdd702cc9acea8de487e1ab02  Source/IronDawn/IDUIProfile.cpp
2311131da0a46b32aacc9452547bae17de088441c88b2cf406735875c11eeccb  Source/IronDawn/IDUINotice.cpp
ca0d222e615fd36f618218e61dbe382fe91da45e3af93eedec65e9f311c0c408  Source/IronDawn/IDUICountdown.cpp
9115ba24e304fa1beedb8c9601f5ed2cc51ed616279244c956a3161198b18983  Source/IronDawn/IDUIBadge.cpp
23f8a55530693365b91f75a3d8c2dd0c7dcc0a8bc22555ae2a388c3d3ecb43bf  Source/IronDawn/IDUIButton.cpp
d3dc9b0dcc1e7dcceed7e7caea406f4be5ffb3d76209a54fcb821ec030083e23  Source/IronDawn/IDShop.cpp
8c636774d830b63bd21c9ade3d1247e88b8dd80d5e74fe3a5c7dae5ec2307506  Source/IronDawn/IDTasks.cpp
e1608cf6371208b7198e0b62fe2b6ce3273773e8141411e1454d432760116353  Source/IronDawn/IDEvents.cpp
a852a7e77b39459e562ab23d2be3795db949077d7e04768423ae593e7c1449b9  Source/IronDawn/IDRewards.cpp
bc701dfcb1ba1a7a61cc8eaa18d9bb414a10a988c3574fe94ff1700aaca02de5  Source/IronDawn/IDMail.cpp
0b6b4512a4fcfd8c1d4e9d939beca8c6b9616f86fb0220c19f5bc2b40be3e4f7  Source/IronDawn/IDRanking.cpp
ab3dcc8ee1a8010e16119d0fe8a0abcd889cdd125032e49b1057792f6f892673  Source/IronDawn/IDGameMode.cpp
9a6e7d5e2c32c2b39c6e07e0bd168321355c2ab0d69bdd032143b13575b4b826  Source/IronDawn/IDGameState.cpp
e7b69ed0f2f8028509b4f7c575730bb61b8bcc09951f8642d17e234595334b0c  Source/IronDawn/IDInventoryCatalog.h
0a4bbaa6c8d7ed7aebcffd74537f2e93af2cbcf7900a1f0b8afe716047724e79  Source/IronDawn/IDLocalizationTests.cpp
```

## Thay đổi

- Công bố `IRONDAWN_API FString IDWeaponCatalog::DisplayName(int32 WeaponId)`; sinh 300 tên từ 30 tên gốc tiếng Việt + hậu tố hạng (`Nhẹ`, `Trung`, `Nặng`, `Phụ`, `Chính`) + hậu tố `Cường Kích` nếu có.
- Cửa hàng dùng `DisplayName`, không đổi trường `Name` lưu/logic.
- Đếm ngược dùng dạng viết tắt `n`, `g`, `p`, `s` (ví dụ `2n 3g`, `1g 30p`), hết hạn: `Đã hết hạn`.
- Việt hóa nhãn kho đồ và các chuỗi hiển thị đã rà trong phạm vi; giữ `CR`, `Core`, `Token`, tên robot và khóa dữ liệu ổn định.
- Thêm `Source/IronDawn/IDLocalizationTests.cpp`, test tên không rỗng, không trùng và khác tên ID.

## Nơi hiển thị tên robot

Tên robot xuất hiện ở danh mục cửa hàng trong `IDShop.cpp` (`Aster`, `Brink`, `Cinder`) và được giữ nguyên theo yêu cầu bộ model.

## Kiểm tra

- Đã rà chuỗi bằng `rg` trong toàn bộ file thuộc phạm vi.
- Không chạy build Unreal theo yêu cầu task; vì vậy chưa có kết quả biên dịch runtime.
- Định dạng đếm ngược thống nhất dạng viết tắt tiếng Việt (`n`, `g`, `p`, `s`), tương thích kiểm thử UI hiện hữu.

## Vòng sửa theo phản hồi kiểm thử

- Sửa `Source/IronDawn/IDWeaponCatalog.cpp`: `Kim Hộ Vệ`, hạng `Phụ`/`Chính`, thứ tự tên trước hạng; không đổi `Name` hay ID. Ví dụ: `Thành Lũy Nhẹ`, `Thành Lũy Phụ Cường Kích`.
- Sửa `Source/IronDawn/IDGameMode.cpp`: tên bot `Vệ Binh %02d`.
- Bổ sung `IronDawn.Localization.WeaponVariants` trong `Source/IronDawn/IDLocalizationTests.cpp`: kiểm tra thứ tự ghép, hạng phụ/chính, Kim Hộ Vệ, Cường Kích và từ tiếng Anh trong mọi tên hiển thị.
- Sửa tài liệu này: thống nhất mô tả đếm ngược, thay bảng checksum hỏng bằng mốc trước vòng sửa được sinh trực tiếp; không khẳng định khôi phục được checksum lịch sử.
- Bash của nhân công chạy được. Chưa xác nhận quyền Bash của kiểm thử viên; cần trưởng phòng xác nhận trước khi giao build/test. Không chạy Unreal/build/Automation Test theo lệnh cấm build của task; test C++ mới chưa được chạy.
- Đã đọc log `docs/work/hangar-lobby-parity/lane-10/build-test.log`: lỗi include Slate ở IDUINotice.cpp/IDUIProfile.cpp, chữ ký Slate IDUIProfile.h, ToSharedRef ở IDUIShop.cpp và quyền truy cập UIDShopSave ở IDShop.cpp là lỗi log cũ; vòng sửa chuỗi này không sửa các lỗi đó và không xác nhận chúng đã hết. Không có lỗi catalog/GameMode trong log đó. Các lỗi ngoài phạm vi vẫn cần lane kiểm thử xác minh.
