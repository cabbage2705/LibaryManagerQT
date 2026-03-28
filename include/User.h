#ifndef USER_H
#define USER_H

#include "Person.h"
#include <QString>

class User : public Person {
private:
  QString userType; // "Student" hoặc "Lecturer"
  double unpaidFines;

public:
  User(const QString &id, const QString &name, const QString &phone,
       const QString &type, double fines = 0.0);

  // Ghi đè từ lớp Person
  QString getType() const override { return userType; }

  // Quản lý phí phạt
  double getUnpaidFines() const { return unpaidFines; }
  void addFine(double amount) { unpaidFines += amount; }
  void payFine(double amount);

  // Chính sách mượn dựa trên loại người dùng
  int getMaxBooksAllowed() const;
  int getLoanPeriodDays() const;

  // Chuyển đổi dữ liệu
  QString toString() const;
  static User *fromString(const QString &line);
};

#endif // USER_H
