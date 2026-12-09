# Đối chiếu sảnh chính: War Robots ↔ IronDawn (bước 1)

Nguồn: ảnh sảnh War Robots user gửi ngày 2026-12-09 (bản tiếng Việt, mùa Giáng sinh), `docs/work/wr-full-system-20261207/mechanics.md`, source IronDawn (`IDFrontEnd.cpp`, `IDProgression.h`, `IDHangarDisplay.cpp`).
Nguyên tắc: giữ **vị trí và chức năng** theo bố cục thể loại; màu, icon, tên gọi và trang trí là của IronDawn (không chép Au/Ag/Pt, icon, art, theme mùa của War Robots).

Trạng thái: ✅ đã có · 🟡 có một phần · ❌ chưa có.
Phạm vi: **L** = làm được local ngay · **S** = cần server/backend thật (tài khoản, thời gian server, thanh toán) — chỉ làm được giao diện + dữ liệu local giả lập rõ ràng là local.

## Thanh trên

| # | Phần tử trong ảnh WR | Chức năng | IronDawn hiện tại | TT | Đề xuất IronDawn | Phạm vi |
|---|---|---|---|---|---|---|
| T1 | Vòng cấp + tên phi công (góc trái) | Cấp tài khoản, vòng tiến độ XP, mở hồ sơ | Ô tròn cấp + tên, chạm để đổi tên; không có vòng XP | 🟡 | Thêm vòng tiến độ XP quanh số cấp; chạm mở màn **Hồ sơ** (tên, cấp, thống kê trận) | L |
| T2 | Tiền tệ 1 (vàng) + nút "+" | Tiền cao cấp, nút nạp/mua | Không | ❌ | Tiền cao cấp riêng tên IronDawn (vd. **Core**); nút "+" mở Cửa hàng | L (ví) / S (nạp thật) |
| T3 | Tiền tệ 2 (bạc) + nút "+" | Tiền phổ thông | **CR (Credits)** duy nhất | 🟡 | Giữ CR là tiền phổ thông; thêm "+" mở cách kiếm CR | L |
| T4 | Tiền tệ 3 (bạch kim) có khóa | Tiền mở theo cấp | Không | ❌ | Tiền thứ ba (vd. **Token**) mở khóa theo cấp, hiện ổ khóa khi chưa mở | L |
| T5 | Bánh răng | Cài đặt | Có | ✅ | Giữ | — |

## Cột trái

| # | Phần tử | Chức năng | IronDawn | TT | Đề xuất | Phạm vi |
|---|---|---|---|---|---|---|
| L1 | Biểu tượng "18+" + cảnh báo "Chơi quá 180 phút…" | Thông báo độ tuổi/thời gian chơi theo quy định phát hành tại Việt Nam | Không | ❌ | Thêm ô phân loại tuổi + cảnh báo thời gian chơi (nội dung theo quy định hiện hành — cần xác minh khi phát hành) | L |
| L2 | Banner ưu đãi/gói có ảnh + đếm ngược ("41d 6h") | Gói/sự kiện nổi bật | Không | ❌ | Banner **Sự kiện** đầu cột trái, có đếm ngược | L (UI) / S (lịch sự kiện) |
| L3 | Ngôi sao + badge số | Nhiệm vụ/vé chiến dịch (operation) theo mùa | Có 1 nhiệm vụ local "3 trận → 300 CR" (ô NHIỆM VỤ) | 🟡 | Màn **Chiến dịch**: thang mốc thưởng theo điểm trận | L |
| L4 | Icon sự kiện + đếm ngược ("1h 30m") | Sự kiện giới hạn thời gian | Không | ❌ | Ô sự kiện thứ hai có đếm ngược | L (UI) / S |
| L5 | Hộp + "22d" + "!" | Hòm phần thưởng/chợ theo tháng | Không | ❌ | **Hòm tiếp tế**: mở bằng điểm trận, reset tháng | L |
| L6 | Xe đẩy + đếm ngược ("3h 30m") | Ưu đãi cửa hàng làm mới theo giờ | Không | ❌ | **Ưu đãi** làm mới định kỳ (giá bằng CR/Core) | L / S (thanh toán) |
| — | (IronDawn riêng) Xưởng, Kho súng | Workshop, kho vũ khí | Có (ô XƯỞNG, KHO SÚNG) | ✅ | Giữ; WR có workshop nhưng không ở cột này trong ảnh → có thể chuyển vào màn Chi tiết/Cửa hàng | — |

## Giữa màn hình

| # | Phần tử | Chức năng | IronDawn | TT | Đề xuất | Phạm vi |
|---|---|---|---|---|---|---|
| C1 | Robot đứng trên bệ, nhiều bệ | Xem hangar, chạm để chọn/mở chi tiết | 5 bệ 3D, chạm chọn/chạm lần 2 mở chi tiết (**user báo chưa chọn được — đang chờ ảnh để debug**) | 🟡 | Sửa lỗi chọn; bố cục 3 bệ chính + cuộn ngang cho slot còn lại nếu cần robot to hơn | L |
| C2 | Huy hiệu cấp + tên robot trên bệ | Nhận diện robot/cấp | Nhãn "01 · SCORPION · Lv 1" | ✅ | Đổi số cấp thành huy hiệu tròn | L |
| C3 | Bệ trống có nút "+" | Ô trống để thêm robot | Không: bay luôn có robot | ❌ | Cho phép bay trống; "+" mở kho robot/cửa hàng | L |
| C4 | Thông báo "Bạn đã có ô trống cho Robot mới" + nút MUA | Gợi ý mua robot cho ô trống | Banner thông báo (gợi ý chạm/feedback) | 🟡 | Banner ngữ cảnh: có ô trống → nút **Mua robot** mở cửa hàng | L |
| C5 | Trang trí theo mùa (cây thông, quà, đèn) | Theme sự kiện | Không | ❌ | **Không chép**; nếu cần theme mùa, làm bộ trang trí riêng IronDawn | L |

## Cột phải

| # | Phần tử | Chức năng | IronDawn | TT | Đề xuất | Phạm vi |
|---|---|---|---|---|---|---|
| R1 | Nút lớn "Đến trận đấu" (góc trên phải) | Vào trận | **RA TRẬN** + chọn chế độ ‹ › | ✅ | Giữ; chọn chế độ có thể chuyển thành bảng chọn khi nhấn giữ | — |
| R2 | Dấu tích + chấm đỏ | Nhiệm vụ hằng ngày | Chỉ 1 nhiệm vụ local | 🟡 | Màn **Nhiệm vụ ngày**: 3–5 nhiệm vụ, reset theo ngày | L (đồng hồ máy) / S (reset UTC chống gian lận) |
| R3 | Cúp + "!" | Giải đấu/xếp hạng | Không | ❌ | **Xếp hạng**: hạng theo điểm cúp local; bảng xếp hạng thật cần server | L / S |
| R4 | Phong bì + chấm đỏ | Hộp thư/thông báo | Không | ❌ | **Hộp thư** local (thư thưởng, thông báo cập nhật) | L / S |
| R5 | Nút "Tiệm" + quà + huy hiệu "%" (góc dưới phải) | Cửa hàng, khuyến mãi | Không (vị trí này đang là CHI TIẾT ROBOT) | ❌ | **Cửa hàng**: robot/súng/gói bằng CR/Core; CHI TIẾT ROBOT dời lên trên nút | L / S (thanh toán) |

## Thành phần chung
| # | Phần tử | IronDawn | TT | Đề xuất |
|---|---|---|---|---|
| X1 | Chấm đỏ / số / "!" báo có việc mới trên icon | Không | ❌ | Hệ thống badge dùng chung cho mọi nút |
| X2 | Đếm ngược trên icon | Không | ❌ | Widget đếm ngược dùng chung |
| X3 | Ngoài ảnh: chuyển nhiều hangar, bạn bè/đội, clan, chat | Không | ❌ | Ngoài phạm vi ảnh; clan/đội/chat cần server (S) — xếp sau |

## Tương tác camera và hiệu ứng sảnh (bổ sung theo yêu cầu 2026-12-09)
Nguồn: ảnh tham khảo (phông nền hành tinh/căn cứ, bệ nâng, vòng sáng, trang trí treo) và quy ước thể loại. Hiệu ứng động của WR ngoài ảnh tĩnh chưa xác minh từng cái; IronDawn làm hiệu ứng tự tạo.

| # | Phần tử | IronDawn | TT | Đề xuất | Phạm vi |
|---|---|---|---|---|---|
| V1 | Kéo để xoay 360° quanh robot | Không (camera cố định) | ❌ | Màn Chi tiết: kéo ngang xoay quanh robot 360°, kéo dọc nghiêng có giới hạn, có quán tính; sảnh: kéo ngang lia nhẹ | L |
| V2 | Chụm 2 ngón / cuộn chuột để zoom | Không | ❌ | Zoom trong giới hạn gần/xa ở màn Chi tiết | L |
| V3 | Camera chuyển mượt giữa tổng quan ↔ robot | Không (nhảy tức thì) | ❌ | Nội suy vị trí/góc ~0.5 s, easing | L |
| V4 | Robot chuyển động nhẹ khi đứng (idle) | Không (tư thế tĩnh) | ❌ | Nhún thở nhẹ thân, súng xoay chậm; robot đang chọn quay nhẹ về camera | L |
| V5 | Bệ nâng / hiệu ứng khi đổi robot | Không | ❌ | Robot hạ xuống – robot mới nâng lên từ bệ, tia quét sáng | L |
| V6 | Vòng sáng / hologram dưới bệ, nhấp nháy khi chọn | Vòng màu tĩnh (cam = chọn) | 🟡 | Vòng phát sáng (emissive) + nhịp sáng chậm, hologram tên robot | L |
| V7 | Phông nền sống động (hành tinh, sao, căn cứ ngoài ô cửa) | Ô cửa nhìn ra trời map Arena | 🟡 | Phông nền riêng IronDawn: bầu trời/hành tinh xoay chậm, mây, đèn căn cứ xa | L |
| V8 | Ánh sáng hangar, dải đèn, bụi hạt lơ lửng | 1 đèn điểm, dải màu tĩnh | 🟡 | Đèn spot theo từng bệ, dải đèn chạy, hạt bụi/tuyết nhẹ (tắt được trên máy yếu) | L |
| V9 | Trang trí theo mùa | Không | ❌ | Bộ trang trí riêng IronDawn bật theo sự kiện (không chép đồ trang trí WR) | L |
| V10 | Âm thanh sảnh: nền hangar, tiếng bấm nút, tiếng bệ nâng | Không | ❌ | Âm thanh tự tạo, theo cài đặt âm lượng | L |
| V11 | Nút/thẻ có hiệu ứng nhấn, panel trượt vào | Đổi màu khi hover/nhấn | 🟡 | Animation scale/trượt ngắn cho nút và màn hình | L |

Lưu ý mobile: hạt, đèn động và bóng phải có mức chất lượng theo Cài đặt; chưa đo FPS trên máy thật.

## Đề xuất thứ tự làm (bước 2)
1. Sửa lỗi chọn robot trên bệ (C1).
1b. Tương tác & hiệu ứng sảnh: xoay 360°/zoom (V1–V2), camera mượt (V3), idle + bệ nâng (V4–V5), vòng sáng/đèn/phông nền/hạt (V6–V8), âm thanh + animation UI (V10–V11).
2. Khung chung: badge (X1), đếm ngược (X2), ví nhiều loại tiền (T2–T4) — các nút sau đều dùng.
3. Cửa hàng (R5) + ô trống/"+" + nút Mua (C3, C4) — vòng mua robot hoàn chỉnh local.
4. Nhiệm vụ ngày (R2), Chiến dịch (L3), Hòm tiếp tế (L5).
5. Hộp thư (R4), Xếp hạng local (R3), Hồ sơ + vòng XP (T1), banner sự kiện/ưu đãi (L2, L4, L6), thông báo độ tuổi (L1).
Phần **S** (thanh toán thật, bảng xếp hạng online, lịch sự kiện server, clan/chat) cần quyết định backend riêng.
