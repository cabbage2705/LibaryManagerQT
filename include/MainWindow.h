#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "LibraryManager.h"
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>

class MainWindow : public QMainWindow {
  Q_OBJECT

private:
  LibraryManager *manager;

  // Main widget
  QTabWidget *tabWidget;

  // Tab 1: Books Management
  QTableWidget *tableBooks;
  QLineEdit *inputISBN;
  QLineEdit *inputTitle;
  QLineEdit *inputAuthor;
  QLineEdit *inputYear;
  QLineEdit *inputQuantity;
  QPushButton *btnAddBook;
  QPushButton *btnUpdateBook;
  QPushButton *btnDeleteBook;
  QPushButton *btnSearchBook;
  QLineEdit *searchBooks;
  QPushButton *btnClearSearchBooks;

  // Tab 2: Users Management
  QTableWidget *tableUsers;
  QLineEdit *inputUserId;
  QLineEdit *inputUserName;
  QLineEdit *inputUserPhone;
  QComboBox *comboUserType;
  QPushButton *btnAddUser;
  QPushButton *btnUpdateUser;
  QPushButton *btnDeleteUser;
  QLineEdit *searchUsers;
  QPushButton *btnSearchUser;
  QPushButton *btnClearSearchUsers;

  // Tab 3: Borrow/Return
  QComboBox *comboSelectUser;
  QComboBox *comboSelectBook;
  QPushButton *btnBorrowBook;
  QTableWidget *tableRecords;
  QPushButton *btnReturnBook;
  QLineEdit *searchRecords;
  QPushButton *btnSearchRecord;
  QPushButton *btnClearSearchRecords;

  // Tab 4: Statistics
  QLabel *lblTotalTitles;
  QLabel *lblTotalCopies;
  QLabel *lblCurrentlyBorrowed;
  QLabel *lblOverdueRecords;
  QLabel *lblTotalFines;

public:
  MainWindow(LibraryManager *mgr, QWidget *parent = nullptr);
  ~MainWindow();

private:
  void setupUI();
  void createBooksTab();
  void createUsersTab();
  void createBorrowReturnTab();
  void createStatisticsTab();

  // Helper methods
  void loadBooksToTable();
  void loadUsersToTable();
  void loadRecordsToTable();
  void refreshStatistics();
  void refreshUserCombo();
  void refreshBookCombo();

  bool validateBookInputs();
  bool validateUserInputs();

private slots:
  // Book slots
  void onAddBook();
  void onUpdateBook();
  void onDeleteBook();
  void onSearchBook();
  void onClearSearchBooks();
  void onBookTableClicked(int row, int column);

  // User slots
  void onAddUser();
  void onUpdateUser();
  void onDeleteUser();
  void onSearchUser();
  void onClearSearchUsers();
  void onUserTableClicked(int row, int column);

  // Borrow/Return slots
  void onBorrowBook();
  void onReturnBook();
  void onSearchRecord();
  void onClearSearchRecords();
};

#endif // MAINWINDOW_H
