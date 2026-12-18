# TỔNG HỢP DẠNG BÀI VÀ QUY TRÌNH MỚI

Ôn thi Kỹ thuật lập trình C trong 60 phút. Tài liệu dựa trên **9 đề JPG, 18 câu đã giải** và đối chiếu với [bản tổng hợp trước](TONG_HOP_DANG_BAI_VA_QUY_TRINH.md), kể cả phần hai đề bổ sung ở cuối bản đó.

## 0. Phân loại và quy trình chung cho mọi bài

### 0.1. Các nhóm dạng bài cần thuộc

| Nhóm | Loại bài | Đề trong nhóm JPG | Khung cần học |
| --- | --- | --- | --- |
| Câu 1 | Ma trận số nguyên | 26, 30, 32 (3/9) | `fscanf`, cấp phát ma trận, duyệt ô/cột, tổng/tích, min và vị trí |
| Câu 1 | Hình học dãy điểm | 35, 44 (2/9) | `struct Diem`, công thức khoảng cách, một vòng hoặc duyệt cặp |
| Câu 1 | Đa thức | 39, 42 (2/9) | Mảng hệ số, Horner, cộng, đạo hàm |
| Câu 1 | Bản ghi số hoặc ký tự | 36, 38 (2/9) | `struct`, trung bình/max, sắp xếp, ghi cùng cấu trúc với tệp vào |
| Câu 2 | Thống kê nhóm và xếp hạng | 26, 30, 32 (3/9) | `tong[]`, `dem[]`, max tổng/trung bình, Top K hoặc sắp toàn bộ |
| Câu 2 | Lọc, tìm và ghi tệp | 35, 36, 38, 39 (4/9) | `struct`, đọc tới EOF, điều kiện, trung bình, Top K, một hoặc nhiều tệp lọc |
| Câu 2 | Sắp theo khóa và tìm cực tiểu | 42, 44 (2/9) | Sắp theo môn/lớp, min toàn bộ hoặc min theo nhóm đã chọn |

Các nhóm được phân theo thao tác chính của từng câu. Một bài có thể kết hợp nhiều kỹ thuật.

### 0.2. Quy trình chung khi bắt đầu một câu

1. **Đọc đề và ghi nháp sơ đồ dữ liệu.** Ghi tên tệp vào/ra, dữ liệu có dòng số lượng không, các trường theo thứ tự đọc, công thức hoặc điều kiện của từng ý. Chọn phạm vi cần duyệt (toàn bộ, một hàng/cột, một lớp hay các điểm kề nhau).
2. **Khai báo thư viện và kiểu dữ liệu.** Tệp số đơn giản dùng mảng một chiều/hai chiều. Mỗi bản ghi nhiều trường dùng `typedef struct`. Chọn kiểu đúng với định dạng đọc và phạm vi phép tính.
3. **Viết hàm đọc hoàn chỉnh trước.** Mở tệp, kiểm tra, đọc kích thước hoặc đọc đến EOF, cấp phát, đọc từng phần tử, đóng tệp. Hàm có thể trả danh sách và truyền số lượng qua con trỏ.
4. **Viết main tối thiểu.** Gọi hàm đọc, in thử dữ liệu, giải phóng bộ nhớ. Biên dịch và chạy với 2–3 phần tử để biết chắc dữ liệu đã đọc đúng.
5. **Viết từng hàm xử lý độc lập.** Mỗi yêu cầu tổng/tích, min/max, lọc, sắp xếp hay ghi tệp tương ứng một hàm. Thêm lời gọi vào main, thử kết quả ngay sau mỗi ý.
6. **Hoàn thành xuất kết quả.** Ghi đúng tệp và đúng dạng đề yêu cầu. Khi gặp hai tập dữ liệu khác nhau (toàn bộ danh sách và danh sách lọc/chọn Top K), xác định tập nào dùng cho mỗi phép tính.
7. **Tự kiểm và dọn tài nguyên.** Kiểm tra trường hợp rỗng, đồng hạng, biên điều kiện và mẫu số 0. Đóng tệp, `free` các mảng rồi biên dịch lần cuối.

### 0.3. Khung chương trình chuẩn

Thứ tự viết các hàm nên cố định để có thể ghép nhanh các dạng bài. Ví dụ khung tổng quát gồm `struct`, hàm đọc, hàm xử lý, hàm xuất và `main`. Công thức và tên tệp thay theo đề.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char ten[100];
    double giaTri;
} BanGhi;

/* 1. Doc: tra 1 neu thanh cong, 0 neu that bai. */
int docDanhSach(const char *tenTep, BanGhi **a, int *n);

/* 2. Xu ly tung yeu cau: vi du tinh tong. */
double tinhTong(const BanGhi *a, int n);

/* 3. Xuat ket qua: co the dung stdout hoac tep. */
int inDanhSach(FILE *f, const BanGhi *a, int n);

/* 4. Main dieu phoi chay cac ham. */
int main(void) {
    BanGhi *a = NULL;
    int n = 0;
    if (!docDanhSach("input.txt", &a, &n))
        return EXIT_FAILURE;

    printf("Tong: %g\n", tinhTong(a, n));
    FILE *f = fopen("output.txt", "w");
    if (f == NULL) {
        free(a);
        return EXIT_FAILURE;
    }
    int ok = inDanhSach(f, a, n);
    if (fclose(f) != 0) ok = 0;
    free(a);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
```

Đây là khung khai báo các hàm; cần điền phần thân hàm theo đề. Hai khung hoàn chỉnh có thể biên dịch ngay nằm ở mục 2 (ma trận) và mục 3 (danh sách thí sinh).

### 0.4. Quy tắc đọc, xử lý và xuất tệp

| Quy tắc | Cách áp dụng khi viết C |
| --- | --- |
| Đọc số và ký tự | `%d` cho `int*`, `%f` cho `float*`, `%lf` cho `double*`, `" %c"` cho `char*`. Dấu cách trước `%c` bỏ qua khoảng trắng và xuống dòng. |
| Đọc chuỗi | Dùng `fgets`, bỏ xuống dòng bằng `s[strcspn(s, "\r\n")] = '\0'`. Khi phải đọc cả dòng, dùng bộ đệm đủ dài. |
| Kiểm tra đọc | `fopen` cần kiểm tra NULL. Kiểm tra số trường `fscanf`/ `sscanf` đọc được và kết quả `fgets` trước khi dùng dữ liệu. |
| Có n hoặc không có n | Có n: đọc đúng n bản ghi. Không có n: đọc đến EOF, mỗi lần chỉ thêm bản ghi hoàn chỉnh. Đa thức có bậc n thì có n+1 hệ số. |
| Cấp phát | Dùng `malloc(n * sizeof *a)`; kiểm tra kích thước và con trỏ trước khi dùng. Dùng con trỏ tạm khi `realloc` để còn giải phóng được vùng cũ khi lỗi. |
| Điều kiện | Lẻ dùng `x % 2 != 0`, chẵn dùng `x % 2 == 0`. Chuỗi so bằng `strcmp`, ký tự dùng nháy đơn. “Ít nhất” dùng `>=`, “trên” dùng `>`, “trước” dùng `<`. |
| Khởi tạo và chia | Tổng/đếm từ 0, tích từ 1. Min/max lấy phần tử hợp lệ đầu tiên làm mốc. Chỉ chia khi mẫu khác 0 và dùng phép chia thực. |
| Thứ tự sắp xếp | Sắp tăng dần khi lấy giá trị nhỏ nhất, giảm dần khi lấy giá trị lớn nhất. Hoán đổi nguyên bản ghi. Cần giữ danh sách gốc thì sắp chỉ số hoặc bản sao. |
| Ghi tệp | `fopen(ten, "w")` ghi đè tệp; `fprintf` ghi vào luồng. Nếu đề yêu cầu cùng cấu trúc đầu vào, giữ dòng đếm (nếu có) và thứ tự trường. Kiểm tra lỗi ghi, `fclose` cuối cùng. |
| Tài nguyên | Mỗi tệp mở thành công cần đóng, mỗi mảng cấp phát thành công cần giải phóng. Với ma trận dùng mảng con trỏ từng hàng, giải phóng hàng trước. |

## Tra nhanh trước giờ thi

| Gặp yêu cầu | Nghĩ ngay đến |
| --- | --- |
| Đọc ma trận, tọa độ, hệ số hay giờ đến và giờ đi | `fscanf`. Đọc kích thước trước nếu đề có. Kiểm tra số trường đọc được. |
| Đọc họ tên, tên lớp, CLB hoặc đường dẫn có dấu cách | `fgets`, bỏ `\r\n`, so chuỗi bằng `strcmp(a, b) == 0`. |
| Tổng, tích, trung bình, tỷ lệ | Tổng bắt đầu từ 0, tích từ 1. Chốt tử số, mẫu số và chỉ chia khi mẫu số khác 0. |
| Nhỏ nhất hoặc lớn nhất có điều kiện | Dùng phần tử **đạt điều kiện đầu tiên** làm mốc. Lưu vị trí nếu đề hỏi chỉ số. |
| Thống kê theo trường, phòng hoặc loại | Mỗi nhóm có `tong[k]`, `dem[k]`. Kiểm tra đề xếp hạng nhóm theo **tổng** hay **trung bình**. |
| Top 3, 5 nhỏ nhất, sắp xếp cả danh sách | Top cao nhất dùng giảm dần, Top nhỏ nhất dùng tăng dần. In tối đa `min(K,n)`. |
| Ghi kết quả ra tệp | Chốt tên, thứ tự, dòng đếm, ghi toàn bộ hay chỉ phần lọc. Kiểm tra `fopen`, nhớ `fclose`. |

## 1. Chia 60 phút và chọn câu làm trước

**Mặc định làm Câu 1 trước** nếu sau khi đọc đề bạn đã biết cách đọc tệp và viết được công thức. Trong 9 đề, Câu 1 thường đọc số hoặc cặp giá trị, nên dễ có chương trình chạy sớm. **Làm Câu 2 trước** nếu Câu 1 vướng công thức hình học, cách hiểu đề hoặc định dạng, trong khi bạn đã quen khung `struct` và nhìn ra cách xử lý Câu 2. Hai câu đều 5 điểm. Ưu tiên câu mà bạn có thể làm được nhiều ý và kiểm tra kết quả trong thời gian còn lại.

| Phút | Việc cần làm | Khi bị kẹt |
| --- | --- | --- |
| 0–5 | Đọc cả hai câu, ghi nháp tên tệp vào/ra, thứ tự dòng, phép tính và điều kiện. Chọn câu làm trước. | Nếu một công thức chưa rõ, bắt đầu từ câu có cách đọc và xử lý rõ hơn. |
| 5–24 | Làm câu ưu tiên. Viết kiểu dữ liệu, hàm đọc và `main` tối thiểu. Biên dịch sớm rồi thêm từng ý. | Nếu đến khoảng phút 15 vẫn chưa đọc được mẫu, kiểm tra thư mục chạy, số dòng, định dạng và kết quả hàm đọc. Sau đó chuyển ý hoặc chuyển câu để giữ thời gian. |
| 24–47 | Làm câu còn lại. Ưu tiên kết quả đúng trên màn hình hoặc trong tệp. | Giữ bản chạy được và làm các ý độc lập. Ví dụ vẫn có thể xuất danh sách đã sắp khi phần tìm cực trị còn lỗi. |
| 47–55 | Quay lại ý còn thiếu. Chạy một mẫu tính tay và một ca biên mỗi câu. Mở tệp ra để xem nội dung. | Sửa đầu tiên các lỗi làm sai kết quả như đảo chiều sắp, sai mẫu số hoặc sai tập cần lọc. |
| 55–60 | Biên dịch riêng từng tệp C, chạy lại mẫu, kiểm tra tên tệp nộp và lưu đúng chỗ. | Chỉ chỉnh lỗi có thể chạy lại để xác minh trong thời gian còn lại. |

**Cách chọn theo đề.** Với 26, 30 và 32, ưu tiên Câu 1 nếu đã quen duyệt ma trận. Với 35 và 44, ghi ngay công thức khoảng cách và cách chọn cặp. Nếu còn phân vân ở đó, chuyển sang Câu 2. Với 36 và 38, Câu 1 cũng là mảng `struct`, có thể làm trước nếu quen đọc cặp bằng `fscanf` và sắp xếp chèn.

## 2. Khung Câu 1

1. **Chốt kiểu và cấu trúc tệp.** Tệp số dùng `fscanf`. Nếu phải nhập tên tệp, đọc cả dòng từ bàn phím rồi bỏ ký tự xuống dòng. Ma trận có `m n`. Dãy điểm, tàu và đội bóng có số bản ghi ở đầu tệp. Hệ số đa thức có thể đi sau bậc hoặc kéo dài đến hết tệp.
2. **Đọc thành công trước.** Kiểm tra mở tệp, kích thước, cấp phát và từng lượt đọc. Ma trận có thể lưu liên tục bằng `a[(size_t)i * n + j]` hoặc dùng mảng hai chiều quen thuộc.
3. **Tách các ý theo hàm.** Tính tổng/tích, tìm cực trị, duyệt cặp và sắp xếp có thể kiểm tra riêng. Khi cần một kết quả, dùng so sánh nghiêm `<` hoặc `>` để giữ phần tử đầu tiên nếu hòa.
4. **In đúng đại lượng.** Ghi rõ hàng/cột đếm từ 0 hay 1. Nếu tệp ra phải giống tệp vào, giữ dòng đếm và thứ tự trường. Xử lý dãy rỗng và kiểm tra mẫu số trước khi chia.

| Dạng và đề | Các bước xử lý | Ca kiểm nhanh |
| --- | --- | --- |
| **Ma trận nguyên · 26, 30** | Duyệt từng ô. 26 lọc lẻ bằng `x % 2 != 0`, tính tích và tìm số lẻ nhỏ nhất. 30 lọc chẵn bằng `x % 2 == 0`, tính tổng và tìm số chẵn nhỏ nhất. Lưu cả giá trị, hàng, cột. | 26 có tích `105`, min `-5` ở (1, 4). 30 có tổng `6`, min `-8` ở (1, 3). Thử thêm ma trận không có phần tử thỏa. |
| **Tích từng cột · 32** | Vòng ngoài theo cột `j`, đặt lại `tich = 1`, vòng trong theo hàng `i`. So các tích đã tính xong. Cột có số 0 cho tích 0. Dùng `long long` và chú ý giới hạn. | Các tích mẫu là `-30, 0, -24, 8`, cột 1 nhỏ nhất. Thử ma trận chữ nhật để bắt lỗi đảo hàng/cột. |
| **Đường gấp khúc và điểm gần nhất · 35** | Cộng độ dài các đoạn kề nhau từ cuối dãy về đầu. Sau khi nhập A, tìm khoảng cách nhỏ nhất rồi duyệt lại để ghi **mọi** điểm đồng hạng, có xét sai số khi so sánh khoảng cách thực. | Mẫu có đường gấp khúc dài `10`. Với A = `(1.5, 0)` có hai điểm gần nhất. Một điểm thì đường gấp khúc dài 0. |
| **Xa gốc và các đoạn trong góc phần tư II · 44** | Lời giải hiểu “gốc trục hoành” là `O(0,0)`. Dùng `hypot(x,y)` để tìm điểm xa nhất. Xét từng cặp `i < j` có cả hai đầu mút thỏa `x < 0 && y > 0`, cộng độ dài rồi chia cho số cặp. | Mẫu có điểm xa nhất `(6, 8)`, cách gốc `10`. Ba đoạn dài `3, 4, 5`, trung bình `4`. Các điểm trên trục không thuộc góc phần tư mở. |
| **Lịch tàu · 36** | Đọc giờ đến và đi, cộng `gioDi - gioDen` rồi chia thực cho số tàu. Sắp tăng theo giờ đi và ghi `NhaGa.txt` cùng cấu trúc với `Ga.txt`. Các mốc giờ được hiểu trên cùng một trục thời gian. | Mẫu cho `2,25` giờ. Thử hai tàu trùng giờ đi. |
| **Đội bóng · 38** | Tìm số thành viên lớn nhất, duyệt lại để in mọi đội cùng đạt. Sắp theo tên đội và ghi `DoiBong.txt` theo dạng `n` rồi từng cặp tên đội, số người. | A và B cùng `15` thành viên, thứ tự tệp ra là A, B, C, Z. |
| **Hai đa thức · 39** | Mỗi tệp có bậc rồi hệ số. Bậc `n` có `n+1` hệ số. Dùng Horner cho từng đa thức để tính `P(d1) + Q(d2)`. Cộng hai dãy hệ số, coi phần ngoài bậc là 0. | Với `d1=2, d2=1`, kết quả là `34`, hệ số tổng là `0 6 2 3`. |
| **Thương đa thức và đạo hàm · 42** | Lời giải đọc hệ số đến hết tệp, từ bậc thấp đến cao. Dùng Horner tính `P(d1)/P(d2)` khi mẫu khác 0. Làm theo công thức `2025 + P'(x)` in trong đề. Hệ số của `x^(i-1)` là `i*a[i]`, cộng 2025 vào hệ số hằng. | Mẫu `1 2 0 3` với `d1=2, d2=1` cho `29/6`, hệ số `2027 0 9`. Đa thức hằng cho kết quả `2025` ở ý đạo hàm cộng hằng. |

**Ba công thức khoảng cách.** Đến Ox dùng `fabs(y)`, đến gốc O dùng `hypot(x,y)`, giữa hai điểm dùng `hypot(x1-x2,y1-y2)`. Đường gấp khúc dùng **cặp kề nhau**. Khi đề nói mọi đoạn nối hai điểm, duyệt **mọi cặp `i < j`**. Hàm toán trong C cần `<math.h>`.

### Khung chương trình chuẩn cho Câu 1 (mảng/ma trận)

Mẫu sau đọc ma trận nguyên từ tệp nhập ở bàn phím, tìm phần tử chẵn nhỏ nhất và in vị trí. Có thể biên dịch độc lập rồi thêm hàm tổng, tích, trung bình hoặc tìm cực trị theo đề. Với dãy một chiều hay `struct`, giữ thứ tự gọi hàm và thay hàm đọc cùng kiểu dữ liệu.

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

int *docMaTran(const char *ten, int *m, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    if (fscanf(f, "%d %d", m, n) != 2 || *m <= 0 || *n <= 0 ||
        (size_t)*m > SIZE_MAX / sizeof(int) / (size_t)*n) {
        fclose(f);
        return NULL;
    }

    size_t soPT = (size_t)*m * *n;
    int *a = malloc(soPT * sizeof *a);
    if (!a) {
        fclose(f);
        return NULL;
    }
    for (size_t k = 0; k < soPT; ++k) {
        if (fscanf(f, "%d", &a[k]) != 1) {
            fclose(f);
            free(a);
            return NULL;
        }
    }
    fclose(f);
    return a;
}

int timMinChan(const int *a, int m, int n, int *hi, int *hj) {
    *hi = *hj = -1;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) {
            int x = a[(size_t)i * n + j];
            if (x % 2 == 0 &&
                (*hi < 0 || x < a[(size_t)*hi * n + *hj])) {
                *hi = i;
                *hj = j;
            }
        }
    return *hi >= 0;
}

int main(void) {
    char ten[256];
    printf("Nhap ten tep: ");
    if (!fgets(ten, sizeof ten, stdin) ||
        (!strchr(ten, '\n') && !feof(stdin))) return 1;
    ten[strcspn(ten, "\r\n")] = '\0';

    int m, n, i, j;
    int *a = docMaTran(ten, &m, &n);
    if (!a) {
        puts("Khong doc duoc ma tran");
        return 1;
    }
    /* Them cac ham tinh tong, tich hoac thong ke tai day. */
    if (timMinChan(a, m, n, &i, &j))
        printf("Min chan: %d, hang %d, cot %d\n",
               a[(size_t)i * n + j], i+1, j+1);
    else
        puts("Khong co phan tu chan");
    free(a);
    return 0;
}
```

**Các phần thay theo đề Câu 1**

| Nhóm | Thay đổi từ khung trên |
| --- | --- |
| Ma trận 26, 30, 32 | Giữ hàm đọc. Thay hoặc thêm hàm xử lý theo điều kiện và chỉ số cần tìm. |
| Điểm 35, 44 | Dùng `Diem *`, chỉ đọc n rồi n cặp tọa độ. Hàm xử lý nhận n, có thể trả khoảng cách và chỉ số. |
| Đa thức 39, 42 | Dùng `double *`, đọc bậc hoặc hệ số đến EOF. Gọi hàm Horner, cộng hệ số hoặc đạo hàm. |
| Tàu 36, đội bóng 38 | Dùng `Tau *` hoặc `DoiBong *`, đọc n bản ghi hai trường. Thêm sắp xếp và hàm ghi tệp. |

### 2.1. Ma trận số nguyên: tổng, tích, min chẵn/lẻ (đề 26 và 30)

**Định dạng:** tên tệp nhập từ bàn phím, dòng đầu `m n`, tiếp theo `m*n` số nguyên.

**Bước 1 – Viết hàm đọc ma trận.** Thêm `<stdio.h>`, `<stdlib.h>`. Đọc tên tệp, mở bằng `fopen(ten, "r")`. Hàm đọc có thể nhận `int *m, int *n` để trả kích thước cho `main`. Kiểm tra tệp và kích thước dương, cấp phát một mảng liên tục:

```c
int *a = malloc((size_t)m * n * sizeof *a);
/* Kiem tra a != NULL truoc khi doc. */
for (int i = 0; i < m; ++i)
    for (int j = 0; j < n; ++j)
        fscanf(f, "%d", &a[(size_t)i * n + j]);
```

Trong hàm thực tế, kiểm tra từng lần `fscanf` trả về 1. Nếu đọc lỗi, đóng tệp, giải phóng mảng và báo lỗi. Trong `main` truyền `&m, &n`; trong hàm đọc dùng `*m, *n` hoặc kích thước cục bộ đã đọc được.

**Bước 2 – Chọn biến tích lũy theo đề.** Đề 26 dùng `long long tich = 1` và nhân khi `x % 2 != 0`. Đề 30 dùng `long long tong = 0` và cộng khi `x % 2 == 0`. Cả hai đều duyệt hết ma trận bằng hai vòng lặp. Với phép nhân lớn, dùng kiểm tra tràn như hàm `tichPhanTuLe` trong lời giải đầy đủ.

**Bước 3 – Viết hàm tìm cực tiểu có điều kiện.** Khởi tạo chỉ số hàng và cột tìm được là `-1`. Duyệt từng ô, bỏ qua các ô không đúng tính chẵn/lẻ. Khi tìm thấy ô hợp lệ đầu tiên hoặc giá trị nhỏ hơn mốc đang giữ, cập nhật cả hai chỉ số. Ví dụ cho đề 30:

```c
int hi = -1, hj = -1;
for (int i = 0; i < m; ++i)
    for (int j = 0; j < n; ++j) {
        int x = a[(size_t)i * n + j];
        if (x % 2 == 0 &&
            (hi < 0 || x < a[(size_t)hi * n + hj])) {
            hi = i;
            hj = j;
        }
    }
```

**Bước 4 – Ghép trong main.** Gọi hàm đọc → hàm tính tổng/tích → hàm tìm min → in → `free(a)`. Nếu `hi < 0` thì báo không có phần tử phù hợp. Với đề 26, nếu không có số lẻ, báo điều đó; với đề 30, tổng rỗng bằng 0. In `hi+1, hj+1` nếu đánh số hàng/cột từ 1. Nếu cần trả hai chỉ số từ hàm, truyền `&hi, &hj`.

**Bước 5 – Thử nhanh.** Ma trận `[-3, 0; 2, -4]` cho tích lẻ `-3`, min lẻ `-3`; tổng chẵn `-2`, min chẵn `-4` tại hàng 2 cột 2. Thử thêm ma trận toàn số lẻ cho đề 30.

### 2.2. Tích từng cột và cột có tích nhỏ nhất (đề 32)

1. **Đọc ma trận** bằng khung 2.1, giữ `m` là hàng, `n` là cột.
2. **Viết hàm tính tích một cột** nhận `a, m, n, j`. Duyệt theo hàng `i`, lấy `a[i*n+j]`; tích bắt đầu từ 1. Nếu cột có số 0, kết quả là 0. Kiểm tra tràn trước khi nhân nếu giá trị lớn (tham khảo `tichCot` trong lời giải 32).
3. **Duyệt các cột** từ 0 đến `n-1`. Mỗi vòng tính và in tích của cột hiện tại. Khởi tạo mốc bằng tích cột đầu tiên; cập nhật khi tích mới nhỏ hơn. Có thể ghép in và tìm cột min trong một hàm.
4. **In cột tìm được** và giá trị tích. Nếu nhiều cột bằng nhau, lấy cột đầu tiên, hoặc in tất cả nếu được yêu cầu. Nếu có tích vượt kiểu lưu trữ, báo giới hạn để tránh kết luận sai.
5. **Kiểm tra** ma trận 2 hàng, 3 cột `[2, -3, 0; 4, 1, 5]`: tích từng cột lần lượt `8, -3, 0`, cột 2 nhỏ nhất. Không khởi tạo tích bên ngoài vòng cột.

### 2.3. Dãy điểm và đường gấp khúc (đề 35)

1. **Khai báo** `typedef struct { double x, y; } Diem;`. Mở `Diem.txt`, đọc `n`, cấp phát `n * sizeof(Diem)`, đọc từng cặp bằng `fscanf(f, "%lf %lf", &a[i].x, &a[i].y)`. Kiểm tra lại tệp và in danh sách.
2. **Viết hàm khoảng cách** `double khoangCach(Diem p, Diem q)` trả `hypot(p.x-q.x, p.y-q.y)`. Cần `<math.h>`.
3. **Viết hàm độ dài đường gấp khúc.** Đặt `tong = 0`. Duyệt `i = n-1` đến 1, cộng khoảng cách giữa `a[i]` và `a[i-1]`. Một dãy n điểm có n-1 đoạn kề nhau.
4. **Nhập điểm A** từ bàn phím. Nếu có điểm, tìm khoảng cách nhỏ nhất bằng cách lấy khoảng cách từ điểm đầu tiên làm mốc, duyệt các điểm còn lại và cập nhật min.
5. **Duyệt lại để ghi DiemGan.txt.** Mở tệp ghi. Tính khoảng cách cho từng điểm rồi ghi tất cả điểm có khoảng cách bằng min trong sai số phù hợp. Ví dụ so `d == min || fabs(d-min) <= 8*DBL_EPSILON*min`, cần `<float.h>` và giả định khoảng cách hữu hạn. Đóng tệp, giải phóng mảng.
6. **Kiểm tra** ba điểm `(0,0), (2,0), (2,3)` có đường gấp khúc dài 5. Nếu nhập `A=(1,0)`, phải ghi cả hai điểm đầu. Khi một điểm, độ dài là 0.

### 2.4. Xa gốc O và trung bình đoạn trong góc phần tư II (đề 44)

1. **Dùng lại kiểu Diem và hàm đọc ở 2.3.** Khác đề 35, tên tệp nhập từ bàn phím. Đọc tên trước khi mở tệp. Hàm đọc trả danh sách và số điểm.
2. **Tìm một điểm xa gốc O nhất** theo cách hiểu của lời giải. Với mỗi điểm, tính `hypot(a[i].x,a[i].y)`. Lấy điểm đầu làm mốc khi n > 0. Cập nhật chỉ số khi khoảng cách mới lớn hơn, in tọa độ và khoảng cách.
3. **Viết hàm kiểm tra góc II** trả `p.x < 0 && p.y > 0`. Cả hai đầu mút phải đạt điều kiện để toàn đoạn nằm trong góc II.
4. **Tính trung bình theo mọi cặp.** Đặt `double tong = 0` và biến đếm cặp đủ lớn. Duyệt tất cả cặp bằng hai vòng, loại điểm không thuộc góc II. Cộng khoảng cách và tăng đếm khi cả hai đạt. Ví dụ:

```c
double tong = 0;
long long dem = 0;
for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j)
        if (a[i].x < 0 && a[i].y > 0 &&
            a[j].x < 0 && a[j].y > 0) {
            tong += hypot(a[i].x-a[j].x, a[i].y-a[j].y);
            ++dem;
        }
if (dem > 0) printf("%g\n", tong / dem);
else puts("Khong co doan trong goc II");
```

**Bước 5 – Ghép và thử.** Gọi đọc, tìm xa nhất, trung bình đoạn và giải phóng. Dùng `(-1,1), (-4,1), (-1,5), (6,8)`: điểm xa nhất là `(6,8)`, trung bình ba đoạn trong góc II là 4. Thử một điểm trên trục và dãy chỉ có một điểm thuộc góc II.

### 2.5. Hai trường số/ký tự, trung bình hoặc cực trị rồi sắp xếp (đề 36 và 38)

1. **Khai báo bản ghi.** Với tàu: `typedef struct { int gioDen, gioDi; } Tau;`. Với đội bóng: `typedef struct { char ten; int soThanhVien; } DoiBong;`.
2. **Đọc tệp.** Mở `Ga.txt` hoặc `Bong.txt`, đọc n, cấp phát n bản ghi. Tàu đọc `"%d %d"`, đội bóng đọc `" %c %d"` (dấu cách trước `%c` bỏ qua xuống dòng). Đóng tệp và in danh sách vừa đọc.
3. **Làm ý tính toán.** Đề 36 cộng từng thời gian đỗ `gioDi-gioDen` vào biến `double tong`, sau đó chia `n` (n dương). Đề 38 tìm số thành viên lớn nhất bằng một lượt, duyệt lại để in tất cả đội có số thành viên đó.
4. **Sắp xếp chèn tăng dần.** Duyệt từ bản ghi thứ hai; lưu bản ghi hiện tại, dịch các bản ghi đứng trước có khóa lớn hơn sang phải, đặt lại vào vị trí trống. Ví dụ cho tàu:

```c
for (int i = 1; i < n; ++i) {
    Tau tmp = a[i];
    int j = i;
    while (j > 0 && a[j-1].gioDi > tmp.gioDi) {
        a[j] = a[j-1];
        --j;
    }
    a[j] = tmp;
}
```

Đề 38 dùng kiểu `DoiBong` và thay khóa `gioDi` bằng `ten`. Cả hai đều dịch cả bản ghi để các trường vẫn đi cùng nhau.

**Bước 5 – Xuất và kiểm tra.** Mở `NhaGa.txt` hoặc `DoiBong.txt`, ghi số lượng n ở dòng đầu rồi ghi từng cặp. Đóng tệp và giải phóng. Thử hai khóa bằng nhau. Với đội bóng, thử hai đội đồng hạng đông nhất. Với tàu, thử giờ đến bằng giờ đi để kiểm tra thời gian đỗ 0.

### 2.6. Đa thức: tính giá trị, cộng hai đa thức (đề 39)

1. **Đọc hai tệp độc lập.** `dathuc_P.txt` và `dathuc_Q.txt` đều có bậc ở đầu. Viết một hàm đọc nhận tên tệp, trả con trỏ hệ số và bậc qua `int *bac`. Bậc `n` cần `n+1` phần tử.
2. **Viết một hàm Horner để dùng cho cả P và Q.** Hệ số `a[i]` ứng với `x^i`. Nhập hai số thực `d1, d2`; gọi hai lần và cộng giá trị trả về.

```c
double giaTri(const double *a, int n, double x) {
    double s = 0;
    for (int i = n; i >= 0; --i)
        s = s*x + a[i];
    return s;
}
```

**Bước 3 – Cộng hệ số.** Dùng `k = n > m ? n : m`. Cấp phát `k+1` hệ số bằng `calloc` để khởi tạo 0. Kiểm tra cấp phát rồi cộng a và b theo bậc của mỗi đa thức:

```c
for (int i = 0; i <= n; ++i) c[i] += a[i];
for (int i = 0; i <= m; ++i) c[i] += b[i];
while (k > 0 && c[k] == 0) --k;
```

**Bước 4 – In và dọn.** In hệ số kết quả từ `0` đến `k`, giải phóng ba mảng. Nếu đề yêu cầu giữ đủ hệ số đến bậc ban đầu lớn nhất thì bỏ bước rút gọn cuối. Với hiệu hai đa thức, thay dòng cộng b bằng trừ b.

**Bước 5 – Thử.** P có hệ số `1 2` và Q có hệ số `3 4 5`. Tổng phải là `4 6 5`. Nếu Q = -P, kết quả thu gọn là đa thức 0.

### 2.7. Đa thức: thương và đạo hàm (đề 42)

1. **Đọc tên tệp**, sau đó đọc hệ số thực đến EOF theo cách hiểu đề 42. Dùng mảng động và biến đếm số hệ số. Khi chưa rõ bậc, tăng dung lượng bằng `realloc` mỗi lần mảng đầy. Chỉ tăng số lượng nếu đọc thành công. Nếu có K hệ số, bậc tương ứng là K-1.
2. **Tính P(d1), P(d2)** bằng hàm Horner ở 2.6 với cùng mảng và bậc. Nếu `P(d2) == 0`, báo không tính được thương và vẫn làm ý đạo hàm.
3. **Tính hệ số đạo hàm.** Với mỗi `i` từ 1 đến bậc n, hệ số mới ở vị trí `i-1` bằng `i*a[i]`. Có thể in trực tiếp sau khi cộng hằng số 2025.

```c
/* n la bac cua P, a co n+1 he so. */
printf("He so hang so: %g", 2025.0 + (n >= 1 ? a[1] : 0));
for (int i = 2; i <= n; ++i)
    printf(" %g", i*a[i]);
putchar('\n');
```

**Bước 4 – Kiểm tra rồi giải phóng.** Với P = `1+2x+3x^3`, đạo hàm là `2+9x^2`, nên hệ số cần in là `2027 0 9`. Nếu P là hằng thì in 2025. Thử `P=x, d2=0` để kiểm tra vẫn in đạo hàm khi không chia được.

## 3. Khung Câu 2

1. **Vẽ một bản ghi lên nháp.** Ghi thứ tự dòng, kiểu chuỗi/số/ký tự, có dòng đếm hay đọc đến EOF. Ví dụ `'A'` là ký tự còn `"A1"` là chuỗi. Thử đọc đúng một bản ghi rồi mới chạy cả danh sách.
2. **Viết `struct` và hàm đọc.** Dùng `fgets` cho dòng có khoảng trắng. Đọc dòng số vào bộ đệm rồi phân tích bằng `sscanf`, `strtol` hoặc `strtod`. Có `n` thì đọc đúng `n` bản ghi. Đọc đến EOF thì chỉ thêm sau khi đã nhận đủ trường.
3. **Ghép thao tác đúng yêu cầu.** Lọc bằng một điều kiện rõ ràng. Gom nhóm bằng `tong[]` và `dem[]`. Lấy Top K có thể sắp xếp rồi lấy K phần tử đầu, hoặc giữ K chỉ số để giữ thứ tự gốc. Khi sắp danh sách, dịch hoặc đổi chỗ nguyên bản ghi.
4. **Chốt nơi xuất.** Nếu đề bảo lưu toàn bộ thì ghi đủ mọi bản ghi và kết quả được hỏi. Nếu đề bảo xuất nhóm đạt thì chỉ ghi nhóm đó. Một hàm nhận `FILE *` có thể in cùng báo cáo ra `stdout` và ra tệp.

| Dạng và đề | Cách ghép nhanh | Bẫy cần nhớ |
| --- | --- | --- |
| **Olympic · 26, 30** | Đọc `n`, sau đó họ tên, điểm, trường. Gom theo A/B/C (26) hoặc A1/A2/A3 (30). Tìm trường có tổng cao nhất, lấy Top 3 điểm và ghi báo cáo kèm toàn bộ danh sách. | 26 hỏi tổng mỗi trường. 30 hỏi trung bình mỗi trường nhưng vẫn xếp trường theo **tổng**. Mẫu 30 có A1 cao nhất về tổng `225`, A2 cao nhất về trung bình `97`. |
| **Lương theo phòng · 32** | Gom tổng lương và số người, tính trung bình rồi so các phòng. Sắp toàn bộ nhân viên theo lương tăng dần và ghi báo cáo. | Lời giải đặt ba dòng là mã, họ tên, lương kèm mã phòng vì đề liệt kê bốn trường trên ba dòng. Phòng rỗng không có trung bình để so. |
| **Bóng chuyền · 35** | In từng người, xuất người có `canNang > 60` vào `Bongchuyen.out`. Tính trung bình chiều cao của **toàn bộ** danh sách. | Người đúng 60 kg không vào tệp lọc. Mẫu có hai người đạt lọc và chiều cao trung bình cả danh sách `1,75 m`. |
| **Hộ dân · 36** | In hộ có số thành viên lẻ. Cộng tổng số người và tổng số phòng toàn bộ dữ liệu rồi chia hai tổng. Ghi hộ có `soThanhVien >= 4` vào `DongNguoi.txt`. | Hộ đúng 4 người được ghi. Mẫu `14/8 = 1,75` người/phòng. Kiểm tra tổng phòng bằng 0. |
| **Tách ba tệp bệnh nhân · 38** | Ghi riêng ba nhóm vào `BenhA.txt`, `BenhB.txt`, `BenhC.txt`. Cộng tuổi và đếm chung các bản ghi loại A hoặc B. | Dùng điều kiện OR. Mẫu cho tuổi trung bình `37,5`. Khi không có A/B, báo không tính được. |
| **Cầu · 39** | Chọn tối đa 5 cầu có tải trọng nhỏ nhất trong toàn bộ danh sách và ghi `cau2.txt`. Nhập năm `t`, liệt kê và đếm cầu có `namXayDung < t`. | Cầu xây đúng năm `t` không thuộc thống kê. Mốc năm chỉ áp dụng cho ý thống kê. |
| **Vận động viên theo môn · 42** | Sắp môn A → B → C, tìm điểm thấp nhất toàn danh sách và ghi danh sách đã sắp ra `output.txt`. | Môn là khóa sắp, điểm là khóa tìm min. Mẫu có hai người cùng `62` điểm thấp nhất. |
| **Học sinh theo lớp · 44** | Sắp theo tên lớp. Nhập lớp, lọc đúng lớp rồi tìm điểm thấp nhất. Ghi toàn bộ danh sách đã sắp ra `output.txt`. | Mẫu lớp `11A2` có hai học sinh đồng min `6,5`. Mẫu còn có học sinh điểm thấp hơn ở lớp khác để thử bộ lọc. |

Các lời giải 35, 36, 38 và 39 chọn đọc tệp bản ghi **đến hết tệp**, mỗi bản ghi ba dòng, vì các đề này không nêu dòng đếm. Khi gặp đề khác, chốt lại cách đọc từ đề và dữ liệu mẫu.

### Khung chương trình chuẩn cho Câu 2 (danh sách struct)

Mẫu hoàn chỉnh đọc n thí sinh, in danh sách và tính tổng/trung bình theo trường A, B, C. Mỗi thí sinh có ba dòng họ tên, điểm và trường. Kết quả được in ra màn hình và `output.txt`. Khung Top 3 ở mục 3.2 có thể ghép vào hàm xuất để hoàn thiện đề Olympic.

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

typedef struct {
    char hoTen[100];
    double diem;
    char truong;
} ThiSinh;

int docDong(FILE *f, char *s, int sz) {
    if (!fgets(s, sz, f)) return 0;
    if (!strchr(s, '\n') && !feof(f)) return 0;
    s[strcspn(s, "\r\n")] = '\0';
    return s[0] != '\0';
}

int docDanhSach(const char *ten, ThiSinh **ds, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return 0;
    char buf[100], du;
    if (!docDong(f, buf, sizeof buf) ||
        sscanf(buf, "%d %c", n, &du) != 1 || *n < 0 ||
        (size_t)*n > SIZE_MAX / sizeof(ThiSinh)) {
        fclose(f);
        return 0;
    }
    ThiSinh *a = *n > 0 ? malloc((size_t)*n * sizeof *a) : NULL;
    if (*n > 0 && !a) {
        fclose(f);
        return 0;
    }

    for (int i = 0; i < *n; ++i) {
        if (!docDong(f, a[i].hoTen, sizeof a[i].hoTen) ||
            !docDong(f, buf, sizeof buf) ||
            sscanf(buf, "%lf %c", &a[i].diem, &du) != 1 ||
            !isfinite(a[i].diem) ||
            !docDong(f, buf, sizeof buf) ||
            sscanf(buf, " %c %c", &a[i].truong, &du) != 1 ||
            a[i].truong < 'A' || a[i].truong > 'C') {
            free(a);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    *ds = a;
    return 1;
}

void thongKe(const ThiSinh *a, int n, double tong[], int dem[]) {
    for (int i = 0; i < n; ++i) {
        int k = a[i].truong - 'A';
        tong[k] += a[i].diem;
        ++dem[k];
    }
}

void inKetQua(FILE *f, const ThiSinh *a, int n,
              const double tong[], const int dem[]) {
    fprintf(f, "Danh sach %d thi sinh:\n", n);
    for (int i = 0; i < n; ++i)
        fprintf(f, "%s | %g | %c\n",
                a[i].hoTen, a[i].diem, a[i].truong);

    int best = -1;
    for (int k = 0; k < 3; ++k) {
        fprintf(f, "Truong %c: tong %g", 'A' + k, tong[k]);
        if (dem[k] > 0) {
            fprintf(f, ", TB %.2f\n", tong[k] / dem[k]);
            if (best < 0 || tong[k] > tong[best]) best = k;
        } else {
            fprintf(f, ", khong co thi sinh\n");
        }
    }
    if (best >= 0)
        fprintf(f, "Truong co tong cao nhat: %c\n", 'A' + best);
    /* Them top K, loc hoac thong ke rieng theo de. */
}

int main(void) {
    ThiSinh *a = NULL;
    int n;
    if (!docDanhSach("input.txt", &a, &n)) {
        puts("Khong doc duoc danh sach");
        return 1;
    }
    double tong[3] = {0};
    int dem[3] = {0};
    thongKe(a, n, tong, dem);
    inKetQua(stdout, a, n, tong, dem);

    FILE *out = fopen("output.txt", "w");
    if (!out) {
        free(a);
        return 1;
    }
    inKetQua(out, a, n, tong, dem);
    int loi = ferror(out);
    if (fclose(out) != 0) loi = 1;
    free(a);
    return loi ? 1 : 0;
}
```

**Các phần thay theo đề Câu 2**

| Nếu gặp | Sửa ở khung chuẩn |
| --- | --- |
| Trường A1/A2/A3 (30) | Đổi mã trường thành chuỗi, dùng `strcmp` để xác định chỉ số nhóm; giữ thống kê tổng và đếm. |
| Nhân viên (32) | Đổi `struct` và cách đọc lương/phòng chung dòng; xếp hạng theo trung bình, sắp tăng dần theo lương. |
| Bóng chuyền/hộ dân/bệnh/cầu (35, 36, 38, 39) | Đọc đến EOF theo khung 3.1B. Thay thống kê nhóm bằng lọc, tỷ lệ, Top K hoặc hàm ghi riêng. |
| Vận động viên/học sinh (42, 44) | Đọc n và bốn trường. Dùng hàm sắp xếp và hàm tìm min; với 44 lọc lớp trước khi so điểm. |

### 3.1. Hai khung đọc chung cho Câu 2

**A. Tệp có số bản ghi ở dòng đầu (26, 30, 32, 42, 44).**

1. Khai báo `struct` theo đúng các trường trong đề. Dùng mảng ký tự đủ rộng cho họ tên, lớp và CLB; dùng `double` hoặc kiểu số theo yêu cầu của đề; mã như A1 dùng chuỗi hoặc chuyển thành chỉ số nhóm.
2. Viết hàm đọc dòng sau đây với `<stdio.h>` và `<string.h>`. Hàm trả 1 khi đọc được dòng hoàn chỉnh. Bộ đệm phải đủ chỗ cho chuỗi, xuống dòng và ký tự kết thúc.

```c
int docDong(FILE *f, char *s, int sz) {
    if (!fgets(s, sz, f)) return 0;
    if (!strchr(s, '\n') && !feof(f)) return 0;
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}
```

3. Đọc dòng đầu vào bộ đệm rồi dùng `sscanf(buf, "%d", &n)` trong bài thi với dữ liệu hợp lệ. Kiểm tra giá trị trả về và n không âm. Cấp phát `n * sizeof *a`. Tệp rỗng về số bản ghi (n=0) có thể dùng con trỏ NULL và bỏ qua vòng lặp.
4. Duyệt `i=0..n-1`. Ví dụ một thí sinh có ba dòng họ tên, điểm và trường:

```c
/* Trong ham doc tra 1/0; f da mo, a da cap phat. */
char buf[100];
for (int i = 0; i < n; ++i) {
    if (!docDong(f, a[i].hoTen, sizeof a[i].hoTen) ||
        !docDong(f, buf, sizeof buf) ||
        sscanf(buf, "%lf", &a[i].diem) != 1 ||
        !docDong(f, a[i].truong, sizeof a[i].truong)) {
        fprintf(stderr, "Ban ghi khong hop le\n");
        fclose(f);
        free(a);
        return 0;
    }
}
```

Ví dụ này giả định `truong` là mảng ký tự. Với ký tự đơn, đọc vào buf rồi phân tích bằng `sscanf(buf, " %c", &a[i].truong)`. Trong hàm đọc hoàn chỉnh, hãy trả lỗi ngay nếu một bản ghi thiếu; đừng tiếp tục xử lý danh sách chưa đủ n.

5. Đóng tệp, trả mảng và số lượng cho main. Viết hàm in một bản ghi nhận `FILE *f`, rồi có thể gọi với `stdout` khi muốn in màn hình hoặc tệp khi cần lưu.

**B. Tệp không có số bản ghi (35, 36, 38, 39).**

1. Khai báo kiểu `struct` cho một bản ghi. Mở tệp, khởi tạo số lượng n=0, dung lượng ban đầu 8 và cấp phát mảng.
2. Đọc dòng tên đầu tiên bằng `fgets`. Nếu EOF ngay đầu bản ghi mới, kết thúc vòng lặp. Nếu đọc được tên thì bỏ xuống dòng, đọc tiếp tất cả các trường của bản ghi. Nếu thiếu trường, báo lỗi. Có thể dùng `docDong` ở trên cho các trường sau. Với `fgets` đầu bản ghi, kiểm tra dòng đọc không bị cắt vì quá dài.
3. Trước khi thêm bản ghi vừa đọc, nếu `n == sucChua`, tăng dung lượng mảng. Dùng con trỏ tạm với `realloc`:

```c
/* Trong ham doc tra 1/0, co #include <stdint.h> */
if (n == sucChua) {
    if (sucChua > SIZE_MAX / 2 / sizeof *a) {
        free(a);
        fclose(f);
        return 0;
    }
    size_t moi = sucChua * 2;
    BanGhi *p = realloc(a, moi * sizeof *a);
    if (p == NULL) {
        free(a);
        fclose(f);
        return 0;
    }
    a = p;
    sucChua = moi;
}
a[n++] = banGhiVuaDoc;
```

`BanGhi` được thay bằng kiểu thực tế, ví dụ `HoDan` hoặc `BenhNhan`. Trong chương trình hoàn chỉnh, kiểm tra giới hạn trước khi nhân dung lượng mới và trả lỗi ngay nếu cấp phát thất bại.

4. Sau khi đọc hết tệp, kiểm tra lỗi đọc bằng `ferror(f)`, đóng tệp và trả về danh sách đã thu được. Nếu n=0, các phép tính trung bình phải báo không có dữ liệu.
5. Sau mỗi ý xử lý, chỉ cần duyệt n phần tử. Với tệp lọc, nếu đề yêu cầu cùng cấu trúc tệp ban đầu, ghi lại các trường theo ba dòng và không tự thêm dòng đếm khi đầu vào không có dòng đếm.

### 3.2. Olympic: tổng hoặc trung bình theo trường, Top 3 (đề 26 và 30)

1. **Khai báo bản ghi.** `typedef struct { char hoTen[100]; double diem; char truong[10]; } ThiSinh;`. Đọc `input.txt` bằng khung 3.1A, theo đúng thứ tự họ tên, điểm, trường.
2. **Khởi tạo nhóm.** Đề 26 dùng `const char *ma[] = {"A","B","C"};`, đề 30 đổi thành `{"A1","A2","A3"}`. Tạo `double tong[3] = {0}; int dem[3] = {0};`.
3. **Thống kê.** Duyệt từng thí sinh; bên trong duyệt ba mã trường, so chuỗi bằng `strcmp`, cộng điểm vào đúng nhóm và tăng đếm. Nếu không trùng nhóm nào, báo mã không hợp lệ.

```c
for (int i = 0; i < n; ++i)
    for (int k = 0; k < 3; ++k)
        if (strcmp(a[i].truong, ma[k]) == 0) {
            tong[k] += a[i].diem;
            ++dem[k];
            break;
        }
```

**Bước 4 – In thống kê và tìm trường cao nhất.** Đề 26 in tổng; đề 30 thêm `tong[k]/dem[k]` khi `dem[k] > 0`. Dùng chỉ số `best = -1`, chọn trường có dữ liệu đầu tiên rồi cập nhật khi tổng lớn hơn. Nếu đề yêu cầu mọi trường đồng hạng, duyệt lại để in các trường có tổng bằng mốc cao nhất.

**Bước 5 – Lấy Top 3 điểm.** Để giữ nguyên danh sách gốc cho báo cáo, có thể tạo mảng chỉ số `idx` dài n. Khởi tạo `idx[i]=i`; dùng hai vòng lặp để đưa điểm lớn nhất về đầu (chỉ cần đưa tới Top K). Khung này dễ viết khi thi và dùng lại cho đề cầu bằng cách đổi khóa so sánh.

```c
int top = n < 3 ? n : 3;
for (int i = 0; i < n; ++i) idx[i] = i;
for (int i = 0; i < top; ++i) {
    for (int j = i + 1; j < n; ++j) {
        if (a[idx[j]].diem > a[idx[i]].diem) {
            int tmp = idx[i];
            idx[i] = idx[j];
            idx[j] = tmp;
        }
    }
}
```

In theo `a[idx[i]]` với `i < top`. Khung đổi chỗ có thể làm đổi thứ tự các thí sinh đồng điểm. Nếu đề yêu cầu ưu tiên thứ tự nhập, so thêm chỉ số gốc khi điểm bằng nhau hoặc dùng hàm `timTop3` của các lời giải 26/30.

**Bước 6 – Xuất và tự kiểm.** Mở `output.txt` và ghi đủ danh sách gốc, kết quả thống kê, trường có tổng cao nhất và Top 3. Có thể viết một hàm `inKetQua(FILE *f,...)` và gọi hai lần với màn hình, tệp. Thử dữ liệu A1 gồm nhiều người có số điểm thấp hơn nhóm A2 ít người để kiểm tra chọn theo tổng đúng yêu cầu. Thử n=2 và giải phóng mảng chỉ số cùng mảng thí sinh.

### 3.3. Nhân viên theo phòng và lương tăng dần (đề 32)

1. **Khai báo** mã nhân viên là chuỗi, họ tên là chuỗi, lương là số thực, phòng là ký tự A/B/C. Tệp có số lượng n, mỗi bản ghi gồm ba dòng theo cách bố trí đã chọn: mã, họ tên, lương và phòng chung dòng.
2. **Đọc dữ liệu** bằng khung 3.1A. Ở dòng thứ ba của mỗi bản ghi, dùng `sscanf(buf,"%lf %c", &a[i].luong, &a[i].phong)` và kiểm tra đọc được hai trường, phòng hợp lệ.
3. **Gom nhóm** tương tự bài Olympic. Với mỗi nhân viên, lấy `k = a[i].phong-'A'` sau khi kiểm tra mã nằm trong A..C. Cộng lương vào `tong[k]`, tăng `dem[k]`.
4. **Tìm phòng trung bình cao nhất.** Duyệt ba phòng. Bỏ qua nhóm không có người. Lưu trung bình `tb[k] = tong[k]/dem[k]` và cập nhật `best` theo trung bình. In trung bình tất cả phòng trước khi in kết quả lớn nhất.
5. **Sắp toàn bộ danh sách theo lương.** Dùng sắp xếp chèn ở 2.5, đổi kiểu thành `NhanVien`, khóa thành lương. In đầy đủ mã, họ tên, lương và phòng từ mảng đã sắp.
6. **Ghi output.txt**, gồm thống kê theo phòng, phòng đứng đầu và toàn bộ nhân viên theo thứ tự lương tăng dần. Đóng tệp, giải phóng. Thử A có hai người lương 8 và 10, B có một người lương 12: B cao nhất về trung bình dù tổng của A lớn hơn. Thử phòng C rỗng.

### 3.4. Bóng chuyền: lọc theo cân nặng, trung bình chiều cao (đề 35)

1. **Khai báo** `typedef struct { char HoTen[50]; float ChieuCao, CanNang; } VanDongVien;`. Đọc `Bongchuyen.txt` đến EOF bằng khung 3.1B, mỗi người gồm họ tên, chiều cao, cân nặng; đọc số thực bằng `%f` khi nhận vào `float*`.
2. **In danh sách** với một dòng cho mỗi người. Tách hàm in nhận `FILE *` để dùng lại khi ghi tệp. Kiểm tra tên có dấu cách được đọc nguyên vẹn.
3. **Mở Bongchuyen.out**, duyệt từng người. Kiểm tra `a[i].CanNang > 60.0f`, nếu đạt thì gọi hàm in cho tệp. Đóng tệp khi hết vòng lặp.
4. **Tính trung bình chiều cao của toàn bộ danh sách.** Dùng `double tong = 0`, cộng chiều cao trong một vòng riêng, sau đó chia n khi n > 0. In ra màn hình. Có thể gộp với vòng lọc nhưng phép cộng phải chạy cho mọi người, bên ngoài nhánh `if` cân nặng.
5. **Kiểm tra** hai người cao 1.6 và 1.8, cân nặng 60 và 65. Tệp lọc chỉ chứa người thứ hai; trung bình chiều cao phải là 1.7. Giải phóng.

### 3.5. Hộ dân: lọc số lẻ, tỷ lệ hai tổng, ít nhất 4 người (đề 36)

1. **Khai báo** `typedef struct { char TenChuHo[30]; int SoThanhVien, SoPhong; } HoDan;`. Đọc `ChungCu.txt` đến EOF, ba dòng mỗi hộ như khung 3.1B. Kiểm tra số nguyên và số liệu không âm.
2. **In hộ có thành viên lẻ.** Duyệt danh sách, nếu `SoThanhVien % 2 != 0` thì in đầy đủ tên, số người, số phòng. Nếu cần, dùng biến đếm hoặc cờ để báo chưa tìm thấy.
3. **Tính tỷ lệ.** Khởi tạo `double tongNguoi = 0, tongPhong = 0`. Duyệt toàn bộ, cộng hai trường vào hai tổng riêng. Nếu tổng phòng dương, in `tongNguoi/tongPhong`; nếu bằng 0, báo không tính được. Phép chia này gồm mọi hộ, kể cả hộ chưa được in ở ý trước.
4. **Ghi DongNguoi.txt.** Duyệt toàn bộ lại và ghi đủ ba trường của hộ khi `SoThanhVien >= 4`. Ghi từng trường trên một dòng theo định dạng đầu vào, rồi đóng tệp.
5. **Tự kiểm.** Hai hộ `(3 người, 1 phòng)` và `(4 người, 3 phòng)` cho tỷ lệ 7/4 = 1.75. Màn hình lọc hộ 3 người, tệp lọc hộ 4 người. Giải phóng bộ nhớ.

### 3.6. Bệnh nhân: phân nhóm ba tệp và trung bình gộp A/B (đề 38)

1. **Khai báo** `typedef struct { char HoTen[50]; char Benh; int Tuoi; } BenhNhan;`. Đọc `BenhNhan.txt` đến EOF theo khung 3.1B. Đọc mã bệnh từ dòng riêng, chấp nhận A, B, C.
2. **In mọi bản ghi** một dòng mỗi người. Thông tin ghi tệp dùng họ tên, mã bệnh, tuổi trên ba dòng giống đầu vào mẫu.
3. **Viết một hàm lọc và ghi** nhận thêm tên tệp và mã bệnh cần lọc. Gọi ba lần cho `BenhA.txt`, `BenhB.txt`, `BenhC.txt`. Mỗi lần mở tệp, duyệt n bản ghi, ghi đúng những người có mã trùng rồi đóng tệp.

```c
/* Trong ham ghiTheoBenh(FILE *... hoac nhan ten tep): */
for (int i = 0; i < n; ++i)
    if (a[i].Benh == loai)
        fprintf(f, "%s\n%c\n%d\n",
                a[i].HoTen, a[i].Benh, a[i].Tuoi);
```

**Bước 4 – Trung bình gộp.** Tạo `double tong = 0; int dem = 0;`. Với mỗi người, nếu `Benh == 'A' || Benh == 'B'`, cộng tuổi và tăng số đếm. Chia `tong/dem` khi dem > 0. Đây là trung bình theo số người của hai nhóm gộp chung.

**Bước 5 – Kiểm tra.** Nhóm A có tuổi 20 và 40, nhóm B có tuổi 60, nhóm C có tuổi 90. Trung bình A/B phải là 40; tệp C chỉ chứa người 90 tuổi. Thử trường hợp chỉ có C để kiểm tra mẫu số 0. Mở cả ba đầu ra, giải phóng.

### 3.7. Cầu: 5 tải trọng nhỏ nhất và thống kê trước năm t (đề 39)

1. **Khai báo** kiểu cầu gồm tên `char[30]`, tải trọng `float`, năm xây dựng `int`. Đọc `cau1.txt` đến EOF theo khung 3.1B. In đầy đủ danh sách dưới dạng từng dòng.
2. **Chọn Top 5 nhỏ nhất.** Dùng khung mảng chỉ số ở 3.2, đổi `top = n < 5 ? n : 5`, đổi khóa từ điểm sang tải trọng và dùng dấu `<` để đưa tải trọng nhỏ nhất lên trước. Giữ mảng gốc để thống kê theo thứ tự ban đầu.
3. **Ghi cau2.txt.** Mở tệp, duyệt đúng `top` cầu đầu theo chỉ số đã sắp, ghi mỗi cầu ba dòng đúng cấu trúc tệp đầu vào. Đóng tệp.
4. **Nhập năm t**, duyệt mọi cầu trong mảng gốc. Khi `namXayDung < t`, in thông tin cầu và tăng đếm. Cuối vòng in số cầu đạt điều kiện.
5. **Kiểm tra** dữ liệu có 3 cầu để đảm bảo chỉ ghi 3; một cầu xây đúng năm t phải bị loại khỏi thống kê. Kiểm tra thứ tự tải trọng trong tệp tăng dần rồi giải phóng mảng gốc và mảng chỉ số.

### 3.8. Vận động viên: sắp môn, min toàn danh sách (đề 42)

1. **Khai báo** `struct` gồm tên, môn `char`, điểm số, CLB. Đọc `input.txt` theo n và bốn dòng mỗi người theo thứ tự đã nêu. Dùng khung 3.1A, giữ nguyên tên CLB có dấu cách.
2. **Sắp theo môn** từ A đến C bằng sắp xếp chèn ở 2.5, khóa là môn, dịch nguyên bản ghi. Nếu dùng môn dạng chuỗi, so bằng `strcmp`.
3. **Tìm điểm nhỏ nhất.** Nếu n > 0, lấy điểm phần tử đầu làm min. Duyệt toàn bộ để cập nhật; tiếp tục duyệt lần hai để in mọi vận động viên có điểm bằng min nếu muốn trả cả trường hợp đồng hạng. Kiểm tra n=0 trước khi lấy `a[0]`.
4. **Ghi output.txt** bằng mảng đã sắp theo môn. Ghi n rồi bốn dòng của từng bản ghi để có thể đọc lại bằng hàm đọc ban đầu. Đóng tệp và giải phóng.
5. **Thử** C có 62, A có 95 và B có 62. Tệp ra theo A, B, C. Kết quả min là 62 ở cả B và C.

### 3.9. Học sinh: sắp theo lớp, min trong lớp nhập (đề 44)

1. **Khai báo** `struct` có họ tên, lớp (chuỗi), điểm số và hạnh kiểm (chuỗi). Đọc n rồi đọc đúng bốn dòng mỗi học sinh như khung 3.1A.
2. **Sắp theo tên lớp.** Dùng sắp xếp chèn và điều kiện `strcmp(a[j-1].lop,tmp.lop) > 0`. Khi dịch chuyển, chuyển cả học sinh. Nếu lớp bằng nhau thì giữ thứ tự đã đọc.
3. **Nhập lớp cần tìm.** Dùng `fgets` và bỏ xuống dòng với `strcspn`. Vì phần đọc danh sách dùng một luồng tệp riêng nên không để lại ký tự xuống dòng trên stdin.
4. **Tìm min trong lớp đó.** Dùng chỉ số `-1` tương tự ma trận. Chỉ so điểm khi lớp trùng:

```c
int viTri = -1;
for (int i = 0; i < n; ++i)
    if (strcmp(a[i].lop, lopCanTim) == 0 &&
        (viTri < 0 || a[i].diem < a[viTri].diem))
        viTri = i;
```

Nếu không có kết quả thì báo lớp không tồn tại trong danh sách. Nếu có, duyệt lại để in các học sinh vừa đúng lớp vừa có điểm bằng min.

**Bước 5 – Ghi output.txt và kiểm tra.** Ghi toàn bộ danh sách đã sắp theo lớp, gồm n và bốn dòng mỗi người. Đóng tệp và giải phóng. Thử lớp A có điểm 8 và 6, lớp B có điểm 4: khi nhập A, min phải là 6. Nhập tên lớp không tồn tại để kiểm tra nhánh báo lỗi.

### Ba đoạn mã nên nhớ

**Đọc họ tên** với biến `ten` là mảng ký tự và `f` là luồng đã mở. Với bàn phím, thay `f` bằng `stdin`. Kiểm tra kết quả đọc từng dòng trước khi dùng dữ liệu.

```c
if (fgets(ten, sizeof ten, f) != NULL) {
    ten[strcspn(ten, "\r\n")] = '\0';
    /* Su dung ho ten vua doc. */
}
```

**Tìm phần tử nhỏ nhất có điều kiện** trong mảng số nguyên. Vị trí `-1` báo chưa tìm được. Ví dụ thay điều kiện chẵn bằng `a[i] % 2 != 0` nếu đề hỏi số lẻ.

```c
int viTri = -1;
for (int i = 0; i < n; ++i) {
    if (a[i] % 2 == 0 && (viTri < 0 || a[i] < a[viTri])) {
        viTri = i;
    }
}
```

**Tính trung bình theo nhóm.** Với `g` là chỉ số nhóm hợp lệ và hai mảng đã khởi tạo 0, cộng dồn ở vòng duyệt bản ghi. Sau đó duyệt từng nhóm để chia. Nếu đề chọn nhóm theo tổng, dùng `tong[k]` để so sánh.

```c
/* Trong vong duyet ban ghi: */
tong[g] += diem;
++dem[g];

/* Trong vong duyet tung nhom k: */
if (dem[k] > 0) {
    double trungBinh = (double)tong[k] / dem[k];
    printf("%.2f\n", trungBinh);
}
```

## 4. Dạng đã có và biến thể mới so với tài liệu trước

| Mức độ | Dạng và nội dung cần ôn |
| --- | --- |
| **Đã có trong bản trước** | Đọc tệp, mảng động, `struct`, Horner, duyệt ma trận, cực trị có điều kiện, khoảng cách hai điểm, nhóm A/B/C hoặc A1/A2/A3, sắp xếp, Top K và ghi tệp. 26 và 30 vận dụng mẫu lọc ma trận với số nguyên và điều kiện chia dư. |
| **Đã có nền, JPG mở rộng** | Tích theo hàng → tích theo **cột** (32). Duyệt cặp điểm → lấy **trung bình** các đoạn trong góc II (44). Góc II đã có ở phần Đề 1 bổ sung của bản trước. Hai đa thức trong cùng một tệp và phép trừ → hai tệp riêng và phép cộng (39). |
| **Đã có nền, JPG đổi cách ghép** | 32 xếp hạng phòng theo **trung bình**, 30 xếp hạng trường theo **tổng**. 39 lấy **5 nhỏ nhất**, 44 lọc đúng lớp trước khi tìm min. Top k và tìm theo nhóm đã có trong phần bổ sung của bản trước. |
| **Biến thể mới trong tập JPG** | Đạo hàm rồi cộng hằng số (42), đường gấp khúc qua các điểm kề nhau và xuất tất cả điểm gần nhất (35), thời gian đỗ trung bình từ giờ đến/đi (36). |
| **Biến thể mới trong tập JPG** | Chia **hai tổng** người/phòng (36), tách **ba tệp** từ một danh sách và lấy trung bình gộp A/B (38). Khi ôn, chú ý phạm vi mỗi phép tính và cấu trúc mỗi tệp lọc. |
| **Có trong bản trước, chưa gặp ở 9 JPG này** | Hình chữ nhật, thao tác riêng về sách và ô tô, đoạn ngoài đường tròn, tam giác đều, đường chéo phụ, ngày hết hạn. 9 ảnh là phạm vi của tài liệu này, các dạng cũ vẫn dùng để ôn rộng hơn. |

## 5. Chuẩn bị và tự kiểm

### Trước buổi thi

- **Viết lại từ trí nhớ ba khung** gồm đọc số từ tệp, đọc bản ghi có họ tên và thống kê nhóm kèm Top K. Mỗi khung chỉ cần một mẫu nhỏ có thể chạy trong vài phút.
- **Bấm giờ một lượt đủ 60 phút.** Dùng đề 30 để tập nhịp cơ bản. Sau đó dùng 35 hoặc 44 để luyện quyết định chuyển câu khi vướng hình học. Ghi lại phút có lần biên dịch thành công đầu tiên và lỗi làm bạn mất thời gian nhất.
- **Tập trên môi trường giống lúc thi.** Kiểm tra thư mục chạy, cách tạo tệp văn bản, cách biên dịch từng tệp C có `main` riêng và cách mở tệp đầu ra. Với GCC, có thể tập bằng `gcc -std=c11 -Wall -Wextra bai1.c -o bai1`, thêm `-lm` ở cuối khi cần liên kết thư viện toán.
- **Học thuộc bảng tra nhanh và mốc giờ.** Các ảnh ghi thí sinh không sử dụng tài liệu. Hãy tập viết lại công thức và khung đọc từ trí nhớ.

### Năm phút cuối

- [ ] Hai chương trình biên dịch riêng và chạy từ thư mục chứa đúng dữ liệu.
- [ ] Tên tệp vào/ra, chữ hoa/thường và số dòng mỗi bản ghi khớp đề.
- [ ] Đã thử một mẫu tính tay và ca biên phù hợp như đồng hạng, nhóm rỗng, ít hơn K bản ghi, mẫu số 0 hoặc giá trị đúng ngưỡng.
- [ ] Chiều sắp, khóa so sánh, thứ tự xuất và chỉ số hàng/cột đúng yêu cầu. Nếu đề có chữ **tất cả**, thử ít nhất hai kết quả đồng hạng.
- [ ] Đã mở tệp kết quả để kiểm tra dòng đầu, số bản ghi và trường cuối. Đã lưu đúng tệp cần nộp.

## 6. Tra lại các đề và lời giải

| Đề | Ảnh | Câu 1 | Câu 2 |
| --- | --- | --- | --- |
| 2025_26 | [Ảnh đề](ThucHanh_26/img26.jpg) | [Tích và min lẻ](ThucHanh_26/bai1.c) | [Olympic A/B/C](ThucHanh_26/bai2.c) |
| 2025_30 | [Ảnh đề](ThucHanh_30/img30.jpg) | [Tổng và min chẵn](ThucHanh_30/bai1.c) | [Olympic A1/A2/A3](ThucHanh_30/bai2.c) |
| 2025_32 | [Ảnh đề](ThucHanh_32/img32.jpg) | [Tích cột](ThucHanh_32/bai1.c) | [Lương theo phòng](ThucHanh_32/bai2.c) |
| 2025_35 | [Ảnh đề](ThucHanh_35/img2.jpg) | [Đường gấp khúc và điểm gần](ThucHanh_35/bai1.c) | [Bóng chuyền](ThucHanh_35/bai2.c) |
| 2025_36 | [Ảnh đề](ThucHanh_36/img36.jpg) | [Lịch tàu](ThucHanh_36/bai1.c) | [Hộ dân](ThucHanh_36/bai2.c) |
| 2025_38 | [Ảnh đề](ThucHanh_38/img38.jpg) | [Đội bóng](ThucHanh_38/bai1.c) | [Tách bệnh nhân theo loại](ThucHanh_38/bai2.c) |
| 2025_39 | [Ảnh đề](ThucHanh_39/img1.jpg) | [Tổng hai đa thức](ThucHanh_39/bai1.c) | [Top 5 cầu và lọc theo năm](ThucHanh_39/bai2.c) |
| 2025_42 | [Ảnh đề](ThucHanh_42/img3.jpg) | [Thương và đạo hàm](ThucHanh_42/bai1.c) | [Vận động viên theo môn](ThucHanh_42/bai2.c) |
| 2025_44 | [Ảnh đề](ThucHanh_44/img44.jpg) | [Gốc O và góc phần tư II](ThucHanh_44/bai1.c) | [Điểm thấp nhất theo lớp](ThucHanh_44/bai2.c) |
