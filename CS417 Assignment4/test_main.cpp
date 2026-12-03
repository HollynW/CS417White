// Hollyn White
// Class: CS417 Topics in Object-Oriented Programming
// File: test_main.cpp

#include "ShoppingSystem.h"
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class TestRunner
{
private:
    int passed;
    int failed;

public:
    TestRunner() : passed(0), failed(0) {}

    void run(const std::string& name, const std::function<void()>& test)
    {
        try
        {
            test();
            passed++;
            std::cout << "[PASS] " << name << "\n";
        }
        catch (const std::exception& error)
        {
            failed++;
            std::cout << "[FAIL] " << name << ": " << error.what() << "\n";
        }
    }

    void expectTrue(bool condition, const std::string& message)
    {
        if (!condition)
        {
            throw std::runtime_error(message);
        }
    }

    void expectEqual(int actual, int expected, const std::string& message)
    {
        if (actual != expected)
        {
            throw std::runtime_error(message);
        }
    }

    void expectNear(double actual, double expected, const std::string& message)
    {
        if (std::fabs(actual - expected) > 0.0001)
        {
            throw std::runtime_error(message);
        }
    }

    void printSummary() const
    {
        std::cout << "\n" << passed << " passed, "
            << failed << " failed.\n";
    }

    int getFailures() const { return failed; }
};

int main()
{
    TestRunner tests;
    Store& store = Store::GetInstance();

    tests.run("Singleton returns the same Store instance", [&]()
        {
            Store& first = Store::GetInstance();
            Store& second = Store::GetInstance();
            tests.expectTrue(&first == &second, "Store references are different.");
        });

    tests.run("Factory Method creates the requested department", [&]()
        {
            store.clearForTesting();
            BookDepartmentCreator creator;
            store.addDepartment(creator, "Books", 1);

            Department* department = store.findDepartment(1);
            tests.expectTrue(department != nullptr, "Department was not created.");
            tests.expectTrue(department->getType() == "Books",
                "Incorrect department type.");
        });

    tests.run("Abstract Factory creates related department and item", [&]()
        {
            store.clearForTesting();
            MusicStoreFactory factory;
            store.addDepartment(factory, "Music", 2);

            std::shared_ptr<Item> item =
                factory.createItem("Album", 20, 2, 12.50);

            tests.expectTrue(store.findDepartment(2) != nullptr,
                "Department was not created.");
            tests.expectTrue(item != nullptr, "Item was not created.");
            tests.expectNear(item->getPrice(), 12.50, "Item price is incorrect.");
        });

    tests.run("Observer receives new-item and price-reduction notifications", [&]()
        {
            store.clearForTesting();
            BookDepartmentCreator creator;
            store.addDepartment(creator, "Books", 3);

            Department* department = store.findDepartment(3);
            Customer customer(30, "Taylor");
            department->addObserver(&customer);

            std::shared_ptr<Item> item =
                std::make_shared<Item>("Textbook", 31, 3, 80.00);

            department->addItem(item);
            bool reduced = department->reduceItemPrice(31, 65.00);

            tests.expectTrue(reduced, "Price reduction did not occur.");
            tests.expectEqual(static_cast<int>(customer.getNotifications().size()),
                2, "Customer should receive two notifications.");
            tests.expectNear(item->getPrice(), 65.00, "Reduced price is incorrect.");
        });

    tests.run("Observer can be removed", [&]()
        {
            store.clearForTesting();
            BookDepartmentCreator creator;
            store.addDepartment(creator, "Books", 4);

            Department* department = store.findDepartment(4);
            Customer customer(40, "Morgan");
            department->addObserver(&customer);
            department->removeObserver(&customer);

            department->addItem(std::make_shared<Item>("Novel", 41, 4, 10.00));
            tests.expectEqual(static_cast<int>(customer.getNotifications().size()),
                0, "Removed observer received a notification.");
        });

    tests.run("Composite calculates the total of an item bundle", [&]()
        {
            std::shared_ptr<Item> first =
                std::make_shared<Item>("Book", 1, 1, 20.00);
            std::shared_ptr<Item> second =
                std::make_shared<Item>("Album", 2, 2, 15.00);

            ItemBundle bundle("Book and Album Bundle");
            bundle.addComponent(first);
            bundle.addComponent(second);

            tests.expectNear(bundle.getPrice(), 35.00,
                "Bundle total is incorrect.");
        });

    tests.run("Shopping cart adds, removes, and totals items", [&]()
        {
            ShoppingCart cart;
            std::shared_ptr<Item> first =
                std::make_shared<Item>("Pen", 1, 1, 2.50);
            std::shared_ptr<Item> second =
                std::make_shared<Item>("Notebook", 2, 1, 4.50);

            cart.addItem(first);
            cart.addItem(second);
            tests.expectNear(cart.getTotal(), 7.00, "Initial total is incorrect.");

            tests.expectTrue(cart.removeItem(first), "Item was not removed.");
            tests.expectNear(cart.getTotal(), 4.50, "Total after removal is incorrect.");
        });

    tests.run("Iterator visits every item in a list", [&]()
        {
            ShoppingCart cart;
            cart.addItem(std::make_shared<Item>("A", 1, 1, 1.00));
            cart.addItem(std::make_shared<Item>("B", 2, 1, 2.00));
            cart.addItem(std::make_shared<Item>("C", 3, 1, 3.00));

            auto iterator = cart.createIterator();
            int count = 0;
            while (iterator->hasNext())
            {
                iterator->next();
                count++;
            }

            tests.expectEqual(count, 3, "Iterator did not visit all items.");
        });

    tests.run("Customer can enter and leave a department", [&]()
        {
            BookDepartment department("Books", 5);
            Customer customer(50, "Jamie");

            customer.enterDepartment(department);
            tests.expectTrue(customer.getCurrentDepartment() == &department,
                "Customer did not enter department.");
            tests.expectEqual(static_cast<int>(department.getCustomerCount()),
                1, "Department did not record customer.");

            customer.leaveDepartment();
            tests.expectTrue(customer.getCurrentDepartment() == nullptr,
                "Customer did not leave department.");
            tests.expectEqual(static_cast<int>(department.getCustomerCount()),
                0, "Department did not remove customer.");
        });

    tests.run("Customer checkout returns total and empties cart", [&]()
        {
            Customer customer(60, "Casey");
            customer.getShoppingCart().addItem(
                std::make_shared<Item>("Keyboard", 1, 1, 25.00));
            customer.getShoppingCart().addItem(
                std::make_shared<Item>("Mouse", 2, 1, 15.00));

            double total = customer.checkout();

            tests.expectNear(total, 40.00, "Checkout total is incorrect.");
            tests.expectNear(customer.getShoppingCart().getTotal(), 0.00,
                "Cart was not emptied.");
        });

    tests.run("Store exit checks out and removes the customer", [&]()
        {
            store.clearForTesting();
            std::shared_ptr<Customer> customer =
                std::make_shared<Customer>(70, "Jordan");
            customer->getShoppingCart().addItem(
                std::make_shared<Item>("Headphones", 1, 1, 30.00));

            store.enter(customer);
            double total = store.exit(70);

            tests.expectNear(total, 30.00, "Store checkout total is incorrect.");
            tests.expectEqual(static_cast<int>(store.getCustomers().size()),
                0, "Customer was not removed from Store.");
        });

    tests.printSummary();
    store.clearForTesting();

    return tests.getFailures() == 0 ? 0 : 1;
}
