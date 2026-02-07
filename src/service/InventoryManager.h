#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include <vector>
#include <unordered_map>
#include <optional>
#include "../model/Product.h"
#include "../util/FileStorage.h"

/**
 * @brief InventoryManager service class handling business logic
 * 
 * Manages CRUD operations, search, stock updates, and reporting.
 * Uses in-memory storage with file persistence.
 */
class InventoryManager {
private:
    std::unordered_map<int, Product> products;  // Fast lookup by ID
    FileStorage storage;
    int nextId;

    // Helper methods
    int generateNextId();
    void rebuildIndex();

public:
    // Constructor
    explicit InventoryManager(const std::string& filename);

    // CRUD Operations
    bool addProduct(const std::string& name, int quantity, double price);
    bool updateProduct(int id, const std::string& name, int quantity, double price);
    bool deleteProduct(int id);
    
    // Retrieval
    std::optional<Product> getProduct(int id) const;
    std::vector<Product> getAllProducts() const;
    
    // Search
    std::vector<Product> searchByName(const std::string& keyword) const;
    std::optional<Product> searchById(int id) const;
    
    // Stock Management
    bool updateStock(int id, int newQuantity);
    bool adjustStock(int id, int delta);  // Increase/decrease stock
    
    // Reports
    std::vector<Product> getLowStockProducts(int threshold) const;
    double getTotalInventoryValue() const;
    int getTotalProductCount() const;
    
    // Persistence
    bool loadFromFile();
    bool saveToFile() const;
    
    // Validation
    bool productExists(int id) const;
};

#endif // INVENTORY_MANAGER_H
