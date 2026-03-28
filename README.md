# Library Management System - Qt 6 Application

This is a complete C++ Library Management System built with Qt 6 Widgets framework.

## Features

- **Books Management**: Add, update, delete, and search books
- **Users Management**: Manage students and lecturers with different policies
- **Borrow/Return**: Borrow books with automatic due date calculation and fine management
- **Statistics**: Real-time statistics dashboard

## Borrow Policies

### Student
- Maximum books allowed: **3**
- Loan period: **7 days**

### Lecturer
- Maximum books allowed: **5**
- Loan period: **14 days**

### Fine Policy
- Late fee: **2,000 VND per day** (for both roles)

### Build Steps (PowerShell)

1. **Clean và tạo build directory:**
```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
mkdir build
```

2. **Configure với CMake:**
```powershell
& "C:\Program Files\CMake\bin\cmake.exe" -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="D:/6.10.1/mingw_64" -S . -B build
```

3. **Build:**
```powershell
& "C:\Program Files\CMake\bin\cmake.exe" --build build
```

### Run Application

**PowerShell:**
```powershell
cd C:\Users\Admin\Desktop\Lib_QT
$env:PATH="D:\6.10.1\mingw_64\bin;"+$env:PATH
.\build\bin\LibraryManagementQt.exe
```

**Command Prompt:**
```cmd
cd C:\Users\Admin\Desktop\Lib_QT
set PATH=D:\6.10.1\mingw_64\bin;%PATH%
build\bin\LibraryManagementQt.exe
```

> **Lưu ý:** Đảm bảo chạy từ thư mục gốc project để app load dữ liệu từ `data/` folder đúng cách.

## Project Structure

```
Lib_QT/
├── CMakeLists.txt
├── include/
│   ├── Person.h
│   ├── User.h
│   ├── Book.h
│   ├── BorrowRecord.h
│   ├── LibraryManager.h
│   └── MainWindow.h
├── src/
│   ├── main.cpp
│   ├── User.cpp
│   ├── Book.cpp
│   ├── BorrowRecord.cpp
│   ├── LibraryManager.cpp
│   └── MainWindow.cpp
└── data/
    ├── books.txt
    ├── users.txt
    └── records.txt
```

## Data Format

All data is stored in pipe-delimited text files with UTF-8 encoding.

### books.txt
```
ISBN|Title|Author|Year|Quantity|Available
```

### users.txt
```
ID|Name|Phone|Type|UnpaidFines
```

### records.txt
```
RecordID|UserID|BookISBN|BorrowDate|DueDate|ReturnDate|FineAmount|Status
```

## Usage

1. **Books Management Tab**: Add books, update information, delete books, or search by title/author/ISBN
2. **Users Management Tab**: Register students and lecturers
3. **Borrow/Return Tab**: Select user and book from dropdowns to borrow, select record to return
4. **Statistics Tab**: View real-time library statistics including overdues and fines

## Notes

- The UI is created programmatically (no .ui files required)
- Full UTF-8 support for Vietnamese characters
- Data is automatically saved after each operation
- Cannot delete books that are currently borrowed
- Cannot delete users with active borrows
