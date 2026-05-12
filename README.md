# Foodpanda Simulation

A C++ console application simulating a food ordering platform similar to Foodpanda/Glovo.

## Features
- Add restaurants with their product menus
- Place orders from the console
- Duplicate order detection
- Dynamic memory management (Rule of Three)
- Exception handling for invalid input and memory errors

## How to Use

1. The program starts with two pre-loaded restaurants:
   - **PizzaHouse** — Margherita, Pepperoni
   - **BurgerKing** — Cheeseburger

2. Enter how many orders you want to place.

3. For each order, enter:
   - Restaurant name (e.g. `PizzaHouse`)
   - Number of products
   - Product names one by one

4. The system validates each order:
   - If the restaurant doesn't exist → `Invalid order`
   - If the order is a duplicate → `The order is repeated`
   - If successful → prints the order ID and estimated delivery time

**Example:**

> How many orders do you want to enter? 1
> Creating order
> Input restaurant name: PizzaHouse
> Enter the number of products in the order: 2
> Input the names of 2 products: Margherita Pepperoni
> Successful order (ID: 1)! Delivery time: X min.

## Project Structure

| File | Description |
|------|-------------|
| `main.cpp` | Entry point, sets up restaurants and starts order processing |
| `Foodpanda.h / Foodpanda.cpp` | Core system — manages restaurants and saved orders |
| `Restaurant.h / Restaurant.cpp` | Restaurant class with dynamic product list |
| `Order.h / Order.cpp` | Order class with unique ID and duplicate detection |

## Technologies
- C++
- Dynamic memory management (heap allocation, Rule of Three)
- Exception handling (std::bad_alloc, std::invalid_argument, std::runtime_error)
- OOP (classes, constructors, destructors, copy constructor, assignment operator)
