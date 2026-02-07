#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "model/Product.h"
#include "service/InventoryManager.h"

// Clear input buffer
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Display main menu
void displayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "    INVENTORY MANAGEMENT SYSTEM\n";
    std::cout << "========================================\n";
    std::cout << "1. Add Product\n";
    std::cout << "2. Update Product\n";
    std::cout << "3. Delete Product\n";
    std::cout << "4. List All Products\n";
    std::cout << "5. Search Product\n";
    std::cout << "6. Update Stock\n";
    std::cout << "7. Reports\n";
    std::cout << "8. Save & Exit\n";
    std::cout << "========================================\n";
    std::cout << "Enter your choice: ";
}

// Display product list with header
void displayProducts(const std::vector<Product>& products) {
    if (products.empty()) {
        std::cout << "\nNo products found.\n";
        return;
    }

    std::cout << "\n" << std::string(75, '-') << "\n";
    std::cout << std::left 
              << std::setw(8) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(12) << "Quantity" 
              << std::setw(12) << "Price"
              << std::setw(12) << "Total Value"
              << std::endl;
    std::cout << std::string(75, '-') << "\n";

    for (const auto& product : products) {
        product.display();
    }
    std::cout << std::string(75, '-') << "\n";
}

// Add new product
void handleAddProduct(InventoryManager& manager) {
    std::cout << "\n--- Add New Product ---\n";
    
    std::string name;
    int quantity;
    double price;

    std::cout << "Enter product name: ";
    clearInput();
    std::getline(std::cin, name);

    std::cout << "Enter quantity: ";
    while (!(std::cin >> quantity) || quantity < 0) {
        std::cout << "Invalid input. Enter a non-negative number: ";
        clearInput();
    }

    std::cout << "Enter price: ";
    while (!(std::cin >> price) || price < 0) {
        std::cout << "Invalid input. Enter a non-negative number: ";
        clearInput();
    }

    manager.addProduct(name, quantity, price);
}

// Update existing product
void handleUpdateProduct(InventoryManager& manager) {
    std::cout << "\n--- Update Product ---\n";
    
    int id;
    std::cout << "Enter product ID to update: ";
    while (!(std::cin >> id)) {
        std::cout << "Invalid input. Enter a valid ID: ";
        clearInput();
    }

    auto product = manager.getProduct(id);
    if (!product) {
        std::cout << "Product not found!\n";
        return;
    }

    // Display current product
    std::cout << "\nCurrent product details:\n";
    std::vector<Product> singleProduct = {product.value()};
    displayProducts(singleProduct);

    std::string name;
    int quantity;
    double price;

    std::cout << "\nEnter new product name: ";
    clearInput();
    std::getline(std::cin, name);

    std::cout << "Enter new quantity: ";
    while (!(std::cin >> quantity) || quantity < 0) {
        std::cout << "Invalid input. Enter a non-negative number: ";
        clearInput();
    }

    std::cout << "Enter new price: ";
    while (!(std::cin >> price) || price < 0) {
        std::cout << "Invalid input. Enter a non-negative number: ";
        clearInput();
    }

    manager.updateProduct(id, name, quantity, price);
}

// Delete product
void handleDeleteProduct(InventoryManager& manager) {
    std::cout << "\n--- Delete Product ---\n";
    
    int id;
    std::cout << "Enter product ID to delete: ";
    while (!(std::cin >> id)) {
        std::cout << "Invalid input. Enter a valid ID: ";
        clearInput();
    }

    auto product = manager.getProduct(id);
    if (!product) {
        std::cout << "Product not found!\n";
        return;
    }

    // Display product to be deleted
    std::cout << "\nProduct to delete:\n";
    std::vector<Product> singleProduct = {product.value()};
    displayProducts(singleProduct);

    char confirm;
    std::cout << "\nAre you sure you want to delete this product? (y/n): ";
    std::cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        manager.deleteProduct(id);
    } else {
        std::cout << "Deletion cancelled.\n";
    }
}

// List all products
void handleListProducts(InventoryManager& manager) {
    std::cout << "\n--- All Products ---\n";
    auto products = manager.getAllProducts();
    displayProducts(products);
    std::cout << "\nTotal products: " << manager.getTotalProductCount() << "\n";
}

// Search product
void handleSearchProduct(InventoryManager& manager) {
    std::cout << "\n--- Search Product ---\n";
    std::cout << "1. Search by ID\n";
    std::cout << "2. Search by Name\n";
    std::cout << "Enter choice: ";
    
    int choice;
    while (!(std::cin >> choice) || (choice < 1 || choice > 2)) {
        std::cout << "Invalid choice. Enter 1 or 2: ";
        clearInput();
    }

    if (choice == 1) {
        int id;
        std::cout << "Enter product ID: ";
        while (!(std::cin >> id)) {
            std::cout << "Invalid input. Enter a valid ID: ";
            clearInput();
        }

        auto product = manager.searchById(id);
        if (product) {
            std::vector<Product> result = {product.value()};
            displayProducts(result);
        } else {
            std::cout << "Product not found!\n";
        }
    } else {
        std::string keyword;
        std::cout << "Enter product name (or part of it): ";
        clearInput();
        std::getline(std::cin, keyword);

        auto results = manager.searchByName(keyword);
        if (results.empty()) {
            std::cout << "No products found matching '" << keyword << "'\n";
        } else {
            std::cout << "\nFound " << results.size() << " product(s):\n";
            displayProducts(results);
        }
    }
}

// Update stock levels
void handleUpdateStock(InventoryManager& manager) {
    std::cout << "\n--- Update Stock ---\n";
    
    int id;
    std::cout << "Enter product ID: ";
    while (!(std::cin >> id)) {
        std::cout << "Invalid input. Enter a valid ID: ";
        clearInput();
    }

    auto product = manager.getProduct(id);
    if (!product) {
        std::cout << "Product not found!\n";
        return;
    }

    // Display current product
    std::cout << "\nCurrent product:\n";
    std::vector<Product> singleProduct = {product.value()};
    displayProducts(singleProduct);

    std::cout << "\n1. Set new stock level\n";
    std::cout << "2. Add to stock\n";
    std::cout << "3. Remove from stock\n";
    std::cout << "Enter choice: ";
    
    int choice;
    while (!(std::cin >> choice) || (choice < 1 || choice > 3)) {
        std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        clearInput();
    }

    int amount;
    if (choice == 1) {
        std::cout << "Enter new stock level: ";
        while (!(std::cin >> amount) || amount < 0) {
            std::cout << "Invalid input. Enter a non-negative number: ";
            clearInput();
        }
        manager.updateStock(id, amount);
    } else if (choice == 2) {
        std::cout << "Enter amount to add: ";
        while (!(std::cin >> amount) || amount < 0) {
            std::cout << "Invalid input. Enter a non-negative number: ";
            clearInput();
        }
        manager.adjustStock(id, amount);
        std::cout << "Stock increased successfully\n";
    } else {
        std::cout << "Enter amount to remove: ";
        while (!(std::cin >> amount) || amount < 0) {
            std::cout << "Invalid input. Enter a non-negative number: ";
            clearInput();
        }
        if (manager.adjustStock(id, -amount)) {
            std::cout << "Stock decreased successfully\n";
        }
    }
}

// Display reports
void handleReports(InventoryManager& manager) {
    std::cout << "\n--- Reports ---\n";
    std::cout << "1. Low Stock Items\n";
    std::cout << "2. Total Inventory Value\n";
    std::cout << "3. Inventory Summary\n";
    std::cout << "Enter choice: ";
    
    int choice;
    while (!(std::cin >> choice) || (choice < 1 || choice > 3)) {
        std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        clearInput();
    }

    if (choice == 1) {
        int threshold;
        std::cout << "Enter low stock threshold: ";
        while (!(std::cin >> threshold) || threshold < 0) {
            std::cout << "Invalid input. Enter a non-negative number: ";
            clearInput();
        }

        auto lowStock = manager.getLowStockProducts(threshold);
        std::cout << "\nProducts with stock <= " << threshold << ":\n";
        displayProducts(lowStock);
    } else if (choice == 2) {
        double totalValue = manager.getTotalInventoryValue();
        std::cout << "\nTotal Inventory Value: $" 
                  << std::fixed << std::setprecision(2) << totalValue << "\n";
    } else {
        std::cout << "\n=== Inventory Summary ===\n";
        std::cout << "Total Products: " << manager.getTotalProductCount() << "\n";
        std::cout << "Total Inventory Value: $" 
                  << std::fixed << std::setprecision(2) 
                  << manager.getTotalInventoryValue() << "\n";
        
        auto lowStock = manager.getLowStockProducts(10);
        std::cout << "Low Stock Items (<=10): " << lowStock.size() << "\n";
    }
}

int main() {
    std::cout << "Welcome to InventoryPro-CPP!\n";
    std::cout << "Initializing inventory system...\n";

    // Initialize inventory manager with data file path
    InventoryManager manager("data/inventory.csv");

    bool running = true;
    while (running) {
        displayMenu();
        
        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInput();
            continue;
        }

        switch (choice) {
            case 1:
                handleAddProduct(manager);
                break;
            case 2:
                handleUpdateProduct(manager);
                break;
            case 3:
                handleDeleteProduct(manager);
                break;
            case 4:
                handleListProducts(manager);
                break;
            case 5:
                handleSearchProduct(manager);
                break;
            case 6:
                handleUpdateStock(manager);
                break;
            case 7:
                handleReports(manager);
                break;
            case 8:
                std::cout << "\nSaving inventory...\n";
                if (manager.saveToFile()) {
                    std::cout << "Inventory saved successfully!\n";
                } else {
                    std::cout << "Error saving inventory!\n";
                }
                std::cout << "Thank you for using InventoryPro-CPP. Goodbye!\n";
                running = false;
                break;
            default:
                std::cout << "Invalid choice. Please enter a number between 1 and 8.\n";
        }
    }

    return 0;
}
