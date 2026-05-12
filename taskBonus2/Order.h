#pragma once
#include <iostream>

class Order{
public:
    Order();
    Order(const char* receverRName, size_t pCount, const char* const* prods);
    Order(const Order& other);
    Order& operator=(const Order& other);
    ~Order();
    
    unsigned int getId() const;
    const char* getRestaurantName() const;
    size_t getProductsCount() const;
    const char* getProduct(int index) const;
    
    bool isDuplicate(const Order& other) const;
private:
    char* receverRestaurantName;
    unsigned int ID;
    static unsigned int idCounter;
    size_t productsCount;
    char** products;
    
    void freeDynamic();
    void copyDynamic(const Order& other);
};
