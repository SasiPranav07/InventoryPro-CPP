#include "FileStorage.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <filesystem>

// Constructor
FileStorage::FileStorage(const std::string& filename) : filename(filename) {}

// Check if file exists
bool FileStorage::fileExists() const {
    std::ifstream file(filename);
    return file.good();
}

// Create empty CSV file with header
void FileStorage::createEmptyFile() const {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << "id,name,quantity,price\n";
        file.close();
        std::cout << "Created new inventory file: " << filename << std::endl;
    }
}

// Split CSV line into tokens, handling quoted fields per RFC 4180
std::vector<std::string> FileStorage::splitCSV(const std::string& line) {
    std::vector<std::string> tokens;
    std::string token;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                // Check for escaped quote (double-quote)
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    token += '"';
                    ++i;  // Skip next quote
                } else {
                    inQuotes = false;  // End of quoted field
                }
            } else {
                token += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;  // Start of quoted field
            } else if (ch == ',') {
                tokens.push_back(token);
                token.clear();
            } else {
                token += ch;
            }
        }
    }
    tokens.push_back(token);
    return tokens;
}

// Escape CSV field if it contains comma or quotes
std::string FileStorage::escapeCSV(const std::string& str) {
    if (str.find(',') != std::string::npos || str.find('"') != std::string::npos) {
        std::string escaped = "\"";
        for (char ch : str) {
            if (ch == '"') {
                escaped += "\"\"";  // Escape quotes by doubling them
            } else {
                escaped += ch;
            }
        }
        escaped += "\"";
        return escaped;
    }
    return str;
}

// Load products from CSV file
std::vector<Product> FileStorage::loadProducts() const {
    std::vector<Product> products;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Warning: Could not open file: " << filename << std::endl;
        return products;
    }

    std::string line;
    bool isHeader = true;

    while (std::getline(file, line)) {
        // Skip header row
        if (isHeader) {
            isHeader = false;
            continue;
        }

        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        // Parse CSV line
        std::vector<std::string> tokens = splitCSV(line);
        
        if (tokens.size() >= 4) {
            try {
                int id = std::stoi(tokens[0]);
                std::string name = tokens[1];
                int quantity = std::stoi(tokens[2]);
                double price = std::stod(tokens[3]);

                Product product(id, name, quantity, price);
                if (product.isValid()) {
                    products.push_back(product);
                } else {
                    std::cerr << "Invalid product data in line: " << line << std::endl;
                }
            } catch (const std::exception& e) {
                std::cerr << "Error parsing line: " << line << " - " << e.what() << std::endl;
            }
        }
    }

    file.close();
    std::cout << "Loaded " << products.size() << " products from " << filename << std::endl;
    return products;
}

// Save products to CSV file
bool FileStorage::saveProducts(const std::vector<Product>& products) const {
    // Ensure directory exists
    std::filesystem::path filePath(filename);
    std::filesystem::path dirPath = filePath.parent_path();
    
    if (!dirPath.empty() && !std::filesystem::exists(dirPath)) {
        std::filesystem::create_directories(dirPath);
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }

    // Write header
    file << "id,name,quantity,price\n";

    // Write products
    for (const auto& product : products) {
        file << product.getId() << ","
             << escapeCSV(product.getName()) << ","
             << product.getQuantity() << ","
             << std::fixed << std::setprecision(2) << product.getPrice() << "\n";
    }

    file.close();
    std::cout << "Saved " << products.size() << " products to " << filename << std::endl;
    return true;
}
