# InventoryPro-CPP

A clean, educational C++17 CLI-based Inventory Management System with file-based persistence.

## Features

- **Product Management**: Add, update, delete, and list products
- **Search Capabilities**: Search by ID or name (case-insensitive, partial match)
- **Stock Management**: Update stock levels, add or remove stock
- **Reports**: 
  - Low stock items report
  - Total inventory value calculation
  - Inventory summary
- **Persistence**: Automatic CSV-based storage
- **Cross-Platform**: Works on Windows and Linux

## Project Structure

```
InventoryPro-CPP/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── data/
│   └── inventory.csv       # Product data storage
└── src/
    ├── main.cpp            # CLI menu and main loop
    ├── model/
    │   ├── Product.h       # Product class definition
    │   └── Product.cpp     # Product implementation
    ├── service/
    │   ├── InventoryManager.h      # Business logic interface
    │   └── InventoryManager.cpp    # Business logic implementation
    └── util/
        ├── FileStorage.h   # CSV persistence interface
        └── FileStorage.cpp # CSV persistence implementation
```

## Requirements

- **C++17 compliant compiler**:
  - Windows: MSVC 2017 or later, MinGW-w64 with GCC 7+
  - Linux: GCC 7+ or Clang 5+
- **CMake** 3.12 or later

## Building on Windows

### Option 1: Using Visual Studio (MSVC)

1. **Install Prerequisites**:
   - Visual Studio 2017 or later with C++ desktop development
   - CMake (can be installed via Visual Studio Installer)

2. **Build the Project**:
   ```powershell
   # Navigate to project directory
   cd d:\projects\InventoryPro-CPP

   # Create build directory
   mkdir build
   cd build

   # Generate Visual Studio solution
   cmake ..

   # Build the project
   cmake --build . --config Release

   # Or open the generated .sln file in Visual Studio and build from IDE
   ```

3. **Run the Program**:
   ```powershell
   .\bin\Release\InventoryPro.exe
   ```

### Option 2: Using MinGW

1. **Install Prerequisites**:
   - Install MinGW-w64
   - Install CMake

2. **Build the Project**:
   ```powershell
   cd d:\projects\InventoryPro-CPP
   mkdir build
   cd build
   cmake -G "MinGW Makefiles" ..
   cmake --build .
   ```

3. **Run the Program**:
   ```powershell
   .\bin\InventoryPro.exe
   ```

## Building on Linux

1. **Install Prerequisites**:
   ```bash
   # Ubuntu/Debian
   sudo apt update
   sudo apt install build-essential cmake

   # Fedora/RHEL
   sudo dnf install gcc-c++ cmake

   # Arch Linux
   sudo pacman -S base-devel cmake
   ```

2. **Build the Project**:
   ```bash
   # Navigate to project directory
   cd ~/projects/InventoryPro-CPP

   # Create build directory
   mkdir build
   cd build

   # Generate Makefiles
   cmake ..

   # Build the project
   cmake --build .

   # Or use make directly
   make
   ```

3. **Run the Program**:
   ```bash
   ./bin/InventoryPro
   ```

## Running the Program

After building, the executable will be in the `build/bin/` directory. On first run, the program will create a `data/` folder and an empty `inventory.csv` file.

### Menu Options

1. **Add Product**: Create a new product with name, quantity, and price
2. **Update Product**: Modify existing product details
3. **Delete Product**: Remove a product from inventory (with confirmation)
4. **List Products**: Display all products in a formatted table
5. **Search Product**: Find products by ID or name
6. **Update Stock**: Set, add, or remove stock quantity
7. **Reports**: View low stock items, total value, or summary
8. **Save & Exit**: Save changes and quit the program

### Sample Usage

```
========================================
    INVENTORY MANAGEMENT SYSTEM
========================================
1. Add Product
2. Update Product
3. Delete Product
4. List All Products
5. Search Product
6. Update Stock
7. Reports
8. Save & Exit
========================================
Enter your choice: 1

--- Add New Product ---
Enter product name: Wireless Mouse
Enter quantity: 50
Enter price: 29.99
Product added successfully with ID: 1
```

## CSV Format

The `inventory.csv` file uses the following format:

```csv
id,name,quantity,price
1,Keyboard,10,1200.00
2,Mouse,25,500.00
3,Monitor,15,8500.00
```

- Fields are comma-separated
- Names containing commas are automatically quoted
- Numbers use standard format (no thousands separators)

## Design & Architecture

### Product (Model Layer)
- Represents a single inventory item
- Contains: ID, name, quantity, price
- Provides validation and display methods
- Immutable ID, mutable other fields

### InventoryManager (Service Layer)
- Manages all business logic
- Uses `unordered_map` for O(1) ID lookups
- Handles CRUD operations, search, and reporting
- Maintains ID generation and data consistency

### FileStorage (Utility Layer)
- Handles CSV parsing and generation
- Manages file I/O operations
- Escapes special characters (commas, quotes)
- Creates directories as needed

### Main (Presentation Layer)
- Provides text-based menu interface
- Handles user input validation
- Delegates operations to InventoryManager
- Ensures proper cleanup and persistence

## Error Handling

The program handles:
- Invalid user input (non-numeric, negative values)
- Missing files (creates new inventory)
- Duplicate operations (e.g., adding existing ID)
- Not found errors (invalid product IDs)
- File I/O errors (permissions, disk space)

## Technical Features

- **C++17 Features**: `std::optional`, `std::filesystem`, `std::unordered_map`
- **STL Containers**: `vector`, `unordered_map`, `string`
- **RAII**: Automatic resource management
- **Const-correctness**: Read-only operations marked `const`
- **Move semantics**: Efficient data handling
- **Range-based loops**: Clean iteration
- **Lambda expressions**: Sorting and filtering

## Future Enhancements

Potential improvements for learning:
- Multi-file support with categories
- Transaction history/logging
- Export to different formats (JSON, XML)
- User authentication
- Database backend option
- GUI using Qt or similar
- REST API interface
- Unit tests

## License

This is an educational project. Feel free to use and modify for learning purposes.

## Contributing

This project is intended as a learning example. Feel free to fork and experiment!

## Troubleshooting

### Build Issues

**Problem**: "filesystem is not a member of std"
- **Solution**: Ensure C++17 is enabled and you have a recent compiler

**Problem**: Linker errors with filesystem
- **Solution**: On Linux, make sure `stdc++fs` is linked (handled in CMakeLists.txt)

**Problem**: CMake version too old
- **Solution**: Update CMake to 3.12 or later

### Runtime Issues

**Problem**: "Could not open file"
- **Solution**: Ensure write permissions in the project directory

**Problem**: Data not persisting
- **Solution**: Make sure to use option 8 (Save & Exit) to save changes

**Problem**: Corrupted CSV file
- **Solution**: Delete `data/inventory.csv` and restart (creates new empty file)

## Author

Senior C++ Engineer - Educational Project

## Version

1.0.0 - February 2026
