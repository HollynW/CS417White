// Hollyn White
// Class: CS417 Topics in Object-Oriented Programming
// File: ShoppingSystem.hpp

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <typename T>
class Iterator
{
public:
    virtual bool hasNext() const = 0;
    virtual T next() = 0;
    virtual ~Iterator() {}
};

template <typename T>
class VectorIterator : public Iterator<T>
{
private:
    const std::vector<T>& collection;
    std::size_t index;

public:
    VectorIterator(const std::vector<T>& values)
        : collection(values), index(0)
    {
    }

    bool hasNext() const override
    {
        return index < collection.size();
    }

    T next() override
    {
        if (!hasNext())
        {
            throw std::out_of_range("Iterator has no next element.");
        }

        return collection[index++];
    }
};

template <typename T>
class Iterable
{
public:
    virtual std::unique_ptr<Iterator<T>> createIterator() const = 0;
    virtual ~Iterable() {}
};

class ItemComponent
{
public:
    virtual std::string getName() const = 0;
    virtual double getPrice() const = 0;
    virtual ~ItemComponent() {}
};

class Item : public ItemComponent
{
private:
    std::string name;
    int id;
    int departmentID;
    double price;

public:
    Item(const std::string& itemName, int itemID,
        int deptID, double itemPrice)
        : name(itemName), id(itemID),
        departmentID(deptID), price(itemPrice)
    {
        if (price < 0)
        {
            throw std::invalid_argument("Item price cannot be negative.");
        }
    }

    std::string getName() const override { return name; }
    double getPrice() const override { return price; }
    int getID() const { return id; }
    int getDepartmentID() const { return departmentID; }

    void setPrice(double newPrice)
    {
        if (newPrice < 0)
        {
            throw std::invalid_argument("Item price cannot be negative.");
        }
        price = newPrice;
    }
};

class ItemBundle : public ItemComponent
{
private:
    std::string name;
    std::vector<std::shared_ptr<ItemComponent>> components;

public:
    explicit ItemBundle(const std::string& bundleName) : name(bundleName) {}

    void addComponent(const std::shared_ptr<ItemComponent>& component)
    {
        if (component)
        {
            components.push_back(component);
        }
    }

    bool removeComponent(const std::shared_ptr<ItemComponent>& component)
    {
        auto found = std::find(components.begin(), components.end(), component);
        if (found == components.end())
        {
            return false;
        }
        components.erase(found);
        return true;
    }

    std::string getName() const override { return name; }

    double getPrice() const override
    {
        double total = 0.0;
        for (const auto& component : components)
        {
            total += component->getPrice();
        }
        return total;
    }

    std::unique_ptr<Iterator<std::shared_ptr<ItemComponent>>> createIterator() const
    {
        return std::unique_ptr<Iterator<std::shared_ptr<ItemComponent>>>(
            new VectorIterator<std::shared_ptr<ItemComponent>>(components));
    }
};

class ItemList : public Iterable<std::shared_ptr<ItemComponent>>
{
protected:
    std::vector<std::shared_ptr<ItemComponent>> items;

public:
    virtual ~ItemList() {}

    void addItem(const std::shared_ptr<ItemComponent>& item)
    {
        if (item)
        {
            items.push_back(item);
        }
    }

    bool removeItem(const std::shared_ptr<ItemComponent>& item)
    {
        auto found = std::find(items.begin(), items.end(), item);
        if (found == items.end())
        {
            return false;
        }
        items.erase(found);
        return true;
    }

    const std::vector<std::shared_ptr<ItemComponent>>& getItems() const
    {
        return items;
    }

    double getTotal() const
    {
        double total = 0.0;
        for (const auto& item : items)
        {
            total += item->getPrice();
        }
        return total;
    }

    void clear()
    {
        items.clear();
    }

    std::unique_ptr<Iterator<std::shared_ptr<ItemComponent>>> createIterator() const override
    {
        return std::unique_ptr<Iterator<std::shared_ptr<ItemComponent>>>(
            new VectorIterator<std::shared_ptr<ItemComponent>>(items));
    }
};

class ShoppingCart : public ItemList {};
class WishList : public ItemList {};

class Observer
{
public:
    virtual void update(const std::string& message) = 0;
    virtual ~Observer() {}
};

class Subject
{
public:
    virtual void addObserver(Observer* observer) = 0;
    virtual void removeObserver(Observer* observer) = 0;
    virtual void notifyObservers(const std::string& message) = 0;
    virtual ~Subject() {}
};

class Customer;

class Department : public Subject, public Iterable<std::shared_ptr<Item>>
{
private:
    std::string name;
    int departmentID;
    std::vector<std::shared_ptr<Item>> items;
    std::vector<Observer*> observers;
    std::vector<Customer*> customers;

protected:
    Department(const std::string& departmentName, int id)
        : name(departmentName), departmentID(id)
    {
    }

public:
    virtual std::string getType() const = 0;
    virtual ~Department() {}

    std::string getName() const { return name; }
    int getID() const { return departmentID; }

    void addObserver(Observer* observer) override
    {
        if (observer &&
            std::find(observers.begin(), observers.end(), observer) == observers.end())
        {
            observers.push_back(observer);
        }
    }

    void removeObserver(Observer* observer) override
    {
        observers.erase(std::remove(observers.begin(), observers.end(), observer),
            observers.end());
    }

    void notifyObservers(const std::string& message) override
    {
        std::vector<Observer*> currentObservers = observers;
        for (Observer* observer : currentObservers)
        {
            if (observer)
            {
                observer->update(message);
            }
        }
    }

    void addItem(const std::shared_ptr<Item>& item)
    {
        if (item && item->getDepartmentID() == departmentID)
        {
            items.push_back(item);
            notifyObservers("New item in " + name + ": " + item->getName());
        }
    }

    bool reduceItemPrice(int itemID, double newPrice)
    {
        for (const auto& item : items)
        {
            if (item->getID() == itemID)
            {
                if (newPrice < 0 || newPrice >= item->getPrice())
                {
                    return false;
                }

                item->setPrice(newPrice);
                notifyObservers("Price reduced in " + name + ": " + item->getName());
                return true;
            }
        }
        return false;
    }

    const std::vector<std::shared_ptr<Item>>& getItems() const { return items; }

    std::unique_ptr<Iterator<std::shared_ptr<Item>>> createIterator() const override
    {
        return std::unique_ptr<Iterator<std::shared_ptr<Item>>>(
            new VectorIterator<std::shared_ptr<Item>>(items));
    }

    void enter(Customer* customer)
    {
        if (customer &&
            std::find(customers.begin(), customers.end(), customer) == customers.end())
        {
            customers.push_back(customer);
        }
    }

    void exit(Customer* customer)
    {
        customers.erase(std::remove(customers.begin(), customers.end(), customer),
            customers.end());
    }

    std::size_t getCustomerCount() const { return customers.size(); }
};

class BookDepartment : public Department
{
public:
    BookDepartment(const std::string& name, int id) : Department(name, id) {}
    std::string getType() const override { return "Books"; }
};

class MusicDepartment : public Department
{
public:
    MusicDepartment(const std::string& name, int id) : Department(name, id) {}
    std::string getType() const override { return "Music"; }
};

class SoftwareDepartment : public Department
{
public:
    SoftwareDepartment(const std::string& name, int id) : Department(name, id) {}
    std::string getType() const override { return "Software"; }
};

class VideoDepartment : public Department
{
public:
    VideoDepartment(const std::string& name, int id) : Department(name, id) {}
    std::string getType() const override { return "Video"; }
};

class DepartmentCreator
{
public:
    virtual std::unique_ptr<Department> createDepartment(
        const std::string& name, int id) const = 0;
    virtual ~DepartmentCreator() {}
};

class BookDepartmentCreator : public DepartmentCreator
{
public:
    std::unique_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::unique_ptr<Department>(new BookDepartment(name, id));
    }
};

class MusicDepartmentCreator : public DepartmentCreator
{
public:
    std::unique_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::unique_ptr<Department>(new MusicDepartment(name, id));
    }
};

class SoftwareDepartmentCreator : public DepartmentCreator
{
public:
    std::unique_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::unique_ptr<Department>(new SoftwareDepartment(name, id));
    }
};

class VideoDepartmentCreator : public DepartmentCreator
{
public:
    std::unique_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::unique_ptr<Department>(new VideoDepartment(name, id));
    }
};

class StoreFamilyFactory
{
public:
    virtual std::shared_ptr<Department> createDepartment(
        const std::string& name, int id) const = 0;

    virtual std::shared_ptr<Item> createItem(
        const std::string& name, int itemID, int departmentID, double price) const = 0;

    virtual ~StoreFamilyFactory() {}
};

class BookStoreFactory : public StoreFamilyFactory
{
public:
    std::shared_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::make_shared<BookDepartment>(name, id);
    }

    std::shared_ptr<Item> createItem(
        const std::string& name, int itemID, int departmentID, double price) const override
    {
        return std::make_shared<Item>(name, itemID, departmentID, price);
    }
};

class MusicStoreFactory : public StoreFamilyFactory
{
public:
    std::shared_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::make_shared<MusicDepartment>(name, id);
    }

    std::shared_ptr<Item> createItem(
        const std::string& name, int itemID, int departmentID, double price) const override
    {
        return std::make_shared<Item>(name, itemID, departmentID, price);
    }
};

class SoftwareStoreFactory : public StoreFamilyFactory
{
public:
    std::shared_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::make_shared<SoftwareDepartment>(name, id);
    }

    std::shared_ptr<Item> createItem(
        const std::string& name, int itemID, int departmentID, double price) const override
    {
        return std::make_shared<Item>(name, itemID, departmentID, price);
    }
};

class VideoStoreFactory : public StoreFamilyFactory
{
public:
    std::shared_ptr<Department> createDepartment(
        const std::string& name, int id) const override
    {
        return std::make_shared<VideoDepartment>(name, id);
    }

    std::shared_ptr<Item> createItem(
        const std::string& name, int itemID, int departmentID, double price) const override
    {
        return std::make_shared<Item>(name, itemID, departmentID, price);
    }
};

class Customer : public Observer
{
private:
    int customerID;
    std::string name;
    ShoppingCart shoppingCart;
    WishList wishList;
    Department* currentDepartment;
    std::vector<std::string> notifications;

public:
    Customer(int id, const std::string& customerName)
        : customerID(id), name(customerName), currentDepartment(nullptr)
    {
    }

    int getID() const { return customerID; }
    std::string getName() const { return name; }

    ShoppingCart& getShoppingCart() { return shoppingCart; }
    WishList& getWishList() { return wishList; }

    const std::vector<std::string>& getNotifications() const
    {
        return notifications;
    }

    void update(const std::string& message) override
    {
        notifications.push_back(message);
    }

    void enterDepartment(Department& department)
    {
        if (currentDepartment)
        {
            currentDepartment->exit(this);
        }

        currentDepartment = &department;
        currentDepartment->enter(this);
    }

    void leaveDepartment()
    {
        if (currentDepartment)
        {
            currentDepartment->exit(this);
            currentDepartment = nullptr;
        }
    }

    Department* getCurrentDepartment() const { return currentDepartment; }

    double checkout()
    {
        double total = shoppingCart.getTotal();
        shoppingCart.clear();
        return total;
    }
};

class Store : public Iterable<std::shared_ptr<Department>>
{
private:
    std::string name;
    std::vector<std::shared_ptr<Department>> departments;
    std::vector<std::shared_ptr<Customer>> customers;

    Store() : name("CS417 Online Store") {}

    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;

public:
    static Store& GetInstance()
    {
        static Store instance;
        return instance;
    }

    std::string getName() const { return name; }
    void setName(const std::string& storeName) { name = storeName; }

    void addDepartment(const std::shared_ptr<Department>& department)
    {
        if (department)
        {
            departments.push_back(department);
        }
    }

    void addDepartment(const DepartmentCreator& creator,
        const std::string& departmentName, int id)
    {
        std::unique_ptr<Department> created =
            creator.createDepartment(departmentName, id);
        departments.push_back(std::shared_ptr<Department>(std::move(created)));
    }

    void addDepartment(const StoreFamilyFactory& factory,
        const std::string& departmentName, int id)
    {
        departments.push_back(factory.createDepartment(departmentName, id));
    }

    Department* findDepartment(int id) const
    {
        for (const auto& department : departments)
        {
            if (department->getID() == id)
            {
                return department.get();
            }
        }
        return nullptr;
    }

    const std::vector<std::shared_ptr<Department>>& getDepartments() const
    {
        return departments;
    }

    std::unique_ptr<Iterator<std::shared_ptr<Department>>> createIterator() const override
    {
        return std::unique_ptr<Iterator<std::shared_ptr<Department>>>(
            new VectorIterator<std::shared_ptr<Department>>(departments));
    }

    void enter(const std::shared_ptr<Customer>& customer)
    {
        if (!customer)
        {
            return;
        }

        for (const auto& current : customers)
        {
            if (current->getID() == customer->getID())
            {
                return;
            }
        }

        customers.push_back(customer);
    }

    double exit(int customerID)
    {
        for (auto it = customers.begin(); it != customers.end(); ++it)
        {
            if ((*it)->getID() == customerID)
            {
                (*it)->leaveDepartment();
                double total = (*it)->checkout();
                customers.erase(it);
                return total;
            }
        }
        return 0.0;
    }

    const std::vector<std::shared_ptr<Customer>>& getCustomers() const
    {
        return customers;
    }

    void clearForTesting()
    {
        for (const auto& customer : customers)
        {
            customer->leaveDepartment();
        }
        customers.clear();
        departments.clear();
        name = "Store";
    }
};
