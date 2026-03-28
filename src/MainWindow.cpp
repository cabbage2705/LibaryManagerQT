#include "MainWindow.h"
#include <QFont>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

MainWindow::MainWindow(LibraryManager *mgr, QWidget *parent)
    : QMainWindow(parent), manager(mgr) {
  setupUI();
  loadBooksToTable();
  loadUsersToTable();
  loadRecordsToTable();
  refreshStatistics();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
  setWindowTitle("Library Management System");
  setMinimumSize(1000, 700);

  // Tạo widget trung tâm và layout chính
  QWidget *centralWidget = new QWidget(this);
  QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

  // Tạo tab widget
  tabWidget = new QTabWidget(this);
  mainLayout->addWidget(tabWidget);

  // Tạo các tab
  createBooksTab();
  createUsersTab();
  createBorrowReturnTab();
  createStatisticsTab();

  setCentralWidget(centralWidget);
}

void MainWindow::createBooksTab() {
  QWidget *booksTab = new QWidget();
  QVBoxLayout *layout = new QVBoxLayout(booksTab);

  // Input group
  QGroupBox *inputGroup = new QGroupBox("Book Information");
  QGridLayout *inputLayout = new QGridLayout();

  inputISBN = new QLineEdit();
  inputTitle = new QLineEdit();
  inputAuthor = new QLineEdit();
  inputYear = new QLineEdit();
  inputQuantity = new QLineEdit();

  inputLayout->addWidget(new QLabel("ISBN:"), 0, 0);
  inputLayout->addWidget(inputISBN, 0, 1);
  inputLayout->addWidget(new QLabel("Title:"), 0, 2);
  inputLayout->addWidget(inputTitle, 0, 3);

  inputLayout->addWidget(new QLabel("Author:"), 1, 0);
  inputLayout->addWidget(inputAuthor, 1, 1);
  inputLayout->addWidget(new QLabel("Year:"), 1, 2);
  inputLayout->addWidget(inputYear, 1, 3);

  inputLayout->addWidget(new QLabel("Quantity:"), 2, 0);
  inputLayout->addWidget(inputQuantity, 2, 1);

  inputGroup->setLayout(inputLayout);
  layout->addWidget(inputGroup);

  // Các nút
  QHBoxLayout *btnLayout = new QHBoxLayout();
  btnAddBook = new QPushButton("Add Book");
  btnUpdateBook = new QPushButton("Update Book");
  btnDeleteBook = new QPushButton("Delete Book");
  btnSearchBook = new QPushButton("Search");

  btnLayout->addWidget(btnAddBook);
  btnLayout->addWidget(btnUpdateBook);
  btnLayout->addWidget(btnDeleteBook);
  btnLayout->addWidget(btnSearchBook);
  btnLayout->addStretch();

  layout->addLayout(btnLayout);

  // Phần tìm kiếm
  QGroupBox *searchGroup = new QGroupBox("Search Books");
  QHBoxLayout *searchLayout = new QHBoxLayout();

  searchLayout->addWidget(new QLabel("Keyword:"));
  searchBooks = new QLineEdit();
  searchBooks->setPlaceholderText("Search by title, author, or ISBN...");
  searchLayout->addWidget(searchBooks, 1);

  btnClearSearchBooks = new QPushButton("Clear");
  searchLayout->addWidget(btnClearSearchBooks);

  searchGroup->setLayout(searchLayout);
  layout->addWidget(searchGroup);

  // Bảng
  tableBooks = new QTableWidget();
  tableBooks->setColumnCount(6);
  tableBooks->setHorizontalHeaderLabels(
      {"ISBN", "Title", "Author", "Year", "Quantity", "Available"});
  tableBooks->horizontalHeader()->setStretchLastSection(true);
  tableBooks->setSelectionBehavior(QAbstractItemView::SelectRows);
  tableBooks->setEditTriggers(QAbstractItemView::NoEditTriggers);

  layout->addWidget(tableBooks);

  // Kết nối tín hiệu
  connect(btnAddBook, &QPushButton::clicked, this, &MainWindow::onAddBook);
  connect(btnUpdateBook, &QPushButton::clicked, this,
          &MainWindow::onUpdateBook);
  connect(btnDeleteBook, &QPushButton::clicked, this,
          &MainWindow::onDeleteBook);
  connect(btnSearchBook, &QPushButton::clicked, this,
          &MainWindow::onSearchBook);
  connect(searchBooks, &QLineEdit::returnPressed, this,
          &MainWindow::onSearchBook);
  connect(btnClearSearchBooks, &QPushButton::clicked, this,
          &MainWindow::onClearSearchBooks);
  connect(tableBooks, &QTableWidget::cellClicked, this,
          &MainWindow::onBookTableClicked);

  tabWidget->addTab(booksTab, "Books Management");
}

void MainWindow::createUsersTab() {
  QWidget *usersTab = new QWidget();
  QVBoxLayout *layout = new QVBoxLayout(usersTab);

  // Input group
  QGroupBox *inputGroup = new QGroupBox("User Information");
  QGridLayout *inputLayout = new QGridLayout();

  inputUserId = new QLineEdit();
  inputUserName = new QLineEdit();
  inputUserPhone = new QLineEdit();
  comboUserType = new QComboBox();
  comboUserType->addItem("Student");
  comboUserType->addItem("Lecturer");

  inputLayout->addWidget(new QLabel("User ID:"), 0, 0);
  inputLayout->addWidget(inputUserId, 0, 1);
  inputLayout->addWidget(new QLabel("Name:"), 0, 2);
  inputLayout->addWidget(inputUserName, 0, 3);

  inputLayout->addWidget(new QLabel("Phone:"), 1, 0);
  inputLayout->addWidget(inputUserPhone, 1, 1);
  inputLayout->addWidget(new QLabel("Type:"), 1, 2);
  inputLayout->addWidget(comboUserType, 1, 3);

  inputGroup->setLayout(inputLayout);
  layout->addWidget(inputGroup);

  // Các nút
  QHBoxLayout *btnLayout = new QHBoxLayout();
  btnAddUser = new QPushButton("Add User");
  btnUpdateUser = new QPushButton("Update User");
  btnDeleteUser = new QPushButton("Delete User");

  btnLayout->addWidget(btnAddUser);
  btnLayout->addWidget(btnUpdateUser);
  btnLayout->addWidget(btnDeleteUser);
  btnLayout->addStretch();

  layout->addLayout(btnLayout);

  // Phần tìm kiếm
  QGroupBox *searchGroupUsers = new QGroupBox("Search Users");
  QHBoxLayout *searchLayoutUsers = new QHBoxLayout();

  searchLayoutUsers->addWidget(new QLabel("Keyword:"));
  searchUsers = new QLineEdit();
  searchUsers->setPlaceholderText("Search by ID, name, or phone...");
  searchLayoutUsers->addWidget(searchUsers, 1);

  btnSearchUser = new QPushButton("Search");
  searchLayoutUsers->addWidget(btnSearchUser);

  btnClearSearchUsers = new QPushButton("Clear");
  searchLayoutUsers->addWidget(btnClearSearchUsers);

  searchGroupUsers->setLayout(searchLayoutUsers);
  layout->addWidget(searchGroupUsers);

  // Bảng
  tableUsers = new QTableWidget();
  tableUsers->setColumnCount(5);
  tableUsers->setHorizontalHeaderLabels(
      {"ID", "Name", "Phone", "Type", "Unpaid Fines (VND)"});
  tableUsers->horizontalHeader()->setStretchLastSection(true);
  tableUsers->setSelectionBehavior(QAbstractItemView::SelectRows);
  tableUsers->setEditTriggers(QAbstractItemView::NoEditTriggers);

  layout->addWidget(tableUsers);

  // Kết nối tín hiệu
  connect(btnAddUser, &QPushButton::clicked, this, &MainWindow::onAddUser);
  connect(btnUpdateUser, &QPushButton::clicked, this,
          &MainWindow::onUpdateUser);
  connect(btnDeleteUser, &QPushButton::clicked, this,
          &MainWindow::onDeleteUser);
  connect(btnSearchUser, &QPushButton::clicked, this,
          &MainWindow::onSearchUser);
  connect(searchUsers, &QLineEdit::returnPressed, this,
          &MainWindow::onSearchUser);
  connect(btnClearSearchUsers, &QPushButton::clicked, this,
          &MainWindow::onClearSearchUsers);
  connect(tableUsers, &QTableWidget::cellClicked, this,
          &MainWindow::onUserTableClicked);

  tabWidget->addTab(usersTab, "Users Management");
}

void MainWindow::createBorrowReturnTab() {
  QWidget *borrowTab = new QWidget();
  QVBoxLayout *layout = new QVBoxLayout(borrowTab);

  // Phần mượn sách
  QGroupBox *borrowGroup = new QGroupBox("Borrow Book");
  QGridLayout *borrowLayout = new QGridLayout();

  comboSelectUser = new QComboBox();
  comboSelectUser->setEditable(true);
  comboSelectBook = new QComboBox();
  comboSelectBook->setEditable(true);
  btnBorrowBook = new QPushButton("Borrow Book");

  borrowLayout->addWidget(new QLabel("Select User:"), 0, 0);
  borrowLayout->addWidget(comboSelectUser, 0, 1);
  borrowLayout->addWidget(new QLabel("Select Book:"), 1, 0);
  borrowLayout->addWidget(comboSelectBook, 1, 1);
  borrowLayout->addWidget(btnBorrowBook, 2, 1);

  borrowGroup->setLayout(borrowLayout);
  layout->addWidget(borrowGroup);

  // Phần các bản ghi hoạt động
  QGroupBox *recordsGroup = new QGroupBox("Active Borrow Records");
  QVBoxLayout *recordsLayout = new QVBoxLayout();

  tableRecords = new QTableWidget();
  tableRecords->setColumnCount(6);
  tableRecords->setHorizontalHeaderLabels(
      {"Record ID", "User", "Book", "Borrow Date", "Due Date", "Status"});
  tableRecords->horizontalHeader()->setStretchLastSection(true);
  tableRecords->setSelectionBehavior(QAbstractItemView::SelectRows);
  tableRecords->setEditTriggers(QAbstractItemView::NoEditTriggers);

  btnReturnBook = new QPushButton("Return Selected Book");

  recordsLayout->addWidget(tableRecords);

  // Phần tìm kiếm
  QGroupBox *searchGroupRecords = new QGroupBox("Search Records");
  QHBoxLayout *searchLayoutRecords = new QHBoxLayout();

  searchLayoutRecords->addWidget(new QLabel("Keyword:"));
  searchRecords = new QLineEdit();
  searchRecords->setPlaceholderText("Search by user name or book title...");
  searchLayoutRecords->addWidget(searchRecords, 1);

  btnSearchRecord = new QPushButton("Search");
  searchLayoutRecords->addWidget(btnSearchRecord);

  btnClearSearchRecords = new QPushButton("Clear");
  searchLayoutRecords->addWidget(btnClearSearchRecords);

  searchGroupRecords->setLayout(searchLayoutRecords);
  recordsLayout->addWidget(searchGroupRecords);

  recordsLayout->addWidget(btnReturnBook);

  recordsGroup->setLayout(recordsLayout);
  layout->addWidget(recordsGroup);

  // Làm mới combo box
  refreshUserCombo();
  refreshBookCombo();

  // Kết nối tín hiệu
  connect(btnSearchRecord, &QPushButton::clicked, this,
          &MainWindow::onSearchRecord);
  connect(searchRecords, &QLineEdit::returnPressed, this,
          &MainWindow::onSearchRecord);
  connect(btnClearSearchRecords, &QPushButton::clicked, this,
          &MainWindow::onClearSearchRecords);
  connect(btnBorrowBook, &QPushButton::clicked, this,
          &MainWindow::onBorrowBook);
  connect(btnReturnBook, &QPushButton::clicked, this,
          &MainWindow::onReturnBook);

  tabWidget->addTab(borrowTab, "Borrow / Return");
}

void MainWindow::createStatisticsTab() {
  QWidget *statsTab = new QWidget();
  QVBoxLayout *layout = new QVBoxLayout(statsTab);
  layout->setSpacing(20);
  layout->setContentsMargins(30, 30, 30, 30);

  QFont labelFont;
  labelFont.setPointSize(18);
  labelFont.setBold(true);

  QFont valueFont;
  valueFont.setPointSize(16);

  // Create statistics labels
  QGroupBox *statsGroup = new QGroupBox("Library Statistics");
  QVBoxLayout *statsLayout = new QVBoxLayout();
  statsLayout->setSpacing(15);

  // Tổng số đầu sách
  QHBoxLayout *titlesLayout = new QHBoxLayout();
  QLabel *lblTitlesLabel = new QLabel("Total Book Titles:");
  lblTitlesLabel->setFont(labelFont);
  lblTotalTitles = new QLabel("0");
  lblTotalTitles->setFont(valueFont);
  lblTotalTitles->setStyleSheet("color: #2196F3;");
  titlesLayout->addWidget(lblTitlesLabel);
  titlesLayout->addWidget(lblTotalTitles);
  titlesLayout->addStretch();
  statsLayout->addLayout(titlesLayout);

  // Tổng số bản sao
  QHBoxLayout *copiesLayout = new QHBoxLayout();
  QLabel *lblCopiesLabel = new QLabel("Total Book Copies:");
  lblCopiesLabel->setFont(labelFont);
  lblTotalCopies = new QLabel("0");
  lblTotalCopies->setFont(valueFont);
  lblTotalCopies->setStyleSheet("color: #4CAF50;");
  copiesLayout->addWidget(lblCopiesLabel);
  copiesLayout->addWidget(lblTotalCopies);
  copiesLayout->addStretch();
  statsLayout->addLayout(copiesLayout);

  // Đang được mượn
  QHBoxLayout *borrowedLayout = new QHBoxLayout();
  QLabel *lblBorrowedLabel = new QLabel("Currently Borrowed:");
  lblBorrowedLabel->setFont(labelFont);
  lblCurrentlyBorrowed = new QLabel("0");
  lblCurrentlyBorrowed->setFont(valueFont);
  lblCurrentlyBorrowed->setStyleSheet("color: #FF9800;");
  borrowedLayout->addWidget(lblBorrowedLabel);
  borrowedLayout->addWidget(lblCurrentlyBorrowed);
  borrowedLayout->addStretch();
  statsLayout->addLayout(borrowedLayout);

  // Các bản ghi quá hạn
  QHBoxLayout *overdueLayout = new QHBoxLayout();
  QLabel *lblOverdueLabel = new QLabel("Overdue Records:");
  lblOverdueLabel->setFont(labelFont);
  lblOverdueRecords = new QLabel("0");
  lblOverdueRecords->setFont(valueFont);
  lblOverdueRecords->setStyleSheet("color: #F44336;");
  overdueLayout->addWidget(lblOverdueLabel);
  overdueLayout->addWidget(lblOverdueRecords);
  overdueLayout->addStretch();
  statsLayout->addLayout(overdueLayout);

  // Tổng số tiền phạt
  QHBoxLayout *finesLayout = new QHBoxLayout();
  QLabel *lblFinesLabel = new QLabel("Total Unpaid Fines:");
  lblFinesLabel->setFont(labelFont);
  lblTotalFines = new QLabel("0 VND");
  lblTotalFines->setFont(valueFont);
  lblTotalFines->setStyleSheet("color: #9C27B0;");
  finesLayout->addWidget(lblFinesLabel);
  finesLayout->addWidget(lblTotalFines);
  finesLayout->addStretch();
  statsLayout->addLayout(finesLayout);

  statsGroup->setLayout(statsLayout);
  layout->addWidget(statsGroup);
  layout->addStretch();

  tabWidget->addTab(statsTab, "Statistics");
}

// ==================== Các phương thức hỗ trợ ====================

void MainWindow::loadBooksToTable() {
  tableBooks->setRowCount(0);
  QList<Book *> books = manager->getAllBooks();

  for (Book *book : books) {
    int row = tableBooks->rowCount();
    tableBooks->insertRow(row);

    tableBooks->setItem(row, 0, new QTableWidgetItem(book->getIsbn()));
    tableBooks->setItem(row, 1, new QTableWidgetItem(book->getTitle()));
    tableBooks->setItem(row, 2, new QTableWidgetItem(book->getAuthor()));
    tableBooks->setItem(row, 3,
                        new QTableWidgetItem(QString::number(book->getYear())));
    tableBooks->setItem(
        row, 4, new QTableWidgetItem(QString::number(book->getQuantity())));
    tableBooks->setItem(
        row, 5, new QTableWidgetItem(QString::number(book->getAvailable())));
  }
}

void MainWindow::loadUsersToTable() {
  tableUsers->setRowCount(0);
  QList<User *> users = manager->getAllUsers();

  for (User *user : users) {
    int row = tableUsers->rowCount();
    tableUsers->insertRow(row);

    tableUsers->setItem(row, 0, new QTableWidgetItem(user->getId()));
    tableUsers->setItem(row, 1, new QTableWidgetItem(user->getName()));
    tableUsers->setItem(row, 2, new QTableWidgetItem(user->getPhone()));
    tableUsers->setItem(row, 3, new QTableWidgetItem(user->getType()));
    tableUsers->setItem(
        row, 4,
        new QTableWidgetItem(QString::number(user->getUnpaidFines(), 'f', 0)));
  }
}

void MainWindow::loadRecordsToTable() {
  tableRecords->setRowCount(0);
  QList<BorrowRecord *> records = manager->getActiveRecords();

  for (BorrowRecord *record : records) {
    int row = tableRecords->rowCount();
    tableRecords->insertRow(row);

    User *user = manager->findUserById(record->getUserId());
    Book *book = manager->findBookByISBN(record->getBookIsbn());

    QString userName = user ? user->getName() : "Unknown";
    QString bookTitle = book ? book->getTitle() : "Unknown";

    tableRecords->setItem(row, 0, new QTableWidgetItem(record->getRecordId()));
    tableRecords->setItem(row, 1, new QTableWidgetItem(userName));
    tableRecords->setItem(row, 2, new QTableWidgetItem(bookTitle));
    tableRecords->setItem(
        row, 3,
        new QTableWidgetItem(record->getBorrowDate().toString("yyyy-MM-dd")));
    tableRecords->setItem(
        row, 4,
        new QTableWidgetItem(record->getDueDate().toString("yyyy-MM-dd")));
    tableRecords->setItem(row, 5, new QTableWidgetItem(record->getStatus()));
  }
}

void MainWindow::refreshStatistics() {
  lblTotalTitles->setText(QString::number(manager->getTotalBookTitles()));
  lblTotalCopies->setText(QString::number(manager->getTotalBookCopies()));
  lblCurrentlyBorrowed->setText(
      QString::number(manager->getCurrentlyBorrowed()));
  lblOverdueRecords->setText(QString::number(manager->getOverdueCount()));
  lblTotalFines->setText(
      QString::number(manager->getTotalFinesCollected(), 'f', 0) + " VND");
}

void MainWindow::refreshUserCombo() {
  comboSelectUser->clear();
  QList<User *> users = manager->getAllUsers();

  for (User *user : users) {
    QString display =
        QString("%1 (%2)").arg(user->getName()).arg(user->getId());
    comboSelectUser->addItem(display, user->getId());
  }
}

void MainWindow::refreshBookCombo() {
  comboSelectBook->clear();
  QList<Book *> books = manager->getAllBooks();

  for (Book *book : books) {
    QString display = QString("%1 (%2) - Available: %3")
                          .arg(book->getTitle())
                          .arg(book->getIsbn())
                          .arg(book->getAvailable());
    comboSelectBook->addItem(display, book->getIsbn());
  }
}

bool MainWindow::validateBookInputs() {
  if (inputISBN->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error", "ISBN cannot be empty!");
    return false;
  }

  if (inputTitle->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error", "Title cannot be empty!");
    return false;
  }

  if (inputAuthor->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error", "Author cannot be empty!");
    return false;
  }

  bool ok;
  int year = inputYear->text().toInt(&ok);
  if (!ok || !Book::isValidYear(year)) {
    QMessageBox::warning(this, "Validation Error",
                         "Year must be a number between 1000 and 2100!");
    return false;
  }

  int quantity = inputQuantity->text().toInt(&ok);
  if (!ok || quantity < 0) {
    QMessageBox::warning(this, "Validation Error",
                         "Quantity must be a non-negative number!");
    return false;
  }

  return true;
}

bool MainWindow::validateUserInputs() {
  if (inputUserId->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error", "User ID cannot be empty!");
    return false;
  }

  if (inputUserName->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error", "Name cannot be empty!");
    return false;
  }

  if (inputUserPhone->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error", "Phone cannot be empty!");
    return false;
  }

  return true;
}

// ==================== Các Slot cho Sách ====================

void MainWindow::onAddBook() {
  if (!validateBookInputs())
    return;

  QString isbn = inputISBN->text().trimmed();
  QString title = inputTitle->text().trimmed();
  QString author = inputAuthor->text().trimmed();
  int year = inputYear->text().toInt();
  int quantity = inputQuantity->text().toInt();

  if (manager->addBook(isbn, title, author, year, quantity)) {
    QMessageBox::information(this, "Success", "Book added successfully!");
    loadBooksToTable();
    refreshStatistics();
    refreshBookCombo();

    // Xóa các ô nhập liệu
    inputISBN->clear();
    inputTitle->clear();
    inputAuthor->clear();
    inputYear->clear();
    inputQuantity->clear();
  } else {
    QMessageBox::warning(
        this, "Error",
        "Failed to add book. Book with this ISBN may already exist.");
  }
}

void MainWindow::onUpdateBook() {
  if (!validateBookInputs())
    return;

  QString isbn = inputISBN->text().trimmed();
  QString title = inputTitle->text().trimmed();
  QString author = inputAuthor->text().trimmed();
  int year = inputYear->text().toInt();
  int quantity = inputQuantity->text().toInt();

  if (manager->updateBook(isbn, title, author, year, quantity)) {
    QMessageBox::information(this, "Success", "Book updated successfully!");
    loadBooksToTable();
    refreshStatistics();
    refreshBookCombo();
  } else {
    QMessageBox::warning(this, "Error",
                         "Failed to update book. Book not found.");
  }
}

void MainWindow::onDeleteBook() {
  QString isbn = inputISBN->text().trimmed();

  if (isbn.isEmpty()) {
    QMessageBox::warning(this, "Error", "Please enter or select a book ISBN!");
    return;
  }

  QMessageBox::StandardButton reply = QMessageBox::question(
      this, "Confirm Delete", "Are you sure you want to delete this book?",
      QMessageBox::Yes | QMessageBox::No);

  if (reply == QMessageBox::Yes) {
    if (manager->deleteBook(isbn)) {
      QMessageBox::information(this, "Success", "Book deleted successfully!");
      loadBooksToTable();
      refreshStatistics();
      refreshBookCombo();

      // Xóa các ô nhập liệu
      inputISBN->clear();
      inputTitle->clear();
      inputAuthor->clear();
      inputYear->clear();
      inputQuantity->clear();
    } else {
      QMessageBox::warning(
          this, "Error",
          "Failed to delete book. Book may be currently borrowed.");
    }
  }
}

void MainWindow::onSearchBook() {
  QString keyword = searchBooks->text().trimmed();

  if (keyword.isEmpty()) {
    loadBooksToTable();
    return;
  }

  QList<Book *> results = manager->searchBooks(keyword);

  tableBooks->setRowCount(0);
  for (Book *book : results) {
    int row = tableBooks->rowCount();
    tableBooks->insertRow(row);

    tableBooks->setItem(row, 0, new QTableWidgetItem(book->getIsbn()));
    tableBooks->setItem(row, 1, new QTableWidgetItem(book->getTitle()));
    tableBooks->setItem(row, 2, new QTableWidgetItem(book->getAuthor()));
    tableBooks->setItem(row, 3,
                        new QTableWidgetItem(QString::number(book->getYear())));
    tableBooks->setItem(
        row, 4, new QTableWidgetItem(QString::number(book->getQuantity())));
    tableBooks->setItem(
        row, 5, new QTableWidgetItem(QString::number(book->getAvailable())));
  }

  QMessageBox::information(this, "Search Results",
                           QString("Found %1 book(s)").arg(results.size()));
}

void MainWindow::onBookTableClicked(int row, int column) {
  Q_UNUSED(column);

  inputISBN->setText(tableBooks->item(row, 0)->text());
  inputTitle->setText(tableBooks->item(row, 1)->text());
  inputAuthor->setText(tableBooks->item(row, 2)->text());
  inputYear->setText(tableBooks->item(row, 3)->text());
  inputQuantity->setText(tableBooks->item(row, 4)->text());
}

// ==================== Các Slot cho Người dùng ====================

void MainWindow::onAddUser() {
  if (!validateUserInputs())
    return;

  QString id = inputUserId->text().trimmed();
  QString name = inputUserName->text().trimmed();
  QString phone = inputUserPhone->text().trimmed();
  QString type = comboUserType->currentText();

  if (manager->addUser(id, name, phone, type)) {
    QMessageBox::information(this, "Success", "User added successfully!");
    loadUsersToTable();
    refreshStatistics();
    refreshUserCombo();

    // Xóa các ô nhập liệu
    inputUserId->clear();
    inputUserName->clear();
    inputUserPhone->clear();
  } else {
    QMessageBox::warning(
        this, "Error",
        "Failed to add user. User with this ID may already exist.");
  }
}

void MainWindow::onUpdateUser() {
  if (!validateUserInputs())
    return;

  QString id = inputUserId->text().trimmed();
  QString name = inputUserName->text().trimmed();
  QString phone = inputUserPhone->text().trimmed();
  QString type = comboUserType->currentText();

  if (manager->updateUser(id, name, phone, type)) {
    QMessageBox::information(this, "Success", "User updated successfully!");
    loadUsersToTable();
    refreshUserCombo();
  } else {
    QMessageBox::warning(this, "Error",
                         "Failed to update user. User not found.");
  }
}

void MainWindow::onDeleteUser() {
  QString id = inputUserId->text().trimmed();

  if (id.isEmpty()) {
    QMessageBox::warning(this, "Error", "Please enter or select a user ID!");
    return;
  }

  QMessageBox::StandardButton reply = QMessageBox::question(
      this, "Confirm Delete", "Are you sure you want to delete this user?",
      QMessageBox::Yes | QMessageBox::No);

  if (reply == QMessageBox::Yes) {
    if (manager->deleteUser(id)) {
      QMessageBox::information(this, "Success", "User deleted successfully!");
      loadUsersToTable();
      refreshStatistics();
      refreshUserCombo();

      // Xóa các ô nhập liệu
      inputUserId->clear();
      inputUserName->clear();
      inputUserPhone->clear();
    } else {
      QMessageBox::warning(
          this, "Error",
          "Failed to delete user. User may have active borrows.");
    }
  }
}

void MainWindow::onUserTableClicked(int row, int column) {
  Q_UNUSED(column);

  inputUserId->setText(tableUsers->item(row, 0)->text());
  inputUserName->setText(tableUsers->item(row, 1)->text());
  inputUserPhone->setText(tableUsers->item(row, 2)->text());

  QString type = tableUsers->item(row, 3)->text();
  comboUserType->setCurrentText(type);
}

// ==================== Các Slot cho Mượn/Trả ====================

void MainWindow::onBorrowBook() {
  if (comboSelectUser->count() == 0) {
    QMessageBox::warning(this, "Error", "No users available!");
    return;
  }

  if (comboSelectBook->count() == 0) {
    QMessageBox::warning(this, "Error", "No books available!");
    return;
  }

  QString userId = comboSelectUser->currentData().toString();
  QString bookIsbn = comboSelectBook->currentData().toString();

  QString result = manager->borrowBook(userId, bookIsbn);

  if (result.startsWith("Success")) {
    QMessageBox::information(this, "Success", result);
    loadBooksToTable();
    loadRecordsToTable();
    refreshStatistics();
    refreshBookCombo();
  } else {
    QMessageBox::warning(this, "Error", result);
  }
}

void MainWindow::onReturnBook() {
  int currentRow = tableRecords->currentRow();

  if (currentRow < 0) {
    QMessageBox::warning(this, "Error",
                         "Please select a borrow record to return!");
    return;
  }

  QString recordId = tableRecords->item(currentRow, 0)->text();

  QString result = manager->returnBook(recordId);

  if (result.startsWith("Success")) {
    QMessageBox::information(this, "Success", result);
    loadBooksToTable();
    loadUsersToTable();
    loadRecordsToTable();
    refreshStatistics();
    refreshBookCombo();
  } else {
    QMessageBox::warning(this, "Error", result);
  }
}

void MainWindow::onClearSearchBooks() {
  searchBooks->clear();
  loadBooksToTable();
}

void MainWindow::onSearchUser() {
  QString keyword = searchUsers->text().trimmed();

  if (keyword.isEmpty()) {
    loadUsersToTable();
    return;
  }

  QList<User *> results = manager->searchUsers(keyword);

  tableUsers->setRowCount(0);
  for (User *user : results) {
    int row = tableUsers->rowCount();
    tableUsers->insertRow(row);

    tableUsers->setItem(row, 0, new QTableWidgetItem(user->getId()));
    tableUsers->setItem(row, 1, new QTableWidgetItem(user->getName()));
    tableUsers->setItem(row, 2, new QTableWidgetItem(user->getPhone()));
    tableUsers->setItem(row, 3, new QTableWidgetItem(user->getType()));
    tableUsers->setItem(
        row, 4,
        new QTableWidgetItem(QString::number(user->getUnpaidFines(), 'f', 0)));
  }

  QMessageBox::information(this, "Search Results",
                           QString("Found %1 user(s)").arg(results.size()));
}

void MainWindow::onClearSearchUsers() {
  searchUsers->clear();
  loadUsersToTable();
}

void MainWindow::onSearchRecord() {
  QString keyword = searchRecords->text().trimmed();

  if (keyword.isEmpty()) {
    loadRecordsToTable();
    return;
  }

  QList<BorrowRecord *> allRecords = manager->getActiveRecords();
  QList<BorrowRecord *> results;

  QString lowerKeyword = keyword.toLower();

  for (BorrowRecord *record : allRecords) {
    User *user = manager->findUserById(record->getUserId());
    Book *book = manager->findBookByISBN(record->getBookIsbn());

    QString userName = user ? user->getName() : "";
    QString bookTitle = book ? book->getTitle() : "";

    if (userName.toLower().contains(lowerKeyword) ||
        bookTitle.toLower().contains(lowerKeyword)) {
      results.append(record);
    }
  }

  tableRecords->setRowCount(0);
  for (BorrowRecord *record : results) {
    int row = tableRecords->rowCount();
    tableRecords->insertRow(row);

    User *user = manager->findUserById(record->getUserId());
    Book *book = manager->findBookByISBN(record->getBookIsbn());

    QString userName = user ? user->getName() : "Unknown";
    QString bookTitle = book ? book->getTitle() : "Unknown";

    tableRecords->setItem(row, 0, new QTableWidgetItem(record->getRecordId()));
    tableRecords->setItem(row, 1, new QTableWidgetItem(userName));
    tableRecords->setItem(row, 2, new QTableWidgetItem(bookTitle));
    tableRecords->setItem(
        row, 3,
        new QTableWidgetItem(record->getBorrowDate().toString("yyyy-MM-dd")));
    tableRecords->setItem(
        row, 4,
        new QTableWidgetItem(record->getDueDate().toString("yyyy-MM-dd")));
    tableRecords->setItem(row, 5, new QTableWidgetItem(record->getStatus()));
  }

  QMessageBox::information(this, "Search Results",
                           QString("Found %1 record(s)").arg(results.size()));
}

void MainWindow::onClearSearchRecords() {
  searchRecords->clear();
  loadRecordsToTable();
}
