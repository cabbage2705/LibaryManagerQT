#include "LibraryManager.h"
#include <QDate>
#include <QDir>
#include <QFile>
#include <QTextStream>

LibraryManager::LibraryManager() : nextRecordId(1) {}

// Cac thao tac voi sach

bool LibraryManager::addBook(const QString &isbn, const QString &title,
                             const QString &author, int year, int quantity) {
  // Kiem tra xem sach da ton tai chua
  if (findBookByISBN(isbn) != nullptr) {
    return false;
  }

  // Xac thuc nam xuat ban
  if (!Book::isValidYear(year)) {
    return false;
  }

  if (quantity < 0) {
    return false;
  }

  books.push_back(std::make_unique<Book>(isbn, title, author, year, quantity));
  saveToFiles();
  return true;
}

bool LibraryManager::updateBook(const QString &isbn, const QString &title,
                                const QString &author, int year, int quantity) {
  Book *book = findBookByISBN(isbn);
  if (book == nullptr) {
    return false;
  }

  if (!Book::isValidYear(year)) {
    return false;
  }

  if (quantity < 0) {
    return false;
  }

  book->setTitle(title);
  book->setAuthor(author);
  book->setYear(year);
  book->setQuantity(quantity);

  saveToFiles();
  return true;
}

bool LibraryManager::deleteBook(const QString &isbn) {
  for (int i = 0; i < books.size(); ++i) {
    if (books[i]->getIsbn() == isbn) {
      // Kiem tra xem sach co dang duoc muon khong
      for (const auto &record : records) {
        if (record->getBookIsbn() == isbn && record->getStatus() == "Active") {
          return false; // Khong the xoa sach dang duoc muon
        }
      }

      books.erase(books.begin() + i);
      saveToFiles();
      return true;
    }
  }
  return false;
}

Book *LibraryManager::findBookByISBN(const QString &isbn) {
  for (const auto &book : books) {
    if (book->getIsbn() == isbn) {
      return book.get();
    }
  }
  return nullptr;
}

QList<Book *> LibraryManager::searchBooks(const QString &keyword) {
  QList<Book *> results;
  QString lowerKeyword = keyword.toLower();

  for (const auto &book : books) {
    if (book->getTitle().toLower().contains(lowerKeyword) ||
        book->getAuthor().toLower().contains(lowerKeyword) ||
        book->getIsbn().toLower().contains(lowerKeyword)) {
      results.append(book.get());
    }
  }

  return results;
}

QList<Book *> LibraryManager::getAllBooks() {
  QList<Book *> result;
  for (const auto &book : books) {
    result.append(book.get());
  }
  return result;
}

// Cac thao tac voi nguoi dung

QList<User *> LibraryManager::searchUsers(const QString &keyword) {
  QList<User *> results;
  QString lowerKeyword = keyword.toLower();

  for (const auto &user : users) {
    if (user->getId().toLower().contains(lowerKeyword) ||
        user->getName().toLower().contains(lowerKeyword) ||
        user->getPhone().toLower().contains(lowerKeyword)) {
      results.append(user.get());
    }
  }

  return results;
}

bool LibraryManager::addUser(const QString &id, const QString &name,
                             const QString &phone, const QString &type) {
  // Kiem tra xem nguoi dung da ton tai chua
  if (findUserById(id) != nullptr) {
    return false;
  }

  // Xac thuc loai nguoi dung
  if (type != "Student" && type != "Lecturer") {
    return false;
  }

  users.push_back(std::make_unique<User>(id, name, phone, type));
  saveToFiles();
  return true;
}

bool LibraryManager::updateUser(const QString &id, const QString &name,
                                const QString &phone, const QString &type) {
  User *user = findUserById(id);
  if (user == nullptr) {
    return false;
  }

  // Xac thuc loai nguoi dung
  if (type != "Student" && type != "Lecturer") {
    return false;
  }

  user->setName(name);
  user->setPhone(phone);

  saveToFiles();
  return true;
}

bool LibraryManager::deleteUser(const QString &id) {
  for (int i = 0; i < users.size(); ++i) {
    if (users[i]->getId() == id) {
      // Kiem tra xem nguoi dung co phieu muon dang hoat dong khong
      for (const auto &record : records) {
        if (record->getUserId() == id && record->getStatus() == "Active") {
          return false; // Khong the xoa nguoi dung dang co phieu muon hoat dong
        }
      }

      users.erase(users.begin() + i);
      saveToFiles();
      return true;
    }
  }
  return false;
}

User *LibraryManager::findUserById(const QString &id) {
  for (const auto &user : users) {
    if (user->getId() == id) {
      return user.get();
    }
  }
  return nullptr;
}

QList<User *> LibraryManager::getAllUsers() {
  QList<User *> result;
  for (const auto &user : users) {
    result.append(user.get());
  }
  return result;
}

// Cac thao tac muon/tra

int LibraryManager::getUserBorrowCount(const QString &userId) {
  int count = 0;
  for (const auto &record : records) {
    if (record->getUserId() == userId && record->getStatus() == "Active") {
      count++;
    }
  }
  return count;
}

QString LibraryManager::borrowBook(const QString &userId,
                                   const QString &bookIsbn) {
  User *user = findUserById(userId);
  if (user == nullptr) {
    return "Error: User not found";
  }

  Book *book = findBookByISBN(bookIsbn);
  if (book == nullptr) {
    return "Error: Book not found";
  }

  // Kiem tra xem sach co san khong
  if (!book->isAvailable()) {
    return "Error: Book is not available";
  }

  // Kiem tra gioi han muon cua nguoi dung
  int currentBorrows = getUserBorrowCount(userId);
  if (currentBorrows >= user->getMaxBooksAllowed()) {
    return QString("Error: User has reached maximum borrow limit (%1 books)")
        .arg(user->getMaxBooksAllowed());
  }

  // Muon sach
  if (!book->borrowBook()) {
    return "Error: Failed to borrow book";
  }

  // Tao phieu muon
  QDate borrowDate = QDate::currentDate();
  QDate dueDate = borrowDate.addDays(user->getLoanPeriodDays());
  QString recordId = QString::number(nextRecordId++);

  records.push_back(std::make_unique<BorrowRecord>(recordId, userId, bookIsbn,
                                                   borrowDate, dueDate));

  saveToFiles();
  return QString("Success: Book borrowed. Due date: %1")
      .arg(dueDate.toString("yyyy-MM-dd"));
}

QString LibraryManager::returnBook(const QString &recordId) {
  BorrowRecord *record = nullptr;

  for (const auto &r : records) {
    if (r->getRecordId() == recordId && r->getStatus() == "Active") {
      record = r.get();
      break;
    }
  }

  if (record == nullptr) {
    return "Error: Active borrow record not found";
  }

  // Lay thong tin nguoi dung va sach
  User *user = findUserById(record->getUserId());
  Book *book = findBookByISBN(record->getBookIsbn());

  if (user == nullptr || book == nullptr) {
    return "Error: User or Book not found";
  }

  // Tra sach
  book->returnBook();

  // Tinh phi phat va danh dau da tra
  QDate returnDate = QDate::currentDate();
  record->markAsReturned(returnDate);

  double fine = record->getFineAmount();
  if (fine > 0) {
    user->addFine(fine);
  }

  saveToFiles();

  if (fine > 0) {
    return QString("Success: Book returned. Fine: %1 VND").arg(fine);
  } else {
    return "Success: Book returned on time. No fine.";
  }
}

QList<BorrowRecord *> LibraryManager::getActiveRecords() {
  QList<BorrowRecord *> result;
  for (const auto &record : records) {
    if (record->getStatus() == "Active") {
      result.append(record.get());
    }
  }
  return result;
}

QList<BorrowRecord *> LibraryManager::getAllRecords() {
  QList<BorrowRecord *> result;
  for (const auto &record : records) {
    result.append(record.get());
  }
  return result;
}

// Thong ke

int LibraryManager::getTotalBookCopies() const {
  int total = 0;
  for (const auto &book : books) {
    total += book->getQuantity();
  }
  return total;
}

int LibraryManager::getCurrentlyBorrowed() const {
  int count = 0;
  for (const auto &record : records) {
    if (record->getStatus() == "Active") {
      count++;
    }
  }
  return count;
}

int LibraryManager::getOverdueCount() const {
  int count = 0;
  for (const auto &record : records) {
    if (record->getStatus() == "Active" && record->isOverdue()) {
      count++;
    }
  }
  return count;
}

double LibraryManager::getTotalFinesCollected() const {
  double total = 0.0;
  for (const auto &user : users) {
    total += user->getUnpaidFines();
  }
  return total;
}

// Luu tru du lieu

bool LibraryManager::loadFromFiles() {
  QDir dataDir("data");
  if (!dataDir.exists()) {
    dataDir.mkpath(".");
  }

  loadBooks("data/books.txt");
  loadUsers("data/users.txt");
  loadRecords("data/records.txt");

  return true;
}

bool LibraryManager::saveToFiles() {
  QDir dataDir("data");
  if (!dataDir.exists()) {
    dataDir.mkpath(".");
  }

  saveBooks("data/books.txt");
  saveUsers("data/users.txt");
  saveRecords("data/records.txt");

  return true;
}

bool LibraryManager::loadBooks(const QString &filename) {
  QFile file(filename);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return false;
  }

  books.clear();
  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  while (!in.atEnd()) {
    QString line = in.readLine().trimmed();
    if (line.isEmpty())
      continue;

    Book *book = Book::fromString(line);
    if (book != nullptr) {
      books.push_back(std::unique_ptr<Book>(book));
    }
  }

  file.close();
  return true;
}

bool LibraryManager::loadUsers(const QString &filename) {
  QFile file(filename);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return false;
  }

  users.clear();
  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  while (!in.atEnd()) {
    QString line = in.readLine().trimmed();
    if (line.isEmpty())
      continue;

    User *user = User::fromString(line);
    if (user != nullptr) {
      users.push_back(std::unique_ptr<User>(user));
    }
  }

  file.close();
  return true;
}

bool LibraryManager::loadRecords(const QString &filename) {
  QFile file(filename);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return false;
  }

  records.clear();
  nextRecordId = 1;

  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  while (!in.atEnd()) {
    QString line = in.readLine().trimmed();
    if (line.isEmpty())
      continue;

    BorrowRecord *record = BorrowRecord::fromString(line);
    if (record != nullptr) {
      records.push_back(std::unique_ptr<BorrowRecord>(record));

      // Cap nhat ID phieu muon tiep theo
      int recordIdNum = record->getRecordId().toInt();
      if (recordIdNum >= nextRecordId) {
        nextRecordId = recordIdNum + 1;
      }
    }
  }

  file.close();
  return true;
}

bool LibraryManager::saveBooks(const QString &filename) {
  QFile file(filename);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return false;
  }

  QTextStream out(&file);
  out.setEncoding(QStringConverter::Utf8);

  for (const auto &book : books) {
    out << book->toString() << "\n";
  }

  file.close();
  return true;
}

bool LibraryManager::saveUsers(const QString &filename) {
  QFile file(filename);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return false;
  }

  QTextStream out(&file);
  out.setEncoding(QStringConverter::Utf8);

  for (const auto &user : users) {
    out << user->toString() << "\n";
  }

  file.close();
  return true;
}

bool LibraryManager::saveRecords(const QString &filename) {
  QFile file(filename);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return false;
  }

  QTextStream out(&file);
  out.setEncoding(QStringConverter::Utf8);

  for (const auto &record : records) {
    out << record->toString() << "\n";
  }

  file.close();
  return true;
}
