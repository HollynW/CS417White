// Hollyn White
// Class: CS417 Topics in Object-Oriented Programming
// File: main.cpp

#include "ShoppingSystem.h"
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

void showDepartments(const Store& store)
{
    std::cout << "\nDepartments\n";
    auto iterator = store.createIterator();
    while (iterator->hasNext())
    {
        std::shared_ptr<Department> department = iterator->next();
        std::cout << department->getID() << ". "
            << department->getName() << " ("
            << department->getType() << ")\n";
    }
}

void showItems(const Department& department)
{
    std::cout << "\nItems in " << department.getName() << "\n";
    auto iterator = department.createIterator();
    while (iterator->hasNext())
    {
        std::shared_ptr<Item> item = iterator->next();
        std::cout << item->getID() << ". " << item->getName()
            << " - $" << std::fixed << std::setprecision(2)
            << item->getPrice() << "\n";
    }
}

int main()
{
    Store& store = Store::GetInstance();
    BookStoreFactory bookFactory;
    MusicStoreFactory musicFactory;
    SoftwareStoreFactory softwareFactory;
    store.addDepartment(bookFactory, "Books", 1);
    store.addDepartment(musicFactory, "Music", 2);
    store.addDepartment(softwareFactory, "Software", 3);
    Department* books = store.findDepartment(1);
    Department* music = store.findDepartment(2);
    Department* software = store.findDepartment(3);

    if (!books || !music || !software)
    {
        std::cout << "Unable to initialize the store.\n";
        return 1;
    }

    std::shared_ptr<Item> novel =
        bookFactory.createItem("Introduction to Super Mario", 101, 1, 40.00);
    std::shared_ptr<Item> textbook =
        bookFactory.createItem("Object-Oriented Design", 102, 1, 55.00);
    std::shared_ptr<Item> album =
        musicFactory.createItem("Example Music Album", 201, 2, 14.00);
    std::shared_ptr<Item> softwareItem =
        softwareFactory.createItem("Programming Software", 301, 3, 75.00);

    books->addItem(novel);
    books->addItem(textbook);
    music->addItem(album);
    software->addItem(softwareItem);

    std::shared_ptr<Customer> customer =
        std::make_shared<Customer>(1, "Steve");

    store.enter(customer);
    books->addObserver(customer.get());
    music->addObserver(customer.get());

    std::cout << "Welcome to " << store.getName() << ", "
        << customer->getName() << "!\n";

    showDepartments(store);
    customer->enterDepartment(*books);
    showItems(*books);
    customer->getShoppingCart().addItem(novel);
    customer->getWishList().addItem(textbook);

    std::shared_ptr<ItemBundle> bookBundle =
        std::make_shared<ItemBundle>("Learning Bundle");
    bookBundle->addComponent(novel);
    bookBundle->addComponent(textbook);
    customer->getShoppingCart().addItem(bookBundle);

    books->reduceItemPrice(101, 35.00);
    std::cout << "\nNotifications\n";
    for (const std::string& message : customer->getNotifications())
    {
        std::cout << "- " << message << "\n";
    }
    std::cout << "\nWish list total: $"
        << customer->getWishList().getTotal() << "\n";
    std::cout << "Shopping cart total: $"
        << customer->getShoppingCart().getTotal() << "\n";

    double checkoutTotal = store.exit(customer->getID());
    std::cout << "\nCheckout total: $"
        << checkoutTotal << "\n";
    std::cout << "Thank you for shopping!\n";

    return 0;
}
