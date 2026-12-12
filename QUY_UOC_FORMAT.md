# Quy ước format C++ — phiên bản đã chỉnh sửa

## 1. Mỗi câu lệnh trên một dòng

Không viết `case 3: return;` hoặc gộp lời gọi hàm với `break` trên cùng dòng.

```cpp
switch (choice) {
    case 1:
        this->addEmployee();
        break;
    case 2:
        return;
    default:
        break;
}
```

## 2. Dấu ngoặc nhọn

- Dấu mở `{` đặt cuối dòng chứa `if`, `for`, `while`, `switch`, `try`, `catch`, `else` hoặc chữ ký hàm.
- Dấu đóng `}` đặt một dòng riêng, trừ khi tiếp tục cùng cú pháp `} else {`, `} catch (...) {`, hay `};`.
- Mỗi cấp block thụt vào **một tab**.
- Trường hợp không dùng ngoặc nhọn thì câu lệnh đơn nằm ở **dòng kế tiếp**, thụt vào một tab.

```cpp
if (isValid) {
    process();
    save();
}

if (isReady)
    return;

for (int i = 0; i < count; ++i) {
    process(i);
}
```

Khai báo `for` có hai dấu `;` trên một dòng vì chúng thuộc **cú pháp vòng lặp**, không phải nhiều câu lệnh độc lập.

## 3. Hàm ngắn, lambda, enum

Các getter, hàm một dòng và lambda có body được triển khai nhiều dòng. Danh sách enum có một giá trị trên một dòng; danh sách khởi tạo (`{1, 2, 3}`) có thể để một dòng vì đây không phải khối lệnh.

```cpp
bool isEmpty() const noexcept {
    return this->_oItems.isEmpty();
}

items.traverse([&](const auto& value) {
    process(value);
});
```

## 4. Phạm vi và kiểm chứng

- Đã áp dụng với tất cả 37 file `.h` và `.cpp` trong `include/`, `src/`, `tests/`.
- Giữ nguyên phần xử lý và API của bản **CTDL_da_chuan_hoa**; chỉ thay đổi trình bày code, chuẩn hóa comment dư thừa.
- Kèm `.clang-format` và `.editorconfig` để dễ duy trì quy ước khi viết thêm code.
- Đã kiểm chứng build C++17 (`-Wall -Wextra -Wpedantic -Werror`) và CTest 2/2 trên Linux; chưa chạy test Windows.
