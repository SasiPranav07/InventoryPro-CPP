#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

/**
 * @brief Product model class representing an inventory item
 * 
 * Stores product information: ID, name, quantity, and price.
 * Provides validation and display methods.
 */
class Product {
private:
    int id;
    std::string name;
    int quantity;
    double price;

public:
    // Constructors
    Product();
    Product(int id, const std::string& name, int quantity, double price);

    // Getters
    int getId() const;
    std::string getName() const;
    int getQuantity() const;
    double getPrice() const;

    // Setters with validation
    void setName(const std::string& name);
    void setQuantity(int quantity);
    void setPrice(double price);

    // Business methods
    double getTotalValue() const;
    void display() const;
    
    // Utility
    bool isValid() const;
};

#endif // PRODUCT_H
