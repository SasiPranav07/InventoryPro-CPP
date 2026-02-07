#include "InventoryManager.h"
#include <algorithm>
#include <cctype>
#include <iostream>

// Constructor
InventoryManager::InventoryManager(const std::string& filename)
    : storage(filename), nextId(1) {
    loadFromFile();
}

// Generate next available ID
int InventoryManager::generateNextId() {
    return nextId++;
}

// Rebuild ID index after loading from file
void InventoryManager::rebuildIndex() {
    int maxId = 0;
    for (const auto& [id, product] : products) {
        if (id > maxId) {
            maxId = id;
        }
    }
    nextId = maxId + 1;
}

// Add a new product
bool InventoryManager::addProduct(const std::string& name, int quantity, double price) {
    if (name.empty() || quantity < 0 || price < 0) {
        std::cerr << "Error: Invalid product data" << std::endl;
        return false;
    }

    int id = generateNextId();
    Product product(id, name, quantity, price);
    products[id] = product;
    
    std::cout << "Product added successfully with ID: " << id << std::endl;
    return true;
}

// Update existing product
bool InventoryManager::updateProduct(int id, const std::string& name, int quantity, double price) {
    auto it = products.find(id);
    if (it == products.end()) {
        std::cerr << "Error: Product with ID " << id << " not found" << std::endl;
        return false;
    }

    if (name.empty() || quantity < 0 || price < 0) {
        std::cerr << "Error: Invalid product data" << std::endl;
        return false;
    }

    it->second.setName(name);
    it->second.setQuantity(quantity);
    it->second.setPrice(price);
    
    std::cout << "Product updated successfully" << std::endl;
    return true;
}

// Delete a product
bool InventoryManager::deleteProduct(int id) {
    auto it = products.find(id);
    if (it == products.end()) {
        std::cerr << "Error: Product with ID " << id << " not found" << std::endl;
        return false;
    }

    products.erase(it);
    std::cout << "Product deleted successfully" << std::endl;
    return true;
}

// Get single product by ID
std::optional<Product> InventoryManager::getProduct(int id) const {
    auto it = products.find(id);
    if (it != products.end()) {
        return it->second;
    }
    return std::nullopt;
}

// Get all products as a vector
std::vector<Product> InventoryManager::getAllProducts() const {
    std::vector<Product> result;
    result.reserve(products.size());
    
    for (const auto& [id, product] : products) {
        result.push_back(product);
    }
    
    // Sort by ID for consistent display
    std::sort(result.begin(), result.end(), 
              [](const Product& a, const Product& b) {
                  return a.getId() < b.getId();
              });
    
    return result;
}

// Search products by name (case-insensitive partial match)
std::vector<Product> InventoryManager::searchByName(const std::string& keyword) const {
    std::vector<Product> results;
    std::string lowerKeyword = keyword;
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

    for (const auto& [id, product] : products) {
        std::string lowerName = product.getName();
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
        
        if (lowerName.find(lowerKeyword) != std::string::npos) {
            results.push_back(product);
        }
    }
    
    return results;
}

// Search product by ID
std::optional<Product> InventoryManager::searchById(int id) const {
    return getProduct(id);
}

// Update stock quantity
bool InventoryManager::updateStock(int id, int newQuantity) {
    auto it = products.find(id);
    if (it == products.end()) {
        std::cerr << "Error: Product with ID " << id << " not found" << std::endl;
        return false;
    }

    if (newQuantity < 0) {
        std::cerr << "Error: Quantity cannot be negative" << std::endl;
        return false;
    }

    it->second.setQuantity(newQuantity);
    std::cout << "Stock updated successfully" << std::endl;
    return true;
}

// Adjust stock by delta (increase or decrease)
bool InventoryManager::adjustStock(int id, int delta) {
    auto it = products.find(id);
    if (it == products.end()) {
        std::cerr << "Error: Product with ID " << id << " not found" << std::endl;
        return false;
    }

    int newQuantity = it->second.getQuantity() + delta;
    if (newQuantity < 0) {
        std::cerr << "Error: Insufficient stock" << std::endl;
        return false;
    }

    it->second.setQuantity(newQuantity);
    return true;
}

// Get products with low stock
std::vector<Product> InventoryManager::getLowStockProducts(int threshold) const {
    std::vector<Product> lowStock;
    
    for (const auto& [id, product] : products) {
        if (product.getQuantity() <= threshold) {
            lowStock.push_back(product);
        }
    }
    
    // Sort by quantity (lowest first)
    std::sort(lowStock.begin(), lowStock.end(),
              [](const Product& a, const Product& b) {
                  return a.getQuantity() < b.getQuantity();
              });
    
    return lowStock;
}

// Calculate total inventory value
double InventoryManager::getTotalInventoryValue() const {
    double total = 0.0;
    for (const auto& [id, product] : products) {
        total += product.getTotalValue();
    }
    return total;
}

// Get total product count
int InventoryManager::getTotalProductCount() const {
    return static_cast<int>(products.size());
}

// Load products from file
bool InventoryManager::loadFromFile() {
    if (!storage.fileExists()) {
        std::cout << "Inventory file not found. Starting with empty inventory." << std::endl;
        storage.createEmptyFile();
        return true;
    }

    std::vector<Product> loadedProducts = storage.loadProducts();
    products.clear();
    
    for (const auto& product : loadedProducts) {
        products[product.getId()] = product;
    }
    
    rebuildIndex();
    return true;
}

// Save products to file
bool InventoryManager::saveToFile() const {
    std::vector<Product> productList = getAllProducts();
    return storage.saveProducts(productList);
}

// Check if product exists
bool InventoryManager::productExists(int id) const {
    return products.find(id) != products.end();
}
