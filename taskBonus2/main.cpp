#include <iostream>
#include "Foodpanda.h"

int main(int argc, const char * argv[]) {
    try {
        Foodpanda system(5);
        
        Restaurant pizzaPlace("PizzaHouse");
        pizzaPlace.addProduct("Margherita");
        pizzaPlace.addProduct("Pepperoni");
        
        Restaurant burgerPlace("BurgerKing");
        burgerPlace.addProduct("Cheeseburger");
        
        system.addRestaurant(pizzaPlace);
        system.addRestaurant(burgerPlace);
        
        system.processConsoleOrders();
        
    } catch (const std::bad_alloc& e) {
        std::cerr << "Out of memory:" << e.what() << '\n';
        return 1;
    } catch (const std::invalid_argument& e) {
        std::cerr << "An invalid argument was provided:" << e.what() << '\n';
        return 1;
    } catch (const std::runtime_error& e) {
        std::cerr << "Logical error:" << e.what() << '\n';
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected standard error:" << e.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "A completely unknown exception has occurred!\n";
        return 1;
    }
    
    return 0;
}
