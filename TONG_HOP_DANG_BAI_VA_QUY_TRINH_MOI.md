# TỔNG HỢP DẠNG BÀI VÀ QUY TRÌNH MỚI

**Mục tiêu: chính xác, nhanh gọn, tiết kiệm thời gian trong 60 phút.** Bản rút gọn dựa trên 15 chương trình trong các thư mục `bai1_*`, `bai2_*`, `de1_*` và `de2_*`. Học các khung bên dưới rồi thay kiểu dữ liệu, điều kiện và công thức theo đề. Các khung giả định tệp dữ liệu thi đúng định dạng.

## 1. Các nhóm dạng bài

| Câu | Dạng | Bài mẫu nên xem | Công thức cần nhớ |
| --- | --- | --- | --- |
| 1 | Đa thức | [bai1_1](bai1_1/bai1_1.c) | Horner, cộng/trừ hệ số |
| 1 | Ma trận | [bai1_2](bai1_2/bai1_2.c), [bai1_5](bai1_5/bai1_5.c), [de2_cau1](de2_cau1/de2_cau1.c) | `a[i][j]`, tổng/tích, min/max, vị trí |
| 1 | Hình học, bản ghi số | [bai1_3](bai1_3/bai1_3.c), [bai1_4](bai1_4/bai1_4.c), [de1_cau1](de1_cau1/de1_cau1.c) | `struct`, khoảng cách, diện tích, duyệt cặp |
| 2 | Thống kê nhóm, Top K | [bai2_1](bai2_1/bai2_1.c), [bai2_4](bai2_4/bai2_4.c), [de1_cau2](de1_cau2/de1_cau2.c) | Tổng, đếm, trung bình, sắp xếp chỉ số |
| 2 | Lọc, tìm, sắp xếp và ghi tệp | [bai2_2](bai2_2/bai2_2.c), [bai2_3](bai2_3/bai2_3.c), [bai2_5](bai2_5/bai2_5.c), [bai2_6](bai2_6/bai2_6.c), [de2_cau2](de2_cau2/de2_cau2.c) | `strcmp`, điều kiện, min/max, tệp kết quả |

## 2. Quy trình thi 60 phút

| Thời gian | Thực hiện |
| --- | --- |
| 0–5 phút | Đọc cả hai câu. Ghi ra tên tệp, thứ tự đọc, kiểu dữ liệu, điều kiện và kết quả cần in/ghi. |
| 5–25 phút | Làm câu quen nhất trước. Mặc định Câu 1 nếu nhận ra ngay công thức ma trận/đa thức. Nếu Câu 1 khó về hình học còn Câu 2 quen `struct`, làm Câu 2 trước. |
| 25–50 phút | Làm câu còn lại; ưu tiên chương trình chạy được và các ý độc lập. |
| 50–60 phút | Chạy mẫu, kiểm tra tệp kết quả, sửa lỗi, biên dịch riêng từng câu và lưu bài. |

**Thứ tự viết một chương trình:** `#include` → khai báo kiểu dữ liệu → hàm đọc → hàm xử lý theo từng ý → `main` gọi các hàm, in/ghi và `free`. Nếu một ý khó, làm những ý còn lại trước.

## 3. Câu 1 – Đọc số bằng fscanf

### Khung chính: ma trận động

Đây là lối code của `bai1_2` và `bai1_5`: đọc kích thước trong main, truyền `FILE *` vào hàm đọc, truy cập trực tiếp `a[i][j]`. Ví dụ ma trận nguyên (thay `int` bằng `double`, `%d` bằng `%lf` nếu đề cho số thực).

```c
#include <stdio.h>
#include <stdlib.h>

int **docMaTran(FILE *f, int m, int n) {
    int **a = malloc(m * sizeof(int *));
    if (!a) return NULL;
    for (int i = 0; i < m; i++) {
        a[i] = malloc(n * sizeof(int));
        if (!a[i]) {
            for (int k = 0; k < i; k++) free(a[k]);
            free(a);
            return NULL;
        }
        for (int j = 0; j < n; j++)
            fscanf(f, "%d", &a[i][j]);
    }
    return a;
}

int main(void) {
    char ten[256];
    int m, n;
    scanf("%255s", ten);
    FILE *f = fopen(ten, "r");
    if (!f) return 1;
    if (fscanf(f, "%d%d", &m, &n) != 2 || m <= 0 || n <= 0) {
        fclose(f); return 1;
    }
    int **a = docMaTran(f, m, n);
    fclose(f);
    if (!a) return 1;

    /* Goi ham tinh tong, tich, tim min/max theo de. */

    for (int i = 0; i < m; i++) free(a[i]);
    free(a);
    return 0;
}
```

Ma trận vuông đọc một số `n`, đặt `m = n`. Nếu tên tệp cố định, mở trực tiếp tên trong đề. Hàm đọc ở trên giống khung bài cũ, có kiểm tra mở tệp và cấp phát.

### Ma trận – 3 bước xử lý

1. Duyệt hàng `i` và cột `j`, xác định điều kiện.
2. Cập nhật tổng, tích, số đếm hoặc vị trí min/max.
3. In kết quả; chỉ chia khi đếm > 0.

| Yêu cầu | Cách viết |
| --- | --- |
| Tổng/tích/đếm phần tử | `s = 0`, `t = 1`, `d = 0`. Khi đạt điều kiện: `s += a[i][j]`, `t *= a[i][j]`, `d++`. |
| Trung bình có điều kiện | Cộng tổng và đếm đúng tập cần xét, sau đó `(double)s/d`. |
| Min/max có vị trí | Dùng `found = 0`; cập nhật khi `!found` hoặc ô mới tốt hơn ô đã lưu. Lưu `hi, hj`. |
| Tổng/tích từng hàng | Vòng ngoài `i`, đặt lại tổng/tích, vòng trong `j`. So các kết quả sau vòng trong. |
| Tổng/tích/min/max từng cột | Vòng ngoài `j`, vòng trong `i`. Đặt lại tổng/tích/cờ tìm thấy cho mỗi cột. |
| Điều kiện | Chẵn `x%2==0`, lẻ `x%2!=0`, âm `x<0`, dương `x>0`, chia hết 5 `x%5==0`. |
| Đường chéo ma trận vuông | Chính `i==j`, phụ `i+j==n-1`, dưới chéo phụ `i+j>n-1`. |

Ví dụ phần tử chẵn nhỏ nhất (đổi điều kiện hoặc chiều so sánh tùy đề):

```c
int hi = -1, hj = -1;
for (int i = 0; i < m; i++)
    for (int j = 0; j < n; j++)
        if (a[i][j] % 2 == 0 &&
            (hi < 0 || a[i][j] < a[hi][hj])) {
            hi = i; hj = j;
        }
if (hi >= 0)
    printf("%d, hang %d, cot %d\n", a[hi][hj], hi+1, hj+1);
```

### Đa thức – 3 bước

1. Đọc bậc n rồi cấp phát `(n+1)*sizeof(double)`, đọc hệ số từ `a[0]` đến `a[n]`.
2. Tính giá trị bằng Horner: `s=0; for (int i=n; i>=0; i--) s=s*x+a[i];`. Nếu chia hai giá trị, kiểm tra mẫu khác 0.
3. Cộng/trừ hệ số: đặt `k=max(n,m)`, cấp phát `calloc(k+1,sizeof(double))`, duyệt a để cộng, duyệt b để cộng hoặc trừ. Nếu đề hỏi đạo hàm, hệ số tại `i-1` là `i*a[i]`, với i chạy từ 1 đến n.

Đề cho các hệ số đến EOF thì đếm số hệ số đọc được; bậc bằng số hệ số trừ 1. Có thể đọc một lượt để đếm, dùng `rewind(f)`, cấp phát đúng số phần tử rồi đọc lại.

### Dãy điểm, hình chữ nhật, tàu hoặc đội bóng – 3 bước

1. `typedef struct { double x,y; } Diem;`, đọc n rồi `malloc(n*sizeof(Diem))`, đọc từng cặp bằng `fscanf(f,"%lf%lf",&a[i].x,&a[i].y)`. Đổi struct và định dạng nếu là đối tượng khác.
2. Viết hàm công thức đơn giản; duyệt một vòng nếu xét đối tượng, hai vòng `i<j` nếu xét mọi cặp, ba vòng `i<j<k` nếu xét tam giác.
3. Tổng/trung bình/min/max dùng cùng mẫu với ma trận. Nếu cần mọi kết quả đồng hạng, tìm giá trị tốt nhất trước rồi duyệt lại để lọc và in.

| Dạng | Công thức |
| --- | --- |
| Điểm đến Ox / Oy / gốc O | `fabs(y)` / `fabs(x)` / `hypot(x,y)` |
| Hai điểm | `hypot(x1-x2,y1-y2)` |
| Đường gấp khúc | Cộng khoảng cách giữa `a[i-1]` và `a[i]` với i từ 1. |
| Đoạn trong góc II | Hai đầu mút đều có `x<0 && y>0`. |
| Đoạn hoàn toàn ngoài đường tròn tâm O | Dùng hàm `kcOdenDoan` đã có trong [de1_cau1](de1_cau1/de1_cau1.c), so khoảng cách ngắn nhất từ O đến đoạn với R. |
| Tam giác đều | Ba cạnh dương và bằng nhau trong sai số `EPS`; diện tích bằng nửa trị tuyệt đối tích có hướng. |
| Hình chữ nhật | `dai*rong`; thời gian tàu đỗ = giờ đi - giờ đến. |

## 4. Câu 2 – Đọc struct bằng fgets

### Khung chương trình chuẩn

Học một hàm đọc giống `bai2_1` và `bai2_4`. Mỗi bản ghi dưới đây gồm ba dòng: họ tên, điểm, trường. Mỗi dòng số đọc vào bộ đệm rồi dùng `atoi` hoặc `atof`. Khi đổi đề, chủ yếu sửa các trường trong `struct` và thứ tự đọc.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char ht[100]; double sd; char dv[10]; } TS;

void docDong(FILE *f, char *s, int sz) {
    s[0] = 0;
    if (fgets(s, sz, f)) s[strcspn(s, "\r\n")] = 0;
}

TS *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[200];
    docDong(f, b, sizeof b); *n = atoi(b);
    if (*n < 0) { fclose(f); return NULL; }
    TS *a = malloc((*n ? *n : 1) * sizeof(TS));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++) {
        docDong(f, a[i].ht, sizeof a[i].ht);
        docDong(f, b, sizeof b); a[i].sd = atof(b);
        docDong(f, a[i].dv, sizeof a[i].dv);
    }
    fclose(f);
    return a;
}

void inTS(FILE *f, TS t) {
    fprintf(f, "%s %g %s\n", t.ht, t.sd, t.dv);
}

int main(void) {
    int n;
    TS *a = docDS("input.txt", &n);
    if (!a) return 1;
    FILE *out = fopen("output.txt", "w");
    if (!out) { free(a); return 1; }

    for (int i = 0; i < n; i++) {
        inTS(stdout, a[i]);
        inTS(out, a[i]);
    }
    /* Chen cac yeu cau thong ke, loc, sap xep o day. */

    fclose(out);
    free(a);
    return 0;
}
```

**Cách đổi dữ liệu:** tên sách/lớp/CLB đọc bằng `docDong`; số nguyên dùng `atoi(b)`, số thực dùng `atof(b)`, ký tự dùng `b[0]`. Hai trường cùng dòng thì đọc chuỗi rồi `sscanf`. Ngày tháng đọc `sscanf(b,"%d/%d/%d",&ngay,&thang,&nam)`. Nếu không có n ở đầu, có thể đếm số bản ghi hợp lệ bằng một lượt đọc, `rewind`, cấp phát rồi đọc lại.

### Xử lý – 4 mẫu dùng lại

**1. Thống kê nhóm.** Tạo nhóm `const char *dv[]={"A","B","C"};` (hoặc A1, A2, A3). Duyệt từng bản ghi, dùng `strcmp(a[i].dv,dv[k])==0` để cộng `tong[k]` và `dem[k]`; sau đó duyệt nhóm, in tổng/trung bình. So theo đúng tiêu chí đề hỏi. Nhóm rỗng phải bỏ qua khi so trung bình.

**2. Lọc hoặc cực trị theo nhóm.** Duyệt mọi bản ghi, viết điều kiện trước. Ví dụ `strcmp(a[i].dv,ten)==0`. Đếm, cộng tổng hoặc in khi đạt. Nếu cần min/max trong nhóm, dùng cờ `found` như Câu 1; nếu cần tất cả đồng hạng, duyệt lại theo khóa và giá trị tốt nhất.

**3. Sắp xếp và Top K.** Giữ đúng cách hai vòng lặp trong các bài cũ. Đổi nguyên struct khi cần danh sách đã sắp. Dùng mảng chỉ số `idx` nếu cần giữ danh sách gốc.

```c
int *idx = malloc(n * sizeof(int));
for (int i = 0; i < n; i++) idx[i] = i;
int top = n < 3 ? n : 3;
for (int i = 0; i < top; i++)
    for (int j = i + 1; j < n; j++)
        if (a[idx[j]].sd > a[idx[i]].sd) {
            int t = idx[i]; idx[i] = idx[j]; idx[j] = t;
        }
/* In a[idx[i]] voi i = 0 .. top-1. */
free(idx);
```

Muốn Top 5 đổi 3 thành 5. Muốn lấy nhỏ nhất đổi `>` thành `<`. Muốn sắp tất cả, đặt `top=n`. Nếu sắp theo tên/lớp thì dùng `strcmp` và đổi bản ghi hoặc chỉ số theo kết quả so sánh. Nếu đề yêu cầu giữ thứ tự nhập khi bằng khóa, so thêm chỉ số gốc.

**4. Ghi tệp.** Viết một hàm in nhận `FILE *` như `inTS`. Gọi với `stdout` để in màn hình hoặc `out` để ghi. Đề yêu cầu tệp có cấu trúc giống đầu vào thì ghi đúng từng dòng; yêu cầu toàn bộ thì ghi n bản ghi cùng kết quả được hỏi; lọc thì chỉ ghi các bản ghi đạt điều kiện.

## 5. Đổi nhanh công thức theo đề

Bảng này chỉ nhắc các biến thể đề đã gặp để khi ôn có thể ghép ngay với khung trên.

| Đề | Câu 1 | Câu 2 |
| --- | --- | --- |
| 26 | Tích số lẻ, min lẻ | Tổng điểm A/B/C, Top 3 |
| 30 | Tổng chẵn, min chẵn | Trung bình từng trường, trường có **tổng** lớn nhất, Top 3 |
| 32 | Tích từng cột, tìm cột min | Lương trung bình theo phòng, sắp lương tăng |
| 35 | Đường gấp khúc, mọi điểm gần nhất | Lọc cân nặng >60, trung bình chiều cao **toàn bộ** |
| 36 | Trung bình thời gian đỗ, sắp giờ đi | Hộ lẻ, tổng người/tổng phòng, ghi hộ >=4 |
| 38 | Tất cả đội đông nhất, sắp tên đội | Tách A/B/C ra ba tệp, trung bình tuổi gộp A/B |
| 39 | Đọc hai đa thức, tính giá trị và cộng hệ số | 5 cầu tải trọng nhỏ nhất, thống kê trước năm t |
| 42 | Horner, thương và hệ số `2025+P'(x)` | Sắp môn, tìm min điểm toàn danh sách |
| 44 | Xa gốc O, trung bình độ dài cặp trong góc II | Sắp lớp, tìm min điểm trong lớp nhập |

## 6. Quy tắc và mẹo cuối

- **Nhập liệu:** `%d` cho int, `%f` cho float, `%lf` cho double khi đọc; `" %c"` cho ký tự. Dùng fgets cho chuỗi có dấu cách. Nếu vừa `scanf` trên stdin rồi `fgets`, bỏ phần còn lại của dòng trước.
- **Đọc đúng đề:** khi có giá trị ở ngưỡng, “trên” dùng `>`, “ít nhất” dùng `>=`, “trước” dùng `<`. Lọc đúng tập trước khi cộng/đếm hoặc so sánh.
- **Cực trị:** chỉ khởi tạo bằng phần tử hợp lệ. Nếu nhiều kết quả cùng min/max, duyệt lại khi đề hỏi tất cả. Khi in chỉ số hàng/cột, ghi rõ đếm từ 0 hay 1.
- **Số thực:** dùng `<math.h>` và `fabs` với sai số phù hợp cho khoảng cách tính toán. Tránh chia cho 0. Tổng/tích số nguyên lớn dùng `long long`; kiểm tra giới hạn nếu đề có dữ liệu lớn.
- **Kiểm tra:** thử 3–4 bản ghi tính tay. Có thể thử nhóm rỗng, n<3, số âm, 0 và đồng hạng. Mở tệp output sau khi chạy để xem kết quả.
- **Biên dịch:** mỗi câu một `main`, chạy từ thư mục chứa dữ liệu; dùng `gcc -Wall bai1.c -o bai1 -lm`.
- **Ôn trước thi:** viết lại từ trí nhớ hai khung đọc, mẫu cực trị và mẫu Top K. Tập một lần đủ 60 phút theo đề mẫu. 

