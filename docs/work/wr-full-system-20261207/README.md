# War Robots — nghiên cứu toàn hệ thống cho IronDawn

Ngày 07-12-2026. Mục tiêu mở rộng của user: bao phủ mọi nhóm chức năng WR trong IronDawn. Đợt này chỉ nghiên cứu và viết bàn giao, không sửa C++/config/asset, không chạy build/test và không gửi chỉ dẫn tới phiên khác.

Đã lập **171 mục**, **10 nhóm**, **30 đầu mục nguồn**. Không phải mọi nguồn đã mở toàn văn: sources.md ghi rõ nguồn mở được, search-only và nguồn tra tiếp. Không tuyên bố đã kiểm kê mọi item hay xác nhận live.

| Nhóm | Số mục |
|---|---|
| Điều khiển và cảm giác robot | 12 |
| Vũ khí và sát thương | 19 |
| Phòng thủ và trạng thái | 23 |
| Build, hỗ trợ và tiến trình trang bị | 22 |
| Mode, deployment và bản đồ | 21 |
| Kinh tế và tài nguyên | 20 |
| Live events và vòng giữ chân | 14 |
| Ranked, social và clan | 16 |
| Trải nghiệm sản phẩm và nội dung | 12 |
| Online và vận hành | 12 |

## Đọc theo mục đích

- mechanics.md: checklist 171 mục, owner, căn cứ và nghiệm thu đề xuất.
- mechanics.json: cùng checklist dạng dữ liệu, trạng thái implementation ban đầu chưa audit.
- sources.md: sổ nguồn và mức xác minh từng trang.
- findings.md: ngoại lệ quan trọng, các quyết định dễ sai và đối chiếu snapshot phiên hiện có.
- delivery-plan.md: mốc hoàn thiện toàn sản phẩm, dependency và trách nhiệm 4 phiên.
- content-manifest-template.json: mẫu kiểm kê từng item/map; chưa điền item giả.
- followup-1.txt đến followup-4.txt: nội dung bổ sung để user gửi cho phiên đang chạy; chưa gửi tự động.

## Tiếp nối đợt trước

Hợp đồng file/READY/build lock trong /home/hiepcao/IronDawn/docs/work/wr-four-sessions-20261207/context.md tiếp tục áp dụng. Tài liệu mới không được tự diễn giải thành quyền sửa file phiên khác. Không sửa prompt hoặc context cũ khi các phiên đang thực hiện.

## Kiểm chứng và phần còn lại

Đã browse và đọc tài liệu văn bản; đọc có chọn lọc handoff và header hiện tại. Không chơi WR, không xem video frame-by-frame, không xác minh drop rate/capture timing/live balance và chưa kiểm kê hết item. Đã kiểm JSON parse, ID duy nhất, nguồn hợp lệ và khớp số dòng Markdown/JSON. Bước tiếp: các phiên đọc supplement, cập nhật coverage theo ID, chốt version/platform/cohort và bổ sung item manifest có nguồn thực.
