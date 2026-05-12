#pragma once
#include "Restaurant.h"
#include "Order.h"

class Foodpanda{
public:
    
    Foodpanda(size_t restaurantCapacity);
    Foodpanda(const Foodpanda& other) = delete;
    Foodpanda& operator=(const Foodpanda& other) = delete;
    
    void addRestaurant(const Restaurant& r);
    void processConsoleOrders();
    
private:
    Restaurant* restaurants;
    size_t restaurantsCapacity;
    size_t restaurantsCount;
    
    Order* savedOrders;
    size_t ordersCapacity;
    size_t ordersCount;
    
    void resizeOrders();
    void resizeRestaurants();
    void saveOrder(const Order& o);
    void freeDynamic();
};
