#include "BorrowRecord.h"
#include <QStringList>

BorrowRecord::BorrowRecord(const QString &recordId, const QString &userId,
                           const QString &bookIsbn, const QDate &borrowDate,
                           const QDate &dueDate)
    : recordId(recordId), userId(userId), bookIsbn(bookIsbn),
      borrowDate(borrowDate), dueDate(dueDate), fineAmount(0.0),
      status("Active") {}

bool BorrowRecord::isOverdue() const {
  if (status == "Returned") {
    return false;
  }
  return QDate::currentDate() > dueDate;
}

double BorrowRecord::calculateFine(const QDate &returnDate) {
  if (returnDate <= dueDate) {
    return 0.0;
  }

  int daysLate = dueDate.daysTo(returnDate);
  return daysLate * 2000.0; // 2000 VND per day
}

void BorrowRecord::markAsReturned(const QDate &returnDate) {
  this->returnDate = returnDate;
  this->fineAmount = calculateFine(returnDate);
  this->status = "Returned";
}

QString BorrowRecord::toString() const {
  QString returnDateStr =
      returnDate.isValid() ? returnDate.toString("yyyy-MM-dd") : "";

  return QString("%1|%2|%3|%4|%5|%6|%7|%8")
      .arg(recordId)
      .arg(userId)
      .arg(bookIsbn)
      .arg(borrowDate.toString("yyyy-MM-dd"))
      .arg(dueDate.toString("yyyy-MM-dd"))
      .arg(returnDateStr)
      .arg(fineAmount)
      .arg(status);
}

BorrowRecord *BorrowRecord::fromString(const QString &line) {
  QStringList parts = line.split('|');
  if (parts.size() != 8) {
    return nullptr;
  }

  QString recordId = parts[0];
  QString userId = parts[1];
  QString bookIsbn = parts[2];
  QDate borrowDate = QDate::fromString(parts[3], "yyyy-MM-dd");
  QDate dueDate = QDate::fromString(parts[4], "yyyy-MM-dd");
  QString returnDateStr = parts[5];
  double fineAmount = parts[6].toDouble();
  QString status = parts[7];

  BorrowRecord *record =
      new BorrowRecord(recordId, userId, bookIsbn, borrowDate, dueDate);

  if (!returnDateStr.isEmpty()) {
    record->returnDate = QDate::fromString(returnDateStr, "yyyy-MM-dd");
  }
  record->fineAmount = fineAmount;
  record->status = status;

  return record;
}
