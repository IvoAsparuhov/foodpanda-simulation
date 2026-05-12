#pragma once
#include "Order.h"

class Restaurant{
public:
    
    Restaurant();
    Restaurant(const char* name);
    Restaurant(const Restaurant& other);
    Restaurant& operator=(const Restaurant& other);
    ~Restaurant();
    
    void setName(const char* name);
    const char* getName() const;
    
    void addProduct(const char* product);
    unsigned int receiveOrder(const Order& order) const;
private:
    char name[25];
    char** products;
    size_t productsCount;
    size_t productsCapacity;
    
    void freeDynamic();
    void copyDynamic(const Restaurant& other);
    void resize();
};
