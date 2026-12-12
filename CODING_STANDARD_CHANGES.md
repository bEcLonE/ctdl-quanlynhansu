# Các thay đổi theo C++ Coding Standard V2

## Phạm vi

Đã chỉnh sửa 27 tệp mã nguồn/header từ bản `CTDL.rar` đầy đủ. Mục tiêu là chuẩn hóa hình thức, tên định danh và cách tổ chức mã C++17 mà không chủ đích thay đổi nghiệp vụ, thuật toán hay định dạng dữ liệu.

## Nội dung đã sửa

1. **Tên biến local và member:** đặt lại các tên `extra`, `cell`, `termMode`, `_treeIndex`, `_listItems`, `_listAdmins`, `_pathDirectory`, `_termOriginal` và nhiều tên object trong phần kiểm thử theo tiền tố nhất quán.
2. **Tên method:** sử dụng động từ trong các getter và hàm phụ trợ như `getUsername()`, `getName()`, `getAddress()`, `getPhone()`, `getEmail()`, `getIndex()`, `getEmployees()`, `getColumns()`, `isInteractive()`, `readLine()`, `readPassword()`, `readChoice()`, `getFront()`, `traverseInOrder()`, `traversePreOrder()`, `traversePostOrder()`, các method `Validation::isValid...()` và `Utf8::readNext()/getWidth()`.
3. **EmployeeService:** thống nhất các method thành `addEmployee()`, `removeEmployee()`, `updateEmployee()`, đổi tham số `addEmployee` thành `const Employee&` và chuẩn hóa `requireEmployee()`.
4. **Tên tham số:** thống nhất giữa khai báo/định nghĩa ở `ConsoleUI` và `AuthService`.
5. **Format:** sửa thụt lề `LinkedList::operator=`, tách từng `case`, `return`, `break` ra dòng riêng; xóa comment lặp trước các lệnh `std::swap`.
6. **Comment:** đưa comment template lên trước dòng `template<class ...>`; bổ sung mô tả, giá trị trả về và điều kiện đặc biệt ở những hàm cần thiết.
7. **Enum/switch:** chuyển duyệt `Order` trong `AvlTree::traverse()` sang `switch` mà vẫn giữ đúng PRE/IN/POST; bổ sung `default` cho `Employee::setField()`.
8. **Hằng số:** đặt tên cho các mã phím và giá trị cấu hình bảng/console; giữ lại các hằng hexadecimal bắt buộc để giải mã UTF-8.
9. **Header:** loại bỏ include không trực tiếp cần trong `Employee.h`, `ConsoleUI.h`; bổ sung include trực tiếp tại các `.cpp` sử dụng (gồm `main.cpp` và `Application.cpp`). Giữ `<utility>` trong những header có dùng `std::move`.
10. **Phân biệt method của đối tượng:** thêm `this->` trong `Employee::swap()` và destructor `LinkedList`.
11. **Tách hàm:** tách tính toán độ rộng bảng, xử lý xuống dòng Unicode và thao tác cập nhật nhân viên ra hàm phụ trợ.
12. **Tests:** tách nhóm kiểm thử LinkedList, Stack/Queue, AVL, Unicode, CRUD, đổi mật khẩu, I/O rollback, khởi động lại và dữ liệu sai; bổ sung tên hàm và comment rõ mục đích.

## Kiểm chứng đã thực hiện

- **Công cụ:** GNU C++ trên Linux, chuẩn C++17.
- **Cờ biên dịch:** `-Wall -Wextra -Wpedantic -Werror`.
- **Kết quả build:** thành công, không có warning bị bỏ qua.
- **CTest:** hai bài kiểm thử `core` và `console` đều PASS (**2/2**).
- **Đối chiếu chuỗi thông báo:** không có thay đổi ở các string literal của mã nguồn so với bản gốc (ngoại trừ những thay đổi include, khi so sánh đã loại trừ tên header).
- **Bản vá `.patch`:** đã kiểm tra có thể áp dụng vào bản mã nguồn gốc bằng `patch --dry-run -p1`.

## Giới hạn và quyết định giữ nguyên

- **Chưa chạy trực tiếp trên Windows/MSVC/MinGW**, vì vậy cần biên dịch và kiểm thử nhánh Windows, đặc biệt `tests/windows_console_test.py`, trước khi bàn giao trên Windows.
- Không tự ý thay đổi các giá trị hệ 16 thuộc đặc tả UTF-8/Unicode vì đây không phải magic number cấu hình.
- Không thay toàn bộ lời gọi `std::move` hoặc rút gọn các thuật toán chỉ vì ngắn hơn; giữ ngữ nghĩa hiện có.
- `AUDIT.md` và `REPORT.md` được giữ lại từ gói gốc như tài liệu lịch sử, **chưa cập nhật** tên API sau khi chuẩn hóa.
- Gói ZIP không chứa các thư mục build, file thực thi Windows cũ hay tệp `.lock` đang dùng lúc chạy. Có thể biên dịch mới bằng lệnh trong `README.md`.
