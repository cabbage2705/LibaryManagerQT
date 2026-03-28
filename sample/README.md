# HỆ THỐNG QUẢN LÝ HIỆU SÁCH

**Mã sinh viên**: GK.23011268.18

## Đề Bài

**"Hệ Thống Quản Lý Sách Của Một Hiệu Sách Nhỏ"**

### Yêu Cầu Chức Năng

1. **Quản lý sản phẩm sách**: 
   - Mỗi cuốn sách có: mã sách, tên sách, tác giả, giá, số lượng trong kho
   - Thêm, sửa, xóa, tìm kiếm sách

2. **Quản lý khách hàng**: 
   - Phân loại thành 2 loại:
     - Khách hàng thường: giảm giá 5%
     - Khách hàng VIP: giảm giá 15%
   - Thêm, sửa, xóa, tìm kiếm khách hàng

3. **Quản lý giao dịch mua bán**: 
   - Lưu lại thông tin mua hàng
   - Tự động áp dụng giảm giá theo loại khách
   - Tự động nâng cấp VIP khi chi tiêu > 10,000,000 VND

4. **Thống kê**: 
   - Tổng doanh thu
   - Số lượng sách đã bán
   - Khách hàng mua nhiều nhất
   - Sách bán chạy nhất

## Cách Biên Dịch và Chạy

### Windows (MinGW/g++)
```bash
g++ -o bookstore.exe gk.23011268.18.cpp -std=c++17
bookstore.exe
```

### Linux/Mac
```bash
g++ -o bookstore gk.23011268.18.cpp -std=c++17
./bookstore
```

### Visual Studio
```bash
cl /EHsc gk.23011268.18.cpp
gk.23011268.18.exe
```

## Cấu Trúc Chương Trình

```
gk.23011268.18.cpp
├── Person (Abstract Base Class)
│   ├── Thuộc tính: id, name, phone
│   └── Pure virtual: getDiscount()
│
├── Customer : public Person
│   ├── Thuộc tính: type, totalSpent
│   ├── Override: getDiscount(), display()
│   └── Static member: customerCount
│
├── Book
│   ├── Thuộc tính: bookId, title, author, price, stock
│   ├── Static member: bookCount
│   └── Friend: operator<<
│
├── Transaction
│   ├── Composition: Customer*, Book*
│   └── Tính giá tự động với discount
│
└── BookStore (Manager)
    ├── Composition: vector<Book*>, vector<Customer*>, vector<Transaction*>
    ├── CRUD operations
    └── Statistics & Analytics
```

## Các Khái Niệm OOP Đã Áp Dụng

| # | Khái Niệm OOP | Cách Áp Dụng Trong Code |
|---|---------------|-------------------------|
| 1 | **Encapsulation** (Đóng gói) | Tất cả thuộc tính là `private`/`protected`, truy cập qua getters/setters |
| 2 | **Inheritance** (Kế thừa) | `Customer` kế thừa public từ `Person` |
| 3 | **Polymorphism** (Đa hình) | Virtual functions: `getDiscount()`, `display()` được override |
| 4 | **Abstraction** (Trừu tượng) | `Person` là abstract class với pure virtual function |
| 5 | **Composition** (Kết hợp) | `BookStore` chứa `Books`, `Customers`, `Transactions`; `Transaction` chứa `Customer*`, `Book*` |
| 6 | **Static Members** | `Book::bookCount`, `Customer::customerCount` đếm số objects |
| 7 | **Operator Overloading** | `operator<<` cho class `Book` (friend function) |
| 8 | **Dynamic Memory** | `new`/`delete` để quản lý objects trên heap |
| 9 | **Constructor/Destructor** | Khởi tạo với initialization list, destructor giải phóng bộ nhớ |
| 10 | **Const Correctness** | Methods không thay đổi state được đánh dấu `const` |

## Tính Năng Nổi Bật

### 1. Polymorphism Demo
```cpp
// Khách hàng khác nhau có discount khác nhau
Customer* regular = new Customer("C001", "An", "090...", REGULAR);
Customer* vip = new Customer("C002", "Bình", "091...", VIP);

regular->getDiscount(); // Trả về 0.05 (5%)
vip->getDiscount();     // Trả về 0.15 (15%)
```

### 2. Auto VIP Upgrade
Khi khách hàng chi tiêu > 10,000,000 VND, tự động nâng cấp lên VIP:
```cpp
customer->addToSpent(12000000);
// Tự động chuyển từ REGULAR → VIP
```

### 3. Memory Management
Destructor của `BookStore` tự động giải phóng toàn bộ memory:
```cpp
~BookStore() {
    for (Transaction* trans : transactions) delete trans;
    for (Book* book : books) delete book;
    for (Customer* customer : customers) delete customer;
}
```

## Dữ Liệu Mẫu

Chương trình tự động tạo dữ liệu demo khi chạy:

**Sách mẫu:**
- B001: Lập trình C++ hiện đại - 350,000 VND
- B002: Clean Code - 280,000 VND
- B003: Design Patterns - 420,000 VND
- B004: Effective C++ - 320,000 VND
- B005: The Pragmatic Programmer - 380,000 VND

**Khách hàng mẫu:**
- C001: Nguyễn Văn An (Thường)
- C002: Trần Thị Bình (VIP)
- C003: Lê Văn Cường (Thường)

**Giao dịch demo:**
- C001 mua 2 cuốn "Lập trình C++ hiện đại"
- C002 mua 3 cuốn "Clean Code"
- C001 mua 1 cuốn "Design Patterns"

## Menu Chức Năng

1. **Quản lý sách**
   - Thêm/Sửa/Xóa/Tìm kiếm sách
   - Hiển thị danh sách

2. **Quản lý khách hàng**
   - Thêm/Sửa/Xóa/Tìm kiếm khách hàng
   - Hiển thị danh sách

3. **Thực hiện giao dịch**
   - Nhập mã khách hàng, mã sách, số lượng
   - Tự động tính giá với discount
   - In hóa đơn chi tiết

4. **Xem thống kê**
   - Tổng doanh thu
   - Khách hàng VIP nhất
   - Sách bán chạy nhất

## Ghi Chú Quan Trọng

⚠️ **Lưu ý về Bộ Nhớ**: 
- Chương trình sử dụng dynamic memory allocation
- Tất cả memory được giải phóng tự động khi thoát (trong destructor)
- Quan sát console để thấy constructor/destructor được gọi

📚 **Chú Thích Code**:
- Mọi câu lệnh quan trọng đều có comment tiếng Việt
- Giải thích ý nghĩa của từng OOP concept
- Dễ dàng học tập và tham khảo

🎯 **Độ Phức Tạp**:
- Đơn giản hơn Lib_QT gốc (không dùng Qt/GUI)
- Vẫn đầy đủ các khái niệm OOP quan trọng
- Phù hợp cho bài tập học kỳ

## Tác Giả

**Sinh viên**: GK.23011268.18  
**Đề bài**: Hệ Thống Quản Lý Hiệu Sách  
**Ngôn ngữ**: C++17  
**IDE**: Visual Studio Code / Visual Studio / Code::Blocks
