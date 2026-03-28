/*
 * Đề bài : Xây Dựng Hệ Thống Quản Lý Sách Của Một Hiệu Sách Nhỏ
 * Yêu Cầu :
 * Xây dựng một hệ thống quản lý hiệu sách đơn giản với các chức năng:
 * - Quản lý sách (thêm, sửa, xóa, tìm kiếm)
 * - Quản lý khách hàng (phân loại Regular và VIP với mức giảm giá khác nhau)
 * - Xử lý giao dịch bán hàng (tự động áp dụng giảm giá theo loại khách hàng)
 * - Thống kê doanh thu và phân tích khách hàng
 *
 * CÁC KHÁI NIỆM OOP ÁP DỤNG:
 * 1. Encapsulation (Đóng gói): Private members với getters/setters
 * 2. Inheritance (Kế thừa): Customer kế thừa từ Person
 * 3. Polymorphism (Đa hình): Virtual functions, override methods
 * 4. Abstraction (Trừu tượng): Abstract base class Person
 * 5. Composition (Kết hợp): BookStore quản lý Books, Customers, Transactions
 * 6. Static members: Đếm số lượng đối tượng
 * 7. Operator overloading: Nạp chồng toán tử <<
 * 8. Dynamic memory: Quản lý bộ nhớ động với pointers
 */

#include <algorithm>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Enum để phân loại khách hàng (áp dụng tính đa hình trong giảm giá)
enum CustomerType {
  REGULAR, // Khách hàng thường - giảm giá 5%
  VIP      // Khách hàng VIP - giảm giá 15%
};

// Các hằng số cho hệ thống
const double REGULAR_DISCOUNT = 0.05; // 5% cho khách hàng thường
const double VIP_DISCOUNT = 0.15;     // 15% cho khách hàng VIP

class Person {
protected:      // Protected: Cho phép lớp con truy cập, nhưng ẩn với bên ngoài
  string id;    // Mã định danh
  string name;  // Tên người
  string phone; // Số điện thoại

public:
  // Constructor: Hàm khởi tạo với danh sách khởi tạo (initialization list)
  Person(string id, string name, string phone)
      : id(id), name(name), phone(phone) {
    // Body constructor để thêm logic nếu cần
  }

  // Virtual destructor: Quan trọng khi có inheritance để tránh memory leak
  virtual ~Person() {
    cout << "  [Destructor] Person " << name << " được hủy" << endl;
  }

  // Getter methods (Encapsulation - cung cấp truy cập có kiểm soát)
  string getId() const { return id; }
  string getName() const { return name; }
  string getPhone() const { return phone; }

  // Setter methods với validation
  void setName(string newName) {
    if (!newName.empty()) {
      name = newName;
    }
  }

  void setPhone(string newPhone) {
    if (!newPhone.empty()) {
      phone = newPhone;
    }
  }

  // Pure virtual function (Abstraction): Bắt buộc lớp con phải implement
  virtual double getDiscount() const = 0;

  // Virtual function: Có thể override hoặc sử dụng bản mặc định
  virtual void display() const {
    cout << "ID: " << id << ", Tên: " << name << ", SĐT: " << phone;
  }
};

// =====================================================================================
// PHẦN 3: DERIVED CLASS - CUSTOMER (Thể hiện kế thừa và đa hình)
// =====================================================================================

/*
 * Lớp Customer: Kế thừa từ Person, đại diện cho khách hàng
 *
 * KHÁI NIỆM OOP:
 * - Inheritance: Kế thừa public từ Person
 * - Polymorphism: Override các virtual functions
 * - Encapsulation: Private members với public interface
 * - Static member: Đếm tổng số khách hàng
 */
class Customer : public Person { // Public inheritance
private:
  CustomerType type;        // Loại khách hàng (REGULAR hoặc VIP)
  double totalSpent;        // Tổng số tiền đã chi tiêu
  static int customerCount; // Static member: Đếm số lượng khách hàng

public:
  // Constructor: Gọi constructor của lớp cha thông qua initialization list
  Customer(string id, string name, string phone, CustomerType type = REGULAR)
      : Person(id, name, phone), // Gọi constructor của Person
        type(type), totalSpent(0.0) {
    customerCount++; // Tăng số lượng khách hàng
    cout << "  [Constructor] Customer " << name << " được tạo" << endl;
  }

  // Destructor: Override destructor của lớp cha
  ~Customer() override {
    customerCount--; // Giảm số lượng khách hàng
    cout << "  [Destructor] Customer " << name << " được hủy" << endl;
  }

  // Getters
  CustomerType getType() const { return type; }
  double getTotalSpent() const { return totalSpent; }

  // Static method: Lấy số lượng khách hàng (có thể gọi mà không cần object)
  static int getCustomerCount() { return customerCount; }

  // Setters
  void setType(CustomerType newType) { type = newType; }

  void addToSpent(double amount) {
    if (amount > 0) {
      totalSpent += amount;
      // Tự động nâng cấp lên VIP nếu chi tiêu > 10,000,000
      if (totalSpent > 10000000 && type == REGULAR) {
        type = VIP;
        cout << "  🎉 Chúc mừng! Khách hàng " << name
             << " được nâng cấp lên VIP!" << endl;
      }
    }
  }

  // Override pure virtual function từ Person (Polymorphism)
  double getDiscount() const override {
    // Trả về mức giảm giá khác nhau dựa trên loại khách hàng
    return (type == VIP) ? VIP_DISCOUNT : REGULAR_DISCOUNT;
  }

  // Override display method (Polymorphism)
  void display() const override {
    // Gọi phương thức của lớp cha
    Person::display();
    // Thêm thông tin riêng của Customer
    cout << ", Loại: " << (type == VIP ? "VIP" : "Thường")
         << ", Đã chi: " << fixed << setprecision(0) << totalSpent << " VND";
  }

  // Phương thức tiện ích
  string getTypeString() const { return (type == VIP) ? "VIP" : "Thường"; }
};

// Khởi tạo static member (phải khai báo ngoài class)
int Customer::customerCount = 0;

// =====================================================================================
// PHẦN 4: CLASS BOOK (Thể hiện Encapsulation và Operator Overloading)
// =====================================================================================

/*
 * Lớp Book: Quản lý thông tin sách
 *
 * KHÁI NIỆM OOP:
 * - Encapsulation: Private data với public methods
 * - Operator Overloading: Nạp chồng toán tử << để in
 * - Static member: Đếm tổng số sách
 * - Const correctness: Các method không thay đổi object được đánh dấu const
 */
class Book {
private:
  string bookId;        // Mã sách (ISBN)
  string title;         // Tên sách
  string author;        // Tác giả
  double price;         // Giá bán
  int stock;            // Số lượng trong kho
  static int bookCount; // Tổng số loại sách

public:
  // Constructor với default parameters
  Book(string id, string title, string author, double price, int stock = 0)
      : bookId(id), title(title), author(author), price(price), stock(stock) {
    bookCount++;
    cout << "  [Constructor] Book \"" << title << "\" được tạo" << endl;
  }

  // Destructor
  ~Book() {
    bookCount--;
    cout << "  [Destructor] Book \"" << title << "\" được hủy" << endl;
  }

  // Getters (const methods - không thay đổi object)
  string getBookId() const { return bookId; }
  string getTitle() const { return title; }
  string getAuthor() const { return author; }
  double getPrice() const { return price; }
  int getStock() const { return stock; }

  // Static getter
  static int getBookCount() { return bookCount; }

  // Setters với validation
  void setTitle(string newTitle) {
    if (!newTitle.empty()) {
      title = newTitle;
    }
  }

  void setAuthor(string newAuthor) {
    if (!newAuthor.empty()) {
      author = newAuthor;
    }
  }

  void setPrice(double newPrice) {
    if (newPrice > 0) {
      price = newPrice;
    }
  }

  void setStock(int newStock) {
    if (newStock >= 0) {
      stock = newStock;
    }
  }

  // Phương thức nghiệp vụ
  bool updateStock(int quantity) {
    // Thêm hoặc bớt sách trong kho
    if (stock + quantity >= 0) {
      stock += quantity;
      return true;
    }
    return false;
  }

  bool isInStock() const { return stock > 0; }

  // Tính giá sau khi áp dụng giảm giá
  double calculatePrice(double discount) const {
    return price * (1.0 - discount);
  }

  // Method để hiển thị thông tin
  void display() const {
    cout << left << setw(12) << bookId << setw(30) << title << setw(20)
         << author << right << setw(12) << fixed << setprecision(0) << price
         << setw(10) << stock << endl;
  }

  // Friend function declaration (để nạp chồng toán tử <<)
  friend ostream &operator<<(ostream &os, const Book &book);
};

// Khởi tạo static member
int Book::bookCount = 0;

// Operator Overloading: Nạp chồng toán tử << (Friend function)
// Cho phép sử dụng: cout << book;
ostream &operator<<(ostream &os, const Book &book) {
  os << "Sách [" << book.bookId << "] \"" << book.title
     << "\" - Tác giả: " << book.author << " - Giá: " << fixed
     << setprecision(0) << book.price << " VND - Tồn kho: " << book.stock;
  return os;
}

// =====================================================================================
// PHẦN 5: CLASS TRANSACTION (Thể hiện Composition)
// =====================================================================================

/*
 * Lớp Transaction: Quản lý giao dịch bán hàng
 *
 * KHÁI NIỆM OOP:
 * - Composition: Chứa pointers đến Customer và Book (has-a relationship)
 * - Encapsulation: Private data với controlled access
 */
class Transaction {
private:
  string transactionId; // Mã giao dịch
  Customer *customer;   // Con trỏ đến khách hàng (Composition)
  Book *book;           // Con trỏ đến sách (Composition)
  int quantity;         // Số lượng mua
  double finalPrice;    // Giá cuối cùng (sau giảm giá)
  string date;          // Ngày giao dịch

public:
  // Constructor
  Transaction(string id, Customer *cust, Book *bk, int qty)
      : transactionId(id), customer(cust), book(bk), quantity(qty) {
    // Tính giá cuối cùng dựa trên giảm giá của khách hàng
    double discount = customer->getDiscount();
    double pricePerBook = book->calculatePrice(discount);
    finalPrice = pricePerBook * quantity;

    // Lấy thời gian hiện tại
    time_t now = time(0);
    char *dt = ctime(&now);
    date = string(dt);
    date.pop_back(); // Xóa ký tự newline

    cout << "  [Constructor] Transaction " << id << " được tạo" << endl;
  }

  // Destructor
  ~Transaction() {
    cout << "  [Destructor] Transaction " << transactionId << " được hủy"
         << endl;
  }

  // Getters
  string getTransactionId() const { return transactionId; }
  Customer *getCustomer() const { return customer; }
  Book *getBook() const { return book; }
  int getQuantity() const { return quantity; }
  double getFinalPrice() const { return finalPrice; }
  string getDate() const { return date; }

  // Hiển thị thông tin giao dịch
  void display() const {
    cout << "\n╔═══════════════════════════════════════════════════════════════"
            "═╗\n";
    cout << "║              HÓA ĐƠN BÁN HÀNG - BOOKSTORE                      "
            "║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣"
            "\n";
    cout << "  Mã GD: " << transactionId << "\n";
    cout << "  Ngày: " << date << "\n";
    cout
        << "  ──────────────────────────────────────────────────────────────\n";
    cout << "  Khách hàng: " << customer->getName() << " ("
         << customer->getTypeString() << ")\n";
    cout << "  Sách: " << book->getTitle() << "\n";
    cout << "  Tác giả: " << book->getAuthor() << "\n";
    cout << "  Giá gốc: " << fixed << setprecision(0) << book->getPrice()
         << " VND\n";
    cout << "  Giảm giá: " << (customer->getDiscount() * 100) << "%\n";
    cout << "  Giá sau giảm: " << book->calculatePrice(customer->getDiscount())
         << " VND\n";
    cout << "  Số lượng: " << quantity << "\n";
    cout
        << "  ──────────────────────────────────────────────────────────────\n";
    cout << "  TỔNG TIỀN: " << finalPrice << " VND\n";
    cout << "╚════════════════════════════════════════════════════════════════╝"
            "\n";
  }
};

// =====================================================================================
// PHẦN 6: CLASS BOOKSTORE - MANAGER (Thể hiện Composition và CRUD)
// =====================================================================================

/*
 * Lớp BookStore: Quản lý toàn bộ hệ thống
 *
 * KHÁI NIỆM OOP:
 * - Composition: Chứa collections của Books, Customers, Transactions
 * - CRUD Operations: Create, Read, Update, Delete
 * - Memory Management: Quản lý dynamic memory với pointers
 * - Destructor: Giải phóng bộ nhớ để tránh memory leak
 */
class BookStore {
private:
  vector<Book *> books;               // Vector chứa con trỏ đến Book
  vector<Customer *> customers;       // Vector chứa con trỏ đến Customer
  vector<Transaction *> transactions; // Vector chứa con trỏ đến Transaction
  int nextTransactionId;              // ID cho giao dịch tiếp theo

public:
  // Constructor
  BookStore() : nextTransactionId(1) {
    cout << "\n╔══════════════════════════════════════════════════════════════╗"
            "\n";
    cout << "║        HỆ THỐNG QUẢN LÝ HIỆU SÁCH ĐƯỢC KHỞI TẠO             ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n"
            "\n";
  }

  // Destructor: QUAN TRỌNG - Giải phóng bộ nhớ động
  ~BookStore() {
    cout << "\n[Hệ thống đang đóng - Giải phóng bộ nhớ...]\n";

    // Xóa tất cả transactions
    for (Transaction *trans : transactions) {
      delete trans;
    }

    // Xóa tất cả books
    for (Book *book : books) {
      delete book;
    }

    // Xóa tất cả customers
    for (Customer *customer : customers) {
      delete customer;
    }

    cout << "[Đã giải phóng toàn bộ bộ nhớ]\n";
  }

  // ─────────────────────────────────────────────────────────────────────
  // CRUD OPERATIONS - BOOKS
  // ─────────────────────────────────────────────────────────────────────

  // CREATE: Thêm sách mới
  bool addBook(string id, string title, string author, double price,
               int stock) {
    // Kiểm tra xem sách đã tồn tại chưa
    if (findBookById(id) != nullptr) {
      cout << "❌ Lỗi: Sách với mã " << id << " đã tồn tại!\n";
      return false;
    }

    // Tạo đối tượng Book mới trên heap (dynamic memory)
    Book *newBook = new Book(id, title, author, price, stock);
    books.push_back(newBook);
    cout << "✅ Đã thêm sách thành công!\n";
    return true;
  }

  // READ: Tìm sách theo ID
  Book *findBookById(string id) {
    // Sử dụng algorithm STL
    auto it = find_if(books.begin(), books.end(),
                      [&id](Book *book) { return book->getBookId() == id; });

    return (it != books.end()) ? *it : nullptr;
  }

  // READ: Tìm kiếm sách theo từ khóa
  vector<Book *> searchBooks(string keyword) {
    vector<Book *> results;

    // Chuyển keyword về lowercase để tìm không phân biệt hoa thường
    transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);

    for (Book *book : books) {
      string title = book->getTitle();
      string author = book->getAuthor();

      // Chuyển về lowercase
      transform(title.begin(), title.end(), title.begin(), ::tolower);
      transform(author.begin(), author.end(), author.begin(), ::tolower);

      // Tìm kiếm trong title hoặc author
      if (title.find(keyword) != string::npos ||
          author.find(keyword) != string::npos) {
        results.push_back(book);
      }
    }

    return results;
  }

  // UPDATE: Cập nhật thông tin sách
  bool updateBook(string id, string title, string author, double price,
                  int stock) {
    Book *book = findBookById(id);
    if (book == nullptr) {
      cout << "❌ Không tìm thấy sách với mã: " << id << endl;
      return false;
    }

    // Cập nhật thông tin
    book->setTitle(title);
    book->setAuthor(author);
    book->setPrice(price);
    book->setStock(stock);

    cout << "✅ Đã cập nhật thông tin sách!\n";
    return true;
  }

  // DELETE: Xóa sách
  bool deleteBook(string id) {
    // Tìm iterator của book cần xóa
    auto it = find_if(books.begin(), books.end(),
                      [&id](Book *book) { return book->getBookId() == id; });

    if (it == books.end()) {
      cout << "❌ Không tìm thấy sách với mã: " << id << endl;
      return false;
    }

    // Giải phóng bộ nhớ và xóa khỏi vector
    delete *it;
    books.erase(it);

    cout << "✅ Đã xóa sách thành công!\n";
    return true;
  }

  // Hiển thị tất cả sách
  void displayAllBooks() const {
    if (books.empty()) {
      cout << "📚 Chưa có sách nào trong hệ thống.\n";
      return;
    }

    cout << "\n╔═══════════════════════════════════════════════════════════════"
            "════════════════╗\n";
    cout << "║                           DANH SÁCH TẤT CẢ SÁCH                 "
            "              ║\n";
    cout << "╠═════════════════════════════════════════════════════════════════"
            "══════════════╣\n";
    cout << left << setw(12) << "Mã sách" << setw(30) << "Tên sách" << setw(20)
         << "Tác giả" << right << setw(12) << "Giá (VND)" << setw(10)
         << "Tồn kho" << endl;
    cout << "──────────────────────────────────────────────────────────────────"
            "───────────────\n";

    for (const Book *book : books) {
      book->display();
    }

    cout << "╚═════════════════════════════════════════════════════════════════"
            "══════════════╝\n";
  }

  // ─────────────────────────────────────────────────────────────────────
  // CRUD OPERATIONS - CUSTOMERS
  // ─────────────────────────────────────────────────────────────────────

  // CREATE: Thêm khách hàng mới
  bool addCustomer(string id, string name, string phone,
                   CustomerType type = REGULAR) {
    if (findCustomerById(id) != nullptr) {
      cout << "❌ Lỗi: Khách hàng với mã " << id << " đã tồn tại!\n";
      return false;
    }

    Customer *newCustomer = new Customer(id, name, phone, type);
    customers.push_back(newCustomer);
    cout << "✅ Đã thêm khách hàng thành công!\n";
    return true;
  }

  // READ: Tìm khách hàng theo ID
  Customer *findCustomerById(string id) {
    auto it = find_if(customers.begin(), customers.end(),
                      [&id](Customer *cust) { return cust->getId() == id; });

    return (it != customers.end()) ? *it : nullptr;
  }

  // READ: Tìm kiếm khách hàng
  vector<Customer *> searchCustomers(string keyword) {
    vector<Customer *> results;
    transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);

    for (Customer *customer : customers) {
      string name = customer->getName();
      string id = customer->getId();

      transform(name.begin(), name.end(), name.begin(), ::tolower);
      transform(id.begin(), id.end(), id.begin(), ::tolower);

      if (name.find(keyword) != string::npos ||
          id.find(keyword) != string::npos) {
        results.push_back(customer);
      }
    }

    return results;
  }

  // UPDATE: Cập nhật thông tin khách hàng
  bool updateCustomer(string id, string name, string phone, CustomerType type) {
    Customer *customer = findCustomerById(id);
    if (customer == nullptr) {
      cout << "❌ Không tìm thấy khách hàng với mã: " << id << endl;
      return false;
    }

    customer->setName(name);
    customer->setPhone(phone);
    customer->setType(type);

    cout << "✅ Đã cập nhật thông tin khách hàng!\n";
    return true;
  }

  // DELETE: Xóa khách hàng
  bool deleteCustomer(string id) {
    auto it = find_if(customers.begin(), customers.end(),
                      [&id](Customer *cust) { return cust->getId() == id; });

    if (it == customers.end()) {
      cout << "❌ Không tìm thấy khách hàng với mã: " << id << endl;
      return false;
    }

    delete *it;
    customers.erase(it);

    cout << "✅ Đã xóa khách hàng thành công!\n";
    return true;
  }

  // Hiển thị tất cả khách hàng
  void displayAllCustomers() const {
    if (customers.empty()) {
      cout << "👥 Chưa có khách hàng nào trong hệ thống.\n";
      return;
    }

    cout << "\n╔═══════════════════════════════════════════════════════════════"
            "════════════════════╗\n";
    cout << "║                         DANH SÁCH TẤT CẢ KHÁCH HÀNG             "
            "                  ║\n";
    cout << "╠═════════════════════════════════════════════════════════════════"
            "══════════════════╣\n";

    for (const Customer *customer : customers) {
      cout << "  ";
      customer->display();
      cout << endl;
    }

    cout << "╚═════════════════════════════════════════════════════════════════"
            "══════════════════╝\n";
  }

  // ─────────────────────────────────────────────────────────────────────
  // BUSINESS LOGIC - SALES TRANSACTIONS
  // ─────────────────────────────────────────────────────────────────────

  // Xử lý giao dịch bán hàng (Áp dụng Polymorphism)
  bool processSale(string customerId, string bookId, int quantity) {
    // Tìm khách hàng
    Customer *customer = findCustomerById(customerId);
    if (customer == nullptr) {
      cout << "❌ Không tìm thấy khách hàng!\n";
      return false;
    }

    // Tìm sách
    Book *book = findBookById(bookId);
    if (book == nullptr) {
      cout << "❌ Không tìm thấy sách!\n";
      return false;
    }

    // Kiểm tra tồn kho
    if (book->getStock() < quantity) {
      cout << "❌ Không đủ sách trong kho! (Còn " << book->getStock()
           << " cuốn)\n";
      return false;
    }

    // Tạo mã giao dịch
    string transId = "T" + to_string(nextTransactionId++);

    // Tạo giao dịch mới
    Transaction *trans = new Transaction(transId, customer, book, quantity);
    transactions.push_back(trans);

    // Cập nhật tồn kho
    book->updateStock(-quantity);

    // Cập nhật tổng chi tiêu của khách hàng (có thể tự động nâng cấp VIP)
    customer->addToSpent(trans->getFinalPrice());

    // Hiển thị hóa đơn
    trans->display();

    return true;
  }

  // Hiển thị tất cả giao dịch
  void displayAllTransactions() const {
    if (transactions.empty()) {
      cout << "📋 Chưa có giao dịch nào.\n";
      return;
    }

    cout << "\n╔═══════════════════════════════════════════════════════════════"
            "════════════════════╗\n";
    cout << "║                         DANH SÁCH TẤT CẢ GIAO DỊCH              "
            "                  ║\n";
    cout << "╠═════════════════════════════════════════════════════════════════"
            "══════════════════╣\n";

    for (const Transaction *trans : transactions) {
      cout << "  GD: " << trans->getTransactionId()
           << " | KH: " << trans->getCustomer()->getName()
           << " | Sách: " << trans->getBook()->getTitle()
           << " | SL: " << trans->getQuantity() << " | Thành tiền: " << fixed
           << setprecision(0) << trans->getFinalPrice() << " VND\n";
    }

    cout << "╚═════════════════════════════════════════════════════════════════"
            "══════════════════╝\n";
  }

  // ─────────────────────────────────────────────────────────────────────
  // STATISTICS & ANALYTICS
  // ─────────────────────────────────────────────────────────────────────

  // Tính tổng doanh thu
  double getTotalRevenue() const {
    double total = 0;
    for (const Transaction *trans : transactions) {
      total += trans->getFinalPrice();
    }
    return total;
  }

  // Tìm khách hàng chi tiêu nhiều nhất
  Customer *getMostValuableCustomer() const {
    if (customers.empty())
      return nullptr;

    Customer *mvp = customers[0];
    for (Customer *customer : customers) {
      if (customer->getTotalSpent() > mvp->getTotalSpent()) {
        mvp = customer;
      }
    }

    return mvp;
  }

  // Tìm sách bán chạy nhất
  Book *getBestSellingBook() const {
    if (books.empty())
      return nullptr;

    // Map để đếm số lượng bán của mỗi sách
    vector<pair<Book *, int>> salesCount;

    for (Book *book : books) {
      int count = 0;
      for (const Transaction *trans : transactions) {
        if (trans->getBook()->getBookId() == book->getBookId()) {
          count += trans->getQuantity();
        }
      }
      salesCount.push_back(make_pair(book, count));
    }

    // Tìm sách có số lượng bán cao nhất
    auto maxIt =
        max_element(salesCount.begin(), salesCount.end(),
                    [](const pair<Book *, int> &a, const pair<Book *, int> &b) {
                      return a.second < b.second;
                    });

    return (maxIt != salesCount.end()) ? maxIt->first : nullptr;
  }

  // Hiển thị báo cáo thống kê
  void displayStatistics() const {
    cout << "\n╔═══════════════════════════════════════════════════════════════"
            "╗\n";
    cout << "║                    BÁO CÁO THỐNG KÊ                           "
            "║\n";
    cout << "╠═══════════════════════════════════════════════════════════════╣"
            "\n";

    cout << "  📚 Tổng số loại sách: " << books.size() << endl;
    cout << "  👥 Tổng số khách hàng: " << customers.size() << endl;
    cout << "  📋 Tổng số giao dịch: " << transactions.size() << endl;
    cout << "  💰 Tổng doanh thu: " << fixed << setprecision(0)
         << getTotalRevenue() << " VND\n";

    Customer *mvp = getMostValuableCustomer();
    if (mvp != nullptr) {
      cout << "  🏆 Khách hàng VIP nhất: " << mvp->getName()
           << " (Đã chi: " << mvp->getTotalSpent() << " VND)\n";
    }

    Book *bestSeller = getBestSellingBook();
    if (bestSeller != nullptr) {
      cout << "  📖 Sách bán chạy nhất: " << bestSeller->getTitle() << endl;
    }

    cout << "  ℹ️  Static counter - Books: " << Book::getBookCount()
         << ", Customers: " << Customer::getCustomerCount() << endl;

    cout << "╚═══════════════════════════════════════════════════════════════╝"
            "\n";
  }
};

// =====================================================================================
// PHẦN 7: MAIN FUNCTION VÀ USER INTERFACE
// =====================================================================================

// Hàm hiển thị menu chính
void displayMenu() {
  cout << "\n";
  cout
      << "╔════════════════════════════════════════════════════════════════╗\n";
  cout << "║          HỆ THỐNG QUẢN LÝ HIỆU SÁCH - MENU CHÍNH              ║\n";
  cout
      << "╠════════════════════════════════════════════════════════════════╣\n";
  cout
      << "║  1. Quản lý sách                                               ║\n";
  cout
      << "║  2. Quản lý khách hàng                                         ║\n";
  cout
      << "║  3. Thực hiện giao dịch bán hàng                               ║\n";
  cout
      << "║  4. Xem thống kê                                               ║\n";
  cout
      << "║  5. Hiển thị tất cả dữ liệu                                    ║\n";
  cout
      << "║  0. Thoát                                                      ║\n";
  cout
      << "╚════════════════════════════════════════════════════════════════╝\n";
  cout << "Nhập lựa chọn: ";
}

// Hàm menu quản lý sách
void bookMenu(BookStore &store) {
  int choice;
  do {
    cout << "\n--- QUẢN LÝ SÁCH ---\n";
    cout << "1. Thêm sách mới\n";
    cout << "2. Tìm kiếm sách\n";
    cout << "3. Cập nhật sách\n";
    cout << "4. Xóa sách\n";
    cout << "5. Hiển thị tất cả sách\n";
    cout << "0. Quay lại\n";
    cout << "Chọn: ";
    cin >> choice;
    cin.ignore();

    switch (choice) {
    case 1: {
      string id, title, author;
      double price;
      int stock;

      cout << "Nhập mã sách: ";
      getline(cin, id);
      cout << "Nhập tên sách: ";
      getline(cin, title);
      cout << "Nhập tác giả: ";
      getline(cin, author);
      cout << "Nhập giá: ";
      cin >> price;
      cout << "Nhập số lượng: ";
      cin >> stock;

      store.addBook(id, title, author, price, stock);
      break;
    }
    case 2: {
      string keyword;
      cout << "Nhập từ khóa tìm kiếm: ";
      getline(cin, keyword);

      vector<Book *> results = store.searchBooks(keyword);
      if (results.empty()) {
        cout << "❌ Không tìm thấy sách nào!\n";
      } else {
        cout << "\n✅ Tìm thấy " << results.size() << " kết quả:\n";
        for (Book *book : results) {
          cout << "  " << *book << endl;
        }
      }
      break;
    }
    case 3: {
      string id, title, author;
      double price;
      int stock;

      cout << "Nhập mã sách cần cập nhật: ";
      getline(cin, id);
      cout << "Nhập tên mới: ";
      getline(cin, title);
      cout << "Nhập tác giả mới: ";
      getline(cin, author);
      cout << "Nhập giá mới: ";
      cin >> price;
      cout << "Nhập số lượng mới: ";
      cin >> stock;

      store.updateBook(id, title, author, price, stock);
      break;
    }
    case 4: {
      string id;
      cout << "Nhập mã sách cần xóa: ";
      getline(cin, id);
      store.deleteBook(id);
      break;
    }
    case 5:
      store.displayAllBooks();
      break;
    }
  } while (choice != 0);
}

// Hàm menu quản lý khách hàng
void customerMenu(BookStore &store) {
  int choice;
  do {
    cout << "\n--- QUẢN LÝ KHÁCH HÀNG ---\n";
    cout << "1. Thêm khách hàng mới\n";
    cout << "2. Tìm kiếm khách hàng\n";
    cout << "3. Cập nhật khách hàng\n";
    cout << "4. Xóa khách hàng\n";
    cout << "5. Hiển thị tất cả khách hàng\n";
    cout << "0. Quay lại\n";
    cout << "Chọn: ";
    cin >> choice;
    cin.ignore();

    switch (choice) {
    case 1: {
      string id, name, phone;
      int typeInt;

      cout << "Nhập mã khách hàng: ";
      getline(cin, id);
      cout << "Nhập tên: ";
      getline(cin, name);
      cout << "Nhập SĐT: ";
      getline(cin, phone);
      cout << "Loại khách hàng (0=Thường, 1=VIP): ";
      cin >> typeInt;

      CustomerType type = (typeInt == 1) ? VIP : REGULAR;
      store.addCustomer(id, name, phone, type);
      break;
    }
    case 2: {
      string keyword;
      cout << "Nhập từ khóa tìm kiếm: ";
      getline(cin, keyword);

      vector<Customer *> results = store.searchCustomers(keyword);
      if (results.empty()) {
        cout << "❌ Không tìm thấy khách hàng nào!\n";
      } else {
        cout << "\n✅ Tìm thấy " << results.size() << " kết quả:\n";
        for (Customer *cust : results) {
          cout << "  ";
          cust->display();
          cout << endl;
        }
      }
      break;
    }
    case 3: {
      string id, name, phone;
      int typeInt;

      cout << "Nhập mã khách hàng cần cập nhật: ";
      getline(cin, id);
      cout << "Nhập tên mới: ";
      getline(cin, name);
      cout << "Nhập SĐT mới: ";
      getline(cin, phone);
      cout << "Loại mới (0=Thường, 1=VIP): ";
      cin >> typeInt;

      CustomerType type = (typeInt == 1) ? VIP : REGULAR;
      store.updateCustomer(id, name, phone, type);
      break;
    }
    case 4: {
      string id;
      cout << "Nhập mã khách hàng cần xóa: ";
      getline(cin, id);
      store.deleteCustomer(id);
      break;
    }
    case 5:
      store.displayAllCustomers();
      break;
    }
  } while (choice != 0);
}

// Hàm chính với demo data
int main() {
  // Tạo đối tượng BookStore
  BookStore store;

  cout << "\n🎯 Đang tạo dữ liệu mẫu để demo...\n\n";

  // Thêm một số sách mẫu
  store.addBook("B001", "Lập trình C++ hiện đại", "Bjarne Stroustrup", 350000,
                10);
  store.addBook("B002", "Clean Code", "Robert C. Martin", 280000, 15);
  store.addBook("B003", "Design Patterns", "Gang of Four", 420000, 8);
  store.addBook("B004", "Effective C++", "Scott Meyers", 320000, 12);
  store.addBook("B005", "The Pragmatic Programmer", "Hunt & Thomas", 380000, 6);

  cout << "\n";

  // Thêm một số khách hàng mẫu
  store.addCustomer("C001", "Nguyễn Văn An", "0901234567", REGULAR);
  store.addCustomer("C002", "Trần Thị Bình", "0912345678", VIP);
  store.addCustomer("C003", "Lê Văn Cường", "0923456789", REGULAR);

  cout << "\n";

  // Thực hiện một số giao dịch demo
  cout << "🛒 Thực hiện giao dịch demo...\n\n";
  store.processSale("C001", "B001", 2); // Khách thường mua 2 cuốn
  store.processSale("C002", "B002", 3); // Khách VIP mua 3 cuốn
  store.processSale("C001", "B003", 1); // Khách thường mua thêm

  // Hiển thị menu chính
  int choice;
  do {
    displayMenu();
    cin >> choice;
    cin.ignore();

    switch (choice) {
    case 1:
      bookMenu(store);
      break;
    case 2:
      customerMenu(store);
      break;
    case 3: {
      string customerId, bookId;
      int quantity;

      cout << "\n--- THỰC HIỆN GIAO DỊCH ---\n";
      cout << "Mã khách hàng: ";
      getline(cin, customerId);
      cout << "Mã sách: ";
      getline(cin, bookId);
      cout << "Số lượng: ";
      cin >> quantity;

      store.processSale(customerId, bookId, quantity);
      break;
    }
    case 4:
      store.displayStatistics();
      break;
    case 5:
      store.displayAllBooks();
      store.displayAllCustomers();
      store.displayAllTransactions();
      break;
    case 0:
      cout << "\n👋 Cảm ơn bạn đã sử dụng hệ thống!\n";
      break;
    default:
      cout << "❌ Lựa chọn không hợp lệ!\n";
    }
  } while (choice != 0);

  // Khi kết thúc main, destructor của BookStore sẽ tự động được gọi
  // và giải phóng toàn bộ bộ nhớ động
  return 0;
}

/*
 * =====================================================================================
 * KẾT LUẬN VÀ ĐÁNH GIÁ
 * =====================================================================================
 *
 * Chương trình này đã áp dụng đầy đủ các khái niệm OOP quan trọng:
 *
 * 1. ENCAPSULATION (Đóng gói):
 *    - Tất cả các thuộc tính đều private/protected
 *    - Truy cập thông qua getters/setters với validation
 *
 * 2. INHERITANCE (Kế thừa):
 *    - Customer kế thừa từ Person
 *    - Sử dụng protected members để lớp con truy cập
 *
 * 3. POLYMORPHISM (Đa hình):
 *    - Virtual functions (getDiscount, display)
 *    - Override methods trong lớp con
 *    - Runtime polymorphism với pointers
 *
 * 4. ABSTRACTION (Trừu tượng):
 *    - Person là abstract class với pure virtual function
 *    - Không thể tạo object Person trực tiếp
 *
 * 5. COMPOSITION (Kết hợp):
 *    - BookStore chứa collections của Books, Customers, Transactions
 *    - Transaction chứa pointers đến Customer và Book
 *
 * 6. STATIC MEMBERS:
 *    - Đếm số lượng Books và Customers
 *    - Truy cập mà không cần object
 *
 * 7. OPERATOR OVERLOADING:
 *    - Nạp chồng toán tử << để in Book
 *    - Sử dụng friend function
 *
 * 8. MEMORY MANAGEMENT:
 *    - Dynamic memory allocation với new
 *    - Giải phóng bộ nhớ trong destructor với delete
 *    - Tránh memory leaks
 *
 * 9. CONST CORRECTNESS:
 *    - Methods không thay đổi object được đánh dấu const
 *    - Tham số const reference để tối ưu performance
 *
 * 10. STL USAGE:
 *     - vector, algorithm, find_if, transform
 *     - Lambda expressions
 *
 * =====================================================================================
 */
