#ifndef BOOK_H
#define BOOK_H

#include <QString>

class Book {
private:
  QString isbn;
  QString title;
  QString author;
  int year;
  int quantity;
  int available;

public:
  Book(const QString &isbn, const QString &title, const QString &author,
       int year, int quantity);

  // Getters (Hàm lấy giá trị)
  QString getIsbn() const { return isbn; }
  QString getTitle() const { return title; }
  QString getAuthor() const { return author; }
  int getYear() const { return year; }
  int getQuantity() const { return quantity; }
  int getAvailable() const { return available; }

  // Setters (Hàm đặt giá trị)
  void setTitle(const QString &newTitle) { title = newTitle; }
  void setAuthor(const QString &newAuthor) { author = newAuthor; }
  void setYear(int newYear) { year = newYear; }
  void setQuantity(int newQty);

  // Quản lý sách
  bool borrowBook();
  void returnBook();
  bool isAvailable() const { return available > 0; }

  // Xác thực
  static bool isValidYear(int year);

  // Chuyển đổi dữ liệu
  QString toString() const;
  static Book *fromString(const QString &line);
};

#endif // BOOK_H
