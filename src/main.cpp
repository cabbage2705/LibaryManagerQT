#include "LibraryManager.h"
#include "MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  // Tạo quản lý thư viện
  LibraryManager manager;

  // Tải dữ liệu từ các file
  manager.loadFromFiles();

  // Tạo và hiển thị cửa sổ chính
  MainWindow window(&manager);
  window.showMaximized();

  // Chạy ứng dụng
  int result = app.exec();

  // Lưu dữ liệu trước khi thoát
  manager.saveToFiles();

  return result;
}
