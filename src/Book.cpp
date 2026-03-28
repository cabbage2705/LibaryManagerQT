#include "Book.h"
#include <QStringList>

Book::Book(const QString &isbn, const QString &title, const QString &author,
           int year, int quantity)
    : isbn(isbn), title(title), author(author), year(year), quantity(quantity),
      available(quantity) {}

void Book::setQuantity(int newQty) {
  int diff = newQty - quantity;
  quantity = newQty;
  available += diff;
  if (available < 0)
    available = 0;
}

bool Book::borrowBook() {
  if (available > 0) {
    available--;
    return true;
  }
  return false;
}

void Book::returnBook() {
  if (available < quantity) {
    available++;
  }
}

bool Book::isValidYear(int year) { return year >= 1000 && year <= 2100; }

QString Book::toString() const {
  return QString("%1|%2|%3|%4|%5|%6")
      .arg(isbn)
      .arg(title)
      .arg(author)
      .arg(year)
      .arg(quantity)
      .arg(available);
}

Book *Book::fromString(const QString &line) {
  QStringList parts = line.split('|');
  if (parts.size() != 6) {
    return nullptr;
  }

  QString isbn = parts[0];
  QString title = parts[1];
  QString author = parts[2];
  int year = parts[3].toInt();
  int quantity = parts[4].toInt();
  int available = parts[5].toInt();

  Book *book = new Book(isbn, title, author, year, quantity);
  book->available = available;

  return book;
}
