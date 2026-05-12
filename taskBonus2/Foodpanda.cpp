#include "Foodpanda.h"

void Foodpanda::resizeOrders(){
    size_t newCapacity = ordersCapacity * 2;
    Order* temp = nullptr;
    
    try {
        temp = new Order[newCapacity];
        for (size_t i = 0; i < ordersCount; i++) {
            temp[i] = savedOrders[i];
        }
    } catch (...) {
        delete[] temp;
        throw;
    }
    
    delete[] savedOrders;
    savedOrders = temp;
    ordersCapacity = newCapacity;
}

void Foodpanda::resizeRestaurants(){
    size_t newCapacity = restaurantsCapacity * 2;
    Restaurant* temp = nullptr;
    
    try {
        temp = new Restaurant[newCapacity];
        for (size_t i = 0; i < restaurantsCount; i++) {
            temp[i] = restaurants[i];
        }
    } catch (...) {
        delete[] temp;
        throw;
    }
    
    delete[] restaurants;
    restaurants = temp;
    restaurantsCapacity = newCapacity;
}

void Foodpanda::saveOrder(const Order& o){
    if (ordersCount == ordersCapacity) {
        resizeOrders();
    }
    savedOrders[ordersCount] = o;
    ordersCount++;
}

void Foodpanda::freeDynamic(){
    delete[] restaurants;
    delete[] savedOrders;
}

Foodpanda::Foodpanda(size_t restaurantCapacity) : restaurants(nullptr), restaurantsCapacity(restaurantCapacity), restaurantsCount(0), savedOrders(nullptr), ordersCapacity(20), ordersCount(0){
    Restaurant* tempRest = nullptr;
    Order* tempOrders = nullptr;
    
    try {
        tempRest = new Restaurant[restaurantsCapacity];
        tempOrders = new Order[ordersCapacity];
    } catch (...) {
        delete[] tempRest;
        delete[] tempOrders;
        throw;
    }
    
    this->restaurants = tempRest;
    this->savedOrders = tempOrders;
}

void Foodpanda::addRestaurant(const Restaurant& r){
    if(restaurantsCount == restaurantsCapacity) {
        resizeRestaurants();
    }
    
    restaurants[restaurantsCount] = r;
    restaurantsCount++;
}

void Foodpanda::processConsoleOrders(){
    std::cout << "How many orders do you want to enter? ";
    size_t ordersToProcess;
    std::cin >> ordersToProcess;
    
    for (size_t k = 0; k < ordersToProcess; k++) {
        std::cout << "Creating order\n";
        std::cout << "Input restaurant name: ";
        char rName[256];
        std::cin >> rName;
        
        std::cout << "Enter the number of products in the order: ";
        size_t pCount;
        std::cin >> pCount;
        
        char** tempProds = nullptr;
        
        try {
            if (pCount > 0) {
                tempProds = new char*[pCount];
                for (size_t i = 0; i < pCount; i++) tempProds[i] = nullptr;
                
                char buffer[256];
                std::cout << "Input the names of " << pCount << " products:\n";
                for (size_t i = 0; i < pCount; i++) {
                    std::cin >> buffer;
                    tempProds[i] = new char[strlen(buffer) + 1];
                    strcpy(tempProds[i], buffer);
                }
            }
            
            Order currentOrder(rName, pCount, tempProds);
            
            if (tempProds) {
                for (size_t i = 0; i < pCount; i++) delete[] tempProds[i];
                delete[] tempProds;
                tempProds = nullptr;
            }
            
            bool isRepeated = false;
            for (size_t i = 0; i < ordersCount; i++) {
                if (savedOrders[i].isDuplicate(currentOrder)) {
                    isRepeated = true; break;
                }
            }
            
            if (isRepeated) {
                std::cout << "The order is repeated! (Invalid)\n";
                continue;
            }
            
            Restaurant* targetRes = nullptr;
            for (size_t i = 0; i < restaurantsCount; i++) {
                if (strcmp(restaurants[i].getName(), rName) == 0) {
                    targetRes = &restaurants[i];
                    break;
                }
            }
            
            if (targetRes == nullptr) {
                std::cout << "Invalid order. The restaurant does not exist.\n";
                continue;
            }
            
            int deliveryTime = targetRes->receiveOrder(currentOrder);
            std::cout << "Successful order (ID: " << currentOrder.getId() << ")!     " << deliveryTime << " min.\n";
            
            saveOrder(currentOrder);
            
        } catch (const std::exception& e) {
            if (tempProds) {
                for (size_t i = 0; i < pCount; i++) delete[] tempProds[i];
                delete[] tempProds;
            }
            std::cout << "[Restaurant Error / Input error]" << e.what() << "\n";
        } catch (...) {
            if (tempProds) {
                for (size_t i = 0; i < pCount; ++i) delete[] tempProds[i];
                delete[] tempProds;
            }
            std::cout << "[System Error] Out of memory!\n";
        }
    }
}
