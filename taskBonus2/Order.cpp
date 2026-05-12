#include "Order.h"

unsigned int Order::idCounter = 0;

void Order::freeDynamic(){
    delete[] this->receverRestaurantName;
    if (this->products) {
        for (size_t i = 0; i < this->productsCount; i++) {
            delete[] this->products[i];
        }
        delete[] this->products;
    }
}

void Order::copyDynamic(const Order& other){
    char* tempName = nullptr;
    char** tempProds = nullptr;
    
    try {
        if(!other.receverRestaurantName) throw std::invalid_argument("Null pointer given");
        else {
            tempName = new char[strlen(other.receverRestaurantName) + 1];
            strcpy(tempName, other.receverRestaurantName);
        }
        
        if (other.productsCount > 0) {
            if (!other.products) throw std::invalid_argument("Null pointer given");
            
            tempProds = new char*[other.productsCount];
            
            for (size_t i = 0; i < other.productsCount; i++) {
                tempProds[i] = nullptr;
            }
            
            for (size_t i = 0; i < other.productsCount; i++) {
                if (!other.products[i]) throw std::invalid_argument("Null pointer given");
                
                tempProds[i] = new char[strlen(other.products[i]) + 1];
                strcpy(tempProds[i], other.products[i]);
            }
        }
    } catch (...) {
        delete[] tempName;
        if (tempProds) {
            for (size_t i = 0; i < other.productsCount; i++) {
                delete[] tempProds[i];
            }
            delete[] tempProds;
        }
        throw;
    }
    
    this->receverRestaurantName = tempName;
    this->products = tempProds;
}

Order::Order() : receverRestaurantName(nullptr), ID(0), productsCount(0), products(nullptr){}

Order::Order(const char* receverRName, size_t pCount, const char* const* prods)
    : receverRestaurantName(nullptr), productsCount(pCount), products(nullptr)
{
    char* tempName = nullptr;
    char** tempProds = nullptr;
    
    try {
        if (!receverRName) throw std::invalid_argument("Null pointer given");
        else{
            tempName = new char[strlen(receverRName) + 1];
            strcpy(tempName, receverRName);
        }
        
        if(!prods) throw std::invalid_argument("Null pointer given");
        else {
            if (pCount > 0) {
                tempProds = new char*[pCount];
                for(int i = 0; i < pCount; ++i) tempProds[i] = nullptr;
                for(int i = 0; i < pCount; ++i) {
                    tempProds[i] = new char[strlen(prods[i]) + 1];
                    strcpy(tempProds[i], prods[i]);
                }
            }
        }
    } catch (...) {
        delete[] tempName;
        if (tempProds) {
            for(int i = 0; i < pCount; ++i) delete[] tempProds[i];
            delete[] tempProds;
        }
        throw;
    }
    
    this->receverRestaurantName = tempName;
    this->products = tempProds;
    this->ID = ++idCounter;
}

Order::Order(const Order& other) : receverRestaurantName(nullptr), ID(other.ID), productsCount(other.productsCount), products(nullptr){
    copyDynamic(other);
}

Order& Order::operator=(const Order& other){
    if (this != &other) {
        Order temp(other);
        
        std::swap(ID, temp.ID);
        std::swap(productsCount, temp.productsCount);
        std::swap(receverRestaurantName, temp.receverRestaurantName);
        std::swap(products, temp.products);
    }
    return *this;
}

Order::~Order(){
    freeDynamic();
}

unsigned int Order::getId() const{return this->ID;}
const char* Order::getRestaurantName() const{return this->receverRestaurantName;}
size_t Order::getProductsCount() const{return this->productsCount;}
const char* Order::getProduct(int index) const{return this->products[index];}

bool Order::isDuplicate(const Order& other) const{
    if (strcmp(receverRestaurantName, other.receverRestaurantName) != 0 || productsCount != other.productsCount) return false;
    for(size_t i = 0; i < productsCount; i++) {
        if(strcmp(products[i], other.products[i]) != 0) return false;
    }
    return true;
}
