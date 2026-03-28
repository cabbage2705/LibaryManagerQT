#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include "Book.h"
#include "BorrowRecord.h"
#include "User.h"
#include <QString>
#include <memory>
#include <vector>

class LibraryManager {
private:
  std::vector<std::unique_ptr<Book>> books;
  std::vector<std::unique_ptr<User>> users;
  std::vector<std::unique_ptr<BorrowRecord>> records;

  int nextRecordId;

public:
  LibraryManager();
  ~LibraryManager() = default;

  // Các thao tác với sách
  bool addBook(const QString &isbn, const QString &title, const QString &author,
               int year, int quantity);
  bool updateBook(const QString &isbn, const QString &title,
                  const QString &author, int year, int quantity);
  bool deleteBook(const QString &isbn);
  Book *findBookByISBN(const QString &isbn);
  QList<Book *> searchBooks(const QString &keyword);
  QList<Book *> getAllBooks();

  // Các thao tác với người dùng
  bool addUser(const QString &id, const QString &name, const QString &phone,
               const QString &type);
  bool updateUser(const QString &id, const QString &name, const QString &phone,
                  const QString &type);
  bool deleteUser(const QString &id);
  User *findUserById(const QString &id);
  QList<User *> searchUsers(const QString &keyword);
  QList<User *> getAllUsers();

  // Các thao tác mượn/trả
  QString borrowBook(const QString &userId, const QString &bookIsbn);
  QString returnBook(const QString &recordId);
  int getUserBorrowCount(const QString &userId);
  QList<BorrowRecord *> getActiveRecords();
  QList<BorrowRecord *> getAllRecords();

  // Thống kê
  int getTotalBookTitles() const { return books.size(); }
  int getTotalBookCopies() const;
  int getCurrentlyBorrowed() const;
  int getOverdueCount() const;
  double getTotalFinesCollected() const;

  // Lưu trữ dữ liệu
  bool loadFromFiles();
  bool saveToFiles();

private:
  bool loadBooks(const QString &filename);
  bool loadUsers(const QString &filename);
  bool loadRecords(const QString &filename);
  bool saveBooks(const QString &filename);
  bool saveUsers(const QString &filename);
  bool saveRecords(const QString &filename);
};

#endif // LIBRARYMANAGER_H
