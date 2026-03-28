#include "User.h"
#include <QStringList>

User::User(const QString &id, const QString &name, const QString &phone,
           const QString &type, double fines)
    : Person(id, name, phone), userType(type), unpaidFines(fines) {}

void User::payFine(double amount) {
  if (amount > unpaidFines) {
    unpaidFines = 0.0;
  } else {
    unpaidFines -= amount;
  }
}

int User::getMaxBooksAllowed() const {
  if (userType == "Student") {
    return 3;
  } else if (userType == "Lecturer") {
    return 5;
  }
  return 0;
}

int User::getLoanPeriodDays() const {
  if (userType == "Student") {
    return 7;
  } else if (userType == "Lecturer") {
    return 14;
  }
  return 0;
}

QString User::toString() const {
  return QString("%1|%2|%3|%4|%5")
      .arg(id)
      .arg(name)
      .arg(phone)
      .arg(userType)
      .arg(unpaidFines);
}

User *User::fromString(const QString &line) {
  QStringList parts = line.split('|');
  if (parts.size() != 5) {
    return nullptr;
  }

  QString id = parts[0];
  QString name = parts[1];
  QString phone = parts[2];
  QString type = parts[3];
  double fines = parts[4].toDouble();

  return new User(id, name, phone, type, fines);
}
