#ifndef FILE_STORAGE_H
#define FILE_STORAGE_H

#include <vector>
#include <string>
#include "../model/Product.h"

/**
 * @brief FileStorage utility class for CSV-based persistence
 * 
 * Handles loading and saving products to/from CSV file.
 * CSV format: id,name,quantity,price
 */
class FileStorage {
private:
    std::string filename;

    // Helper methods
    static std::vector<std::string> splitCSV(const std::string& line);
    static std::string escapeCSV(const std::string& str);

public:
    // Constructor
    explicit FileStorage(const std::string& filename);

    // Core operations
    std::vector<Product> loadProducts() const;
    bool saveProducts(const std::vector<Product>& products) const;
    
    // File management
    bool fileExists() const;
    void createEmptyFile() const;
};

#endif // FILE_STORAGE_H
