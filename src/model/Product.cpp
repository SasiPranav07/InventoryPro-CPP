#include "Product.h"
#include <iomanip>

// Default constructor
Product::Product() : id(0), name(""), quantity(0), price(0.0) {}

// Parameterized constructor
Product::Product(int id, const std::string& name, int quantity, double price)
    : id(id), name(name), quantity(quantity), price(price) {}

// Getters
int Product::getId() const {
    return id;
}

std::string Product::getName() const {
    return name;
}

int Product::getQuantity() const {
    return quantity;
}

double Product::getPrice() const {
    return price;
}

// Setters with validation
void Product::setName(const std::string& name) {
    if (!name.empty()) {
        this->name = name;
    }
}

void Product::setQuantity(int quantity) {
    if (quantity >= 0) {
        this->quantity = quantity;
    }
}

void Product::setPrice(double price) {
    if (price >= 0.0) {
        this->price = price;
    }
}

// Calculate total value (price * quantity)
double Product::getTotalValue() const {
    return price * quantity;
}

// Display product information in formatted manner
void Product::display() const {
    std::cout << std::left 
              << std::setw(8) << id 
              << std::setw(25) << name 
              << std::setw(12) << quantity 
              << std::setw(12) << std::fixed << std::setprecision(2) << price
              << std::setw(12) << std::fixed << std::setprecision(2) << getTotalValue()
              << std::endl;
}

// Validate product data
bool Product::isValid() const {
    return id > 0 && !name.empty() && quantity >= 0 && price >= 0.0;
}
