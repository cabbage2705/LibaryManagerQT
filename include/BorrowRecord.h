#ifndef BORROWRECORD_H
#define BORROWRECORD_H

#include <QDate>
#include <QString>

class BorrowRecord {
private:
  QString recordId;
  QString userId;
  QString bookIsbn;
  QDate borrowDate;
  QDate dueDate;
  QDate returnDate;
  double fineAmount;
  QString status; // "Active" hoặc "Returned"

public:
  BorrowRecord(const QString &recordId, const QString &userId,
               const QString &bookIsbn, const QDate &borrowDate,
               const QDate &dueDate);

  // Getters (Hàm lấy giá trị)
  QString getRecordId() const { return recordId; }
  QString getUserId() const { return userId; }
  QString getBookIsbn() const { return bookIsbn; }
  QDate getBorrowDate() const { return borrowDate; }
  QDate getDueDate() const { return dueDate; }
  QDate getReturnDate() const { return returnDate; }
  double getFineAmount() const { return fineAmount; }
  QString getStatus() const { return status; }

  // Kiểm tra quá hạn
  bool isOverdue() const;

  // Tính phí phạt (2000 VND mỗi ngày)
  double calculateFine(const QDate &returnDate);

  // Đánh dấu đã trả
  void markAsReturned(const QDate &returnDate);

  // Chuyển đổi dữ liệu
  QString toString() const;
  static BorrowRecord *fromString(const QString &line);
};

#endif // BORROWRECORD_H
