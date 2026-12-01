Online Shop & Inventory Management System
1. Project Overview

The Online Shop & Inventory Management System is a C++ console-based application that provides online shopping and inventory management functionality.

The system allows users to authenticate, browse products, manage shopping carts, place orders, and manage inventory.

The application uses text files as a simple file-based database to store user, product, and order information.

2. Technologies Used
Programming Language: C++
Compiler: GCC (g++)
IDE: Visual Studio Code
Database: File-based storage using text files
File Handling: C++ fstream
Version Control: Git and GitHub
3. Project Features
User authentication and account management
Customer management
Product and inventory management
Shopping cart functionality
Cart item management
Order creation and management
Exception handling
File-based data persistence
4. Project Structure
text
online-shop-system/
│
├── build/                  # Compiled application
│   └── shop_system.exe
│
├── data/                   # Text-file database
│   ├── users.txt
│   ├── products.txt
│   └── orders.txt
│
├── docs/                   # Project documentation
│
├── include/                # Header files
│
├── src/                    # C++ implementation files
│
├── main.cpp                # Application entry point
└── README.md               # Project documentation

5. Prerequisites

Before running the project, install:

Visual Studio Code
GCC C++ Compiler (MinGW-w64)
VS Code C/C++ Extension

Verify the compiler installation:

bash
g++ --version

6. Build Instructions

Open the project folder in Visual Studio Code.

Open the integrated terminal:

Terminal → New Terminal

Make sure the terminal is inside the project root directory.

Compile the application using:

powershell
$sources = @(".\main.cpp") + (Get-ChildItem .\src -Filter *.cpp | ForEach-Object { $_.FullName })
g++ -std=c++17 -Wall -Wextra -Iinclude $sources -o .\build\shop_system.exe


This command compiles the main file and all implementation files and generates the executable inside the build directory.

7. Run Instructions

Run the application from the project root directory using the VS Code terminal:

powershell
.\build\shop_system.exe


Important: Run the application from the project root directory so that the relative paths to the data folder work correctly.

8. Data Storage

The application uses three text files as its file-based database:

File	Purpose
users.txt	Stores user information
products.txt	Stores product information
orders.txt	Stores order information

The application uses C++ file handling to read and write data to these files.

The data files should be preserved when running the application to maintain stored information.

9. Version Control

The project uses Git for version control.

Main development branches:

main – Main project branch
feature/auth-exceptions – Authentication and exception handling
feature/cart-order – Shopping cart and order functionality
feature/inv-product - inventory and products part
10. Authors

Online Shop & Inventory Management System Development Team
Acharya Dilli Ram- 20253695