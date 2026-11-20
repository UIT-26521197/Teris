# Teris — Tài liệu kỹ thuật

Teris là game xếp khối viết bằng C++ cho console Windows. Người chơi dịch chuyển khối đang rơi để lấp đầy các hàng ngang. Toàn bộ trạng thái, xử lý phím, luật rơi và hiển thị nằm trong [`Teris.cpp`](Teris.cpp).

## Biên dịch và chạy

Cần Windows và `g++` của MinGW-w64. Dự án đã được biên dịch thử với `g++` 16.2.0 trong môi trường MSYS2 UCRT64. Từ thư mục dự án, chạy các lệnh sau trong PowerShell:

```powershell
g++ -std=c++17 Teris.cpp -o Teris.exe
.\Teris.exe
```

Game đọc phím trực tiếp từ cửa sổ console qua `<conio.h>`. Mỗi lần vẽ, `draw()` gọi `system("cls")` để xóa màn hình rồi in toàn bộ bảng. Hàm `_sleep()` dùng để tạo độ trễ và có thể sinh cảnh báo deprecated khi biên dịch.

## Điều khiển

| Phím | Hành động |
| --- | --- |
| `a` | Dịch khối sang trái một ô nếu còn chỗ. |
| `d` | Dịch khối sang phải một ô nếu còn chỗ. |
| `x` | Hạ khối thêm một hàng nếu còn chỗ. Khối vẫn được xử lý rơi tự động trong cùng lượt. |
| `q` | Thoát game. |

Mỗi vòng lặp đọc tối đa một ký tự từ bộ đệm bàn phím và nghỉ 500 ms sau khi vẽ. Một lần nhấn `x` có thể làm khối xuống hai hàng trong cùng vòng lặp nếu cả hai bước đều hợp lệ.

## Mô hình dữ liệu

| Thành phần | Vai trò |
| --- | --- |
| `board[H][W]` | Bảng gồm 20 hàng × 15 cột, tính cả viền. `initBoard()` đặt `#` ở viền và dấu cách `' '` trong vùng chơi 18 hàng × 13 cột. Chữ cái đánh dấu ô có khối. |
| `blocks[][4][4]` | Mỗi mẫu khối là ma trận 4 × 4. Các dấu cách là ô đệm, được bỏ qua khi kiểm tra va chạm, ghi hoặc xóa khối. |
| `x`, `y` | Cột và hàng của góc trên trái ma trận khối. Tọa độ bắt đầu từ 0. Với ô ở hàng `i`, cột `j` trong mẫu, tọa độ trên bảng là `board[y+i][x+j]`. |
| `b` | Chỉ số mẫu khối đang hoạt động. `srand(time(0))` khởi tạo bộ sinh số ngẫu nhiên khi game bắt đầu. |

Khối mới được đặt tại `(x, y) = (5, 0)`. Bảng mẫu có 16 phần tử, nhưng `rand() % 7` chỉ chọn các chỉ số `0`–`6`. Hai chỉ số đầu chứa khối `I` dọc và năm chỉ số còn lại chứa khối `O`. Các mẫu `I` ngang, `T`, `S`, `Z`, `J` và `L` nằm ngoài phạm vi sinh khối hiện tại.

## Vòng lặp game

1. `boardDelBlock()` xóa các ô của khối hiện tại khỏi `board` để nó không tự va chạm. Bước này cũng chạy ở vòng đầu tiên ngay sau `initBoard()`, trước khi khối đầu tiên được vẽ.
2. `kbhit()` kiểm tra bộ đệm bàn phím. Nếu có ký tự, `getch()` đọc phím và `main()` xử lý thao tác tương ứng.
3. `canMove(0, 1)` kiểm tra bước rơi tự động. Nếu hợp lệ, tăng `y`. Nếu bị chặn, `block2Board()` cố định khối, `removeLine()` xử lý các hàng đầy, rồi `main()` chọn khối mới tại vị trí xuất phát.
4. `block2Board()` ghi khối đang hoạt động vào bảng. `draw()` in trạng thái vừa cập nhật, sau đó vòng lặp nghỉ 500 ms.

### Va chạm

`canMove(dx, dy)` duyệt các ô có ký tự trong mẫu 4 × 4. Tại vị trí đích, hàm từ chối cột ngoài khoảng `1`–`13`, chỉ số hàng từ `19` trở lên hoặc ô có ký tự khác dấu cách. Các thao tác hiện tại chỉ dịch ngang hoặc đi xuống.

### Xóa hàng

`removeLine()` quét từ hàng `18` lên hàng `1`. Nếu một hàng không còn dấu cách, hàm sao chép các hàng phía trên xuống một hàng, kể cả sao chép hàng `0` vào hàng `1`. Sau mỗi lần dồn, hàm vẽ lại bảng, nghỉ 200 ms rồi kiểm tra lại cùng chỉ số hàng để xử lý các hàng đầy liên tiếp.

## Giới hạn và lỗi đã xác định từ mã nguồn

- Game có ba thao tác di chuyển và phím thoát. Bản hiện tại chưa có xoay khối, tính điểm, xem trước khối hay màn hình kết thúc.
- Khi sinh khối mới, `main()` gọi `block2Board()` mà chưa kiểm tra vị trí xuất phát. Khối mới có thể ghi đè các ô đã cố định nếu chồng khối lên tới vùng xuất phát.
- Nếu hàng `0` không có dấu cách, `removeLine()` có thể lặp vô hạn sau khi xóa một hàng đầy. Khi quá trình quét tới hàng `1`, mỗi lần dồn lại chép hàng `0` vào hàng `1`, khiến hàng đang được kiểm tra tiếp tục đầy.
- Nếu khối đầu tiên là `I` dọc, lần gọi `boardDelBlock()` đầu tiên xóa `board[0][6]`, để lại một khe trên viền trên.
