# Tổng hợp các dạng bài ôn tập Kỹ thuật lập trình (C) và quy trình giải

Đề gồm **2 nhóm**:

| Nhóm | Bài | Dạng | Kiến thức chính |
|---|---|---|---|
| 1 | 1-1 | Đa thức từ tệp | Mảng động 1 chiều, Horner, hiệu đa thức |
| 1 | 1-2, 1-5 | Ma trận từ tệp | Mảng động 2 chiều (`double **`), duyệt, thống kê |
| 1 | 1-3 | Dãy điểm từ tệp | `struct` điểm, khoảng cách, tìm cực trị theo cặp |
| 1 | 1-4 | Dãy hình chữ nhật từ tệp | `struct`, trung bình, tìm max |
| 2 | 2-1, 2-4 | Thí sinh theo đơn vị/lớp | Thống kê theo nhóm, top 3, ghi tệp |
| 2 | 2-2, 2-3, 2-6 | Sách | Đếm/tìm kiếm theo khóa, sắp xếp, trung bình có điều kiện |
| 2 | 2-5 | Ô tô vận tải | Đếm theo điều kiện, 3 phần tử nhỏ nhất |

---

## 1. Quy trình chung cho mọi bài

1. **Đọc kỹ đề, gạch chân:** tên tệp (cố định hay nhập từ bàn phím), cấu trúc tệp (mấy dòng/bản ghi), kiểu dữ liệu từng trường, các yêu cầu 1-2-3.
2. **Khai báo kiểu dữ liệu:** bài 1 dùng mảng/ma trận/`struct`; bài 2 luôn dùng `struct` cho một bản ghi.
3. **Hàm đọc tệp (có cấp phát động):** mở tệp → kiểm tra `NULL` → đọc `n` → `malloc` → đọc từng phần tử → `fclose`.
4. **Hàm in** dữ liệu vừa đọc (yêu cầu 1 hầu như luôn có, và giúp kiểm tra đọc đúng).
5. **Mỗi yêu cầu = một hàm riêng**, `main` chỉ gọi hàm và in kết quả.
6. **Giải phóng bộ nhớ** (`free`) cuối chương trình; với ma trận phải `free` từng hàng rồi mới `free` mảng con trỏ.
7. **Tự kiểm tra bằng dữ liệu nhỏ** tính tay: ít nhất một trường hợp thường, một trường hợp biên (rỗng, không có phần tử thỏa mãn, n < 3).
8. **Biên dịch:** `gcc -Wall file.c -o file -lm` (`-lm` khi dùng `fabs`, `hypot`, `sqrt`).

Khung chương trình chuẩn:

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { /* các trường */ } BanGhi;

BanGhi *doc(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;                 // luôn kiểm tra
    fscanf(f, "%d", n);
    BanGhi *a = malloc(*n * sizeof(BanGhi));
    /* đọc n phần tử */
    fclose(f);
    return a;
}
int main(void) {
    int n; BanGhi *a = doc("input.txt", &n);
    if (!a) { printf("Khong mo duoc tep\n"); return 1; }
    /* gọi các hàm yêu cầu */
    free(a);
    return 0;
}
```

---

## 2. Nhóm 1: đọc số liệu bằng `fscanf`

Tệp chỉ gồm số, ngăn cách bằng dấu cách/xuống dòng → dùng `fscanf("%d")`, `fscanf("%lf")`. `fscanf` tự bỏ qua khoảng trắng và xuống dòng nên không cần quan tâm số dấu cách.

### 2.1 Đa thức (Bài 1-1)
- Tệp: dòng 1 `n m`; dòng 2 có **n+1** hệ số; dòng 3 có **m+1** hệ số (bậc n thì có n+1 hệ số, **đừng đọc thiếu 1**).
- Cấp phát: `malloc((n+1)*sizeof(double))`.
- **Giá trị đa thức:** dùng sơ đồ Horner: `s = 0; for i = n..0: s = s*x + a[i]`.
- **Hiệu P − Q:** bậc `k = max(n, m)`, cấp phát `calloc(k+1)` (khởi tạo 0), cộng `a[i]`, trừ `b[i]`.
- **Lưu ý:** kiểm tra `Q(d2) == 0` trước khi chia; khi in đa thức, xử lý dấu (`+`/`-`) và hệ số 0.

### 2.2 Ma trận (Bài 1-2, 1-5)
- Tệp: dòng 1 `m n` (m hàng, n cột), sau đó m dòng mỗi dòng n số.
- Cấp phát: `a = malloc(m*sizeof(double*)); a[i] = malloc(n*sizeof(double))`.
- **Dạng thống kê** (đều là một vòng duyệt kép):
  - Trung bình các phần tử thỏa điều kiện: biến `tong`, biến `dem`; **chia khi `dem > 0`**.
  - Phần tử thỏa điều kiện lớn nhất/nhỏ nhất + vị trí: dùng cờ `found`, lưu `(i, j)`.
  - Tích/tổng từng hàng; hàng có tổng nhỏ nhất: tính tổng từng hàng, giữ chỉ số hàng nhỏ nhất.
  - Đếm số phần tử dương: biến đếm.
- **Lưu ý hay sai:**
  - "Âm lớn nhất" là số âm **gần 0 nhất** (ví dụ −0,5 > −7), khác với "giá trị nhỏ nhất".
  - Đề nói chỉ số hàng/cột: nói rõ tính từ 0 hay từ 1 (nên in cả hai).
  - Khởi tạo max/min bằng phần tử **thỏa điều kiện đầu tiên**, không khởi tạo bằng 0.
  - Tích hàng: khởi tạo `t = 1`, không phải 0.
  - Đề 1-5 viết "tích từng hàng" nhưng hỏi "tổng nhỏ nhất": in cả hai để an toàn.

### 2.3 Dãy điểm (Bài 1-3)
- `struct Diem { double x, y; }`; tệp: `n`, rồi n dòng `x y`.
- Khoảng cách đến trục hoành (Ox): `|y|` → `fabs(y)`. (Đến trục tung Oy là `|x|`.)
- Khoảng cách hai điểm: `sqrt((x1-x2)^2 + (y1-y2)^2)` hoặc `hypot`.
- **Đoạn thẳng dài nhất:** hai vòng lặp `i < j` (mỗi cặp xét một lần), cập nhật `max` + cặp `(bi, bj)`. Độ phức tạp O(n²). Cần `n ≥ 2`.

### 2.4 Hình chữ nhật (Bài 1-4)
- `struct HCN { double dai, rong; }`, tên tệp cố định `chunhat.txt`.
- Diện tích = dài × rộng; trung bình = tổng diện tích / n; tìm max theo diện tích.
- Hình có diện tích lớn nhất có thể có nhiều hình bằng nhau → đề nói "một hình" nên lấy hình đầu tiên là đủ.

---

## 3. Nhóm 2: bản ghi lưu trên nhiều dòng (đọc bằng `fgets`)

Mỗi bản ghi lưu trên **3 hoặc 5 dòng**, họ tên/tên sách **có dấu cách** → **không dùng `fscanf("%s")`** (sẽ cắt tại dấu cách). Dùng `fgets` rồi bỏ ký tự xuống dòng.

```c
void docDong(FILE *f, char *s, int sz) {
    s[0] = 0;
    if (!fgets(s, sz, f)) return;
    s[strcspn(s, "\r\n")] = 0;      // bỏ \n (và \r nếu tệp kiểu Windows)
}
// dòng số:   docDong(f, b, sizeof b); x = atoi(b);  // hoặc atof
```

**Quy tắc:** đọc **cả tệp bằng `fgets` thống nhất**, đọc số cũng đọc thành chuỗi rồi `atoi`/`atof`. Trộn `fscanf` và `fgets` sẽ để lại ký tự `\n` làm lệch dòng.

Thứ tự đọc phải **đúng thứ tự dòng trong đề** (ví dụ 2-1: HT, SD, Đơn vị; 2-3: TenSach, NamXB, Gia; 2-6: MS, TS, TTG, NXB, GIA).

### 3.1 Thống kê theo nhóm (Bài 2-1, 2-4)
- Nhóm cố định (A, B, C hoặc A1, A2, A3) → mảng `tong[3]`, `dem[3]` và mảng tên nhóm; với mỗi thí sinh cộng vào nhóm có tên trùng (`strcmp`).
- Nhóm lớn nhất: duyệt `tong[]` giữ chỉ số lớn nhất.
- **Trung bình = tổng / số thí sinh của nhóm** (chia cho `dem[k]`, chú ý `dem = 0`).
- **Lưu ý đề 2-4:** vừa hỏi "điểm trung bình mỗi lớp" vừa hỏi "lớp nào có tổng điểm lớn nhất" → tính và in cả tổng lẫn trung bình.
- Khi hai nhóm bằng điểm, chương trình chọn nhóm đứng trước (dùng `>` chứ không `>=`); nếu đề yêu cầu in tất cả nhóm cùng max, phải duyệt thêm một lượt.

### 3.2 Top 3 lớn nhất / nhỏ nhất (Bài 2-1, 2-4, 2-5)
- **Cách khuyên dùng:** tạo mảng chỉ số `idx[]`, sắp xếp `idx` theo trường cần so sánh, in 3 phần tử đầu → **không làm thay đổi mảng gốc** (cần mảng gốc để ghi tệp theo thứ tự ban đầu).
- Chú ý `top = n < 3 ? n : 3` để không vượt biên khi `n < 3`.
- Top cao nhất: sắp giảm dần; trọng tải nhỏ nhất (2-5): sắp tăng dần.

### 3.3 Đếm / tìm kiếm theo khóa (Bài 2-2, 2-3, 2-5, 2-6)
- Khóa là chuỗi nhập từ bàn phím → đọc bằng `fgets(stdin)` (có dấu cách) và bỏ `\n`; so sánh bằng `strcmp(...) == 0`, **không dùng `==` với chuỗi**.
- Tìm kiếm: lặp hết mảng, có thể có nhiều kết quả; dùng cờ `found` để báo "không tìm thấy".
- Tìm theo hai tiêu chí (2-6: tên **và** giá): điều kiện `strcmp(ts, ten) == 0 && gia == g`.
- Đếm theo điều kiện kép (2-5): `cty == 'B' && bks % 3 == 0`. Trường `CTy` là **ký tự** (`char`), so sánh với `'B'` (nháy đơn); đọc từ tệp lấy `b[0]`.
- Trung bình có điều kiện (2-3, năm 2011–2013): `nam >= 2011 && nam <= 2013`, chia cho số sách thỏa; kiểm tra `d > 0`.
- Nếu muốn tìm gần đúng theo tên, dùng `strstr`; đề chỉ yêu cầu "theo tên" nên mình so khớp đúng.

### 3.4 Sắp xếp (Bài 2-2 giảm dần theo giá, 2-6 tăng dần theo giá)
- Sắp xếp một **bản sao** (`memcpy`) để mảng gốc không đổi, vì file kết quả vẫn phải ghi `n` bản ghi theo thứ tự ban đầu.
- Hoán vị cả `struct`: `Sach t = s[i]; s[i] = s[j]; s[j] = t;`
- Đổi chiều sắp xếp bằng cách đổi dấu so sánh (`>` ↔ `<`). Có thể dùng `qsort` với hàm so sánh.

### 3.5 Ghi kết quả ra tệp
- `FILE *out = fopen("output.txt", "w");` rồi `fprintf` (tên tệp đúng như đề, **phân biệt hoa/thường**: bài 2-5 là `Output.txt`, bài 2-1 là `ketqua.txt`).
- Đề yêu cầu "bao gồm cả thông tin về n ..." → ghi **toàn bộ n bản ghi**, sau đó mới ghi các kết quả thống kê (không chỉ ghi kết quả).
- Nhớ `fclose(out)` để dữ liệu được ghi xuống đĩa.

---

## 4. Danh sách lỗi thường gặp (checklist trước khi nộp)

- [ ] Quên kiểm tra `fopen` trả về `NULL` (sai đường dẫn / tên tệp).
- [ ] Tệp chạy từ thư mục khác nên không thấy tệp dữ liệu (chạy chương trình **tại thư mục chứa tệp**).
- [ ] Dùng `scanf("%s")` / `fscanf("%s")` đọc chuỗi có dấu cách.
- [ ] Trộn `scanf` và `fgets` trên `stdin`: sau `scanf` còn `\n` nên `fgets` đọc ra dòng rỗng (khi nhập tên rồi mới nhập số, nhập chuỗi bằng `fgets` **trước**, số bằng `scanf` **sau**, như bài 2-6).
- [ ] Đa thức bậc n phải đọc **n+1** hệ số.
- [ ] Chia cho 0 (`Q(d2) = 0`, nhóm không có phần tử, không có phần tử thỏa điều kiện).
- [ ] Số nguyên chia số nguyên: dùng `double`, hoặc ép kiểu `(double)`.
- [ ] Khởi tạo max/min sai (bằng 0 hoặc bằng giá trị bất kỳ không thuộc tập thỏa điều kiện).
- [ ] Truy cập `a[n]` vượt biên (vòng lặp `i <= n` thay vì `i < n`).
- [ ] So sánh chuỗi bằng `==`; so sánh ký tự bằng `"B"` thay vì `'B'`.
- [ ] Sắp xếp trực tiếp mảng gốc rồi mới ghi tệp (làm sai thứ tự ghi).
- [ ] Quên `free`, quên `fclose`.
- [ ] Chỉ số hàng/cột: tính từ 0 hay từ 1 (nên ghi rõ khi in).
- [ ] Không có `-lm` khi dùng hàm toán học → lỗi liên kết.

---

## 5. Mẹo thi/kiểm tra nhanh

- Chuẩn bị sẵn **3 đoạn khung**: (1) đọc ma trận/mảng động bằng `fscanf`, (2) `docDong` + đọc bản ghi bằng `fgets`, (3) sắp xếp chỉ số `idx[]`. Hầu hết bài đều ghép từ 3 khung này.
- Viết dữ liệu mẫu nhỏ (3–6 phần tử), tính tay kết quả rồi so với chương trình.
- Khi đề mơ hồ (ví dụ "tích" hay "tổng"; "trung bình" hay "tổng"), **làm cả hai** và ghi chú rõ trong kết quả.
- Đặt tên hàm rõ nghĩa theo yêu cầu: `docMaTran`, `inMaTran`, `trungBinhAm`, `amLonNhat`, `top3`, ...

---

## 6. Ví dụ lời giải trong thư mục này

| Bài | Thư mục | Kỹ thuật đáng xem |
|---|---|---|
| 1-1 | `bai1_1/` | Horner, hiệu đa thức, in đa thức có dấu |
| 1-2 | `bai1_2/` | trung bình có điều kiện, max âm + vị trí |
| 1-3 | `bai1_3/` | `struct Diem`, cặp điểm xa nhất |
| 1-4 | `bai1_4/` | `struct HCN`, diện tích trung bình/max |
| 1-5 | `bai1_5/` | tích/tổng hàng, đếm phần tử dương |
| 2-1, 2-4 | `bai2_1/`, `bai2_4/` | thống kê theo nhóm, top 3, ghi tệp |
| 2-2, 2-3, 2-6 | `bai2_2/`, `bai2_3/`, `bai2_6/` | tìm kiếm, sắp xếp, trung bình có điều kiện |
| 2-5 | `bai2_5/` | đếm điều kiện kép, 3 ô tô nhỏ nhất |

Chạy toàn bộ: `./chay_tat_ca.sh` (mỗi bài đọc `dau_vao_ban_phim.txt` làm đầu vào bàn phím, ghi `dau_ra_man_hinh.txt`).

---

## 7. Hai đề bổ sung (thư mục `de1_*`, `de2_*`)

| Đề | Thư mục | Dạng | Lưu ý |
|---|---|---|---|
| Đề 1 - Câu 1 | `de1_cau1/` | Dãy điểm: đoạn thẳng ngoài đường tròn + góc phần tư II; tam giác đều lớn nhất | Đoạn nằm ngoài tròn khi **khoảng cách từ O đến đoạn thẳng > R** (không chỉ hai đầu mút ngoài tròn); tam giác đều so sánh số thực bằng sai số `EPS`, không dùng `==` |
| Đề 1 - Câu 2 | `de1_cau2/` | Ô tô: max theo công ty, trung bình theo công ty, k xe lớn nhất ra `out.txt` | "Công ty A" đọc là công ty nhập từ bàn phím (1-4); CT là ký tự `'1'..'4'`, chỉ số mảng `ct - '0'`; nhập k lặp đến khi `1 <= k <= n` |
| Đề 2 - Câu 1 | `de2_cau1/` | Ma trận vuông: dưới đường chéo phụ, max lẻ từng cột | Dưới đường chéo phụ: `i + j > n - 1` (0-indexed); số lẻ kiểm tra `% 2 != 0` (đúng cả số âm) |
| Đề 2 - Câu 2 | `de2_cau2/` | Mặt hàng: hết hạn đúng ngày nhập, ghi tệp giá dưới ngưỡng | Ngày đọc bằng `sscanf("%d/%d/%d")`; tệp dữ liệu tự đặt: n, rồi mỗi mặt hàng 4 dòng |
