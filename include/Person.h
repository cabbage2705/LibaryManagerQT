#ifndef PERSON_H
#define PERSON_H

#include <QString>

class Person {
protected:
  QString id;
  QString name;
  QString phone;

public:
  Person(const QString &id, const QString &name, const QString &phone)
      : id(id), name(name), phone(phone) {}

  virtual ~Person() = default;

  // Getters (Hàm lấy giá trị)
  QString getId() const { return id; }
  QString getName() const { return name; }
  QString getPhone() const { return phone; }

  // Setters (Hàm đặt giá trị)
  void setName(const QString &newName) { name = newName; }
  void setPhone(const QString &newPhone) { phone = newPhone; }

  // Phương thức ảo thuần túy
  virtual QString getType() const = 0;
};

#endif // PERSON_H
