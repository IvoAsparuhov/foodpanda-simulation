#include "Restaurant.h"

void Restaurant::freeDynamic(){
    if (products) {
        for (size_t i = 0; i < productsCount; ++i) {
            delete[] products[i];
        }
        delete[] products;
    }
}

void Restaurant::copyDynamic(const Restaurant& other){
    char** tempProds = nullptr;
    
    try {
        if (other.productsCapacity > 0) {
            if (!other.products) {
                throw std::invalid_argument("Null pointer given");
            }
            
            tempProds = new char*[other.productsCapacity];
            
            for (size_t i = 0; i < other.productsCapacity; i++) {
                tempProds[i] = nullptr;
            }
            
            for (size_t i = 0; i < other.productsCount; i++) {
                if (!other.products[i]) {
                    throw std::invalid_argument("Null pointer given");
                }
                
                tempProds[i] = new char[strlen(other.products[i]) + 1];
                strcpy(tempProds[i], other.products[i]);
            }
        }
    } catch (...) {
        if (tempProds) {
            for (size_t i = 0; i < other.productsCapacity; i++) {
                delete[] tempProds[i];
            }
            delete[] tempProds;
        }
        throw;
    }
    
    this->products = tempProds;
}

void Restaurant::resize() {
    size_t newCapacity = productsCapacity * 2;
    char** temp = nullptr;

    try {
        temp = new char*[newCapacity];
        
        for (size_t i = 0; i < productsCount; i++) {
            temp[i] = products[i];
        }
    } catch (...) {
        delete[] temp;
        throw;
    }

    delete[] products;
    products = temp;
    productsCapacity = newCapacity;
}

Restaurant::Restaurant() : products(nullptr), productsCapacity(0), productsCount(0) {
    name[0] = '\0';
}

Restaurant::Restaurant(const char* name) : productsCapacity(20), productsCount(0){
    if (!name) throw std::invalid_argument("Null pointer given for restaurant name");
    strcpy(this->name, name);
    this->name[24] = '\0';
    products = new char*[productsCapacity];
}

Restaurant::Restaurant(const Restaurant& other) : productsCapacity(other.productsCapacity), productsCount(other.productsCount), products(nullptr) {
    strcpy(this->name, other.name);
    copyDynamic(other);
}

Restaurant& Restaurant::operator=(const Restaurant& other){
    if (this != &other) {
        Restaurant temp(other);
        
        char tempName[25];
        strcpy(tempName, name);
        strcpy(name, temp.name);
        strcpy(temp.name, tempName);
        
        std::swap(productsCapacity, temp.productsCapacity);
        std::swap(productsCount, temp.productsCount);
        std::swap(products, temp.products);
    }
    return *this;
}

Restaurant::~Restaurant(){
    freeDynamic();
}

void Restaurant::setName(const char* name){
    if (!name) {
        throw std::invalid_argument("Null pointer given for new restaurant name");
    }
    strcpy(this->name, name);
}

const char* Restaurant::getName() const{return this->name;}

void Restaurant::addProduct(const char* product){
    if (!product) throw std::invalid_argument("Null pointer given for product");
    
    if (productsCount == productsCapacity) {
        resize();
    }
    
    char* newProd = new char[strlen(product) + 1];
    strcpy(newProd, product);
    
    products[productsCount] = newProd;
    productsCount++;
}

unsigned int Restaurant::receiveOrder(const Order& order) const{
    for (size_t i = 0; i < order.getProductsCount(); i++) {
        bool found = false;
        for (size_t j = 0; j < productsCount; ++j) {
            if (strcmp(products[j], order.getProduct(i)) == 0) {
                found = true; break;
            }
        }
        if (!found) {
            char errorMsg[256];
            strcpy(errorMsg, "Продуктът '");
            strcat(errorMsg, order.getProduct(i));
            strcat(errorMsg, "' не се предлага тук!");
            throw std::runtime_error(errorMsg);
        }
    }
    return order.getProductsCount() * 10;
}
