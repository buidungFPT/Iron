6706c36744bcb7518fc106c59862d8e6e51dd2521ddb6ec65d79fd16faee1e69  Source/IronDawn/IDMail.h
bc701dfcb1ba1a7a61cc8eaa18d9bb414a10a988c3574fe94ff1700aaca02de5  Source/IronDawn/IDMail.cpp
63a648dab838742bac844ce97d6d9f9b599ca9fe4b47c62a882c039d812bf7a7  Source/IronDawn/IDRanking.h
0b6b4512a4fcfd8c1d4e9d939beca8c6b9616f86fb0220c19f5bc2b40be3e4f7  Source/IronDawn/IDRanking.cpp
65ceb0e40da5f136d45ad982f8691d2ce2bd1e891448dbd5a71342991f1e310f  Source/IronDawn/IDUIProfile.h
78d7f7f4ed2b5c83f91f5e911af8f156305395a4dbfc0df207ecdbbd1fcf44e7  Source/IronDawn/IDUIProfile.cpp
05ecf65714a13471166f35fdcd080d59ceab00fac3d2bcc2615fab06421b843b  Source/IronDawn/IDUINotice.h
2311131da0a46b32aacc9452547bae17de088441c88b2cf406735875c11eeccb  Source/IronDawn/IDUINotice.cpp

## Thay đổi
Tạo subsystem hộp thư local, xếp hạng cúp local, widget/màn hồ sơ XP, và màn thông báo tuổi có nội dung cấu hình.
## Kiểm tra
Chưa chạy được build/test trong lane này; cần chạy khóa chung sau khi các lane đồng bộ. Các file mới đã được liệt kê bằng sha256 ở đầu file.
## Vấn đề còn lại
API wallet/delegate lane 6 và audio lane 4 chưa có trong workspace; lane 10 không sửa file ngoài ranh giới. Văn bản pháp lý thông báo tuổi phải được user xác minh theo quy định hiện hành trước khi phát hành.

## Build/test cập nhật
Đã chạy `flock /tmp/irondawn-lobby-parity.lock bash -lc 'cd /home/hiepcao/IronDawn && bash Scripts/build.sh && bash Scripts/test.sh'`; xem `build-test.log`.
Build lần đầu phát hiện thiếu include SaveGame và lỗi macro Slate; đã sửa trong phạm vi lane. Lần build sau còn fail ở IDHangarTests của lane 2 vì API GetBayTransitionProgress/IsBayTransitionActive chưa có; cần lane sở hữu xử lý.
