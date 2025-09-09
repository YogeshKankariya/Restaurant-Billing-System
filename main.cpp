#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>

using namespace std;

// Base class for menu items
class MenuItem {
protected:
    string name;
    double price;

public:
    // Constructor
    MenuItem(string n = "", double p = 0.0) : name(n), price(p) {}

    // Pure virtual function to be implemented by derived classes
    virtual void display() const = 0;

    // Getter methods
    string getName() const {
        return name;
    }

    double getPrice() const {
        return price;
    }
};

// Derived class for food items
class FoodItem : public MenuItem {
private:
    string category; // e.g., "Main Course", "Appetizer"

public:
    // Constructor
    FoodItem(string n = "", double p = 0.0, string c = "") : MenuItem(n, p), category(c) {}

    // Overridden display function
    void display() const override {
        cout << left << setw(20) << name << " | "
             << left << setw(15) << category << " | "
             << "Rs. " << fixed << setprecision(2) << price << endl;
    }
};

// Derived class for drink items
class DrinkItem : public MenuItem {
private:
    bool isAlcoholic;

public:
    // Constructor
    DrinkItem(string n = "", double p = 0.0, bool isAlc = false) : MenuItem(n, p), isAlcoholic(isAlc) {}

    // Overridden display function
    void display() const override {
        string type = isAlcoholic ? "Alcoholic" : "Non-Alcoholic";
        cout << left << setw(20) << name << " | "
             << left << setw(15) << type << " | "
             << "Rs. " << fixed << setprecision(2) << price << endl;
    }
};

// Function to save bill to a file
void saveBill(const vector<pair<MenuItem*, int>>& order, double total) {
    ofstream billFile("bill.txt");
    if (billFile.is_open()) {
        billFile << "--------------------------------\n";
        billFile << "         BILL RECEIPT\n";
        billFile << "--------------------------------\n";
        billFile << left << setw(20) << "Item" << right << setw(10) << "Qty" << right << setw(10) << "Price" << endl;
        billFile << "--------------------------------\n";

        for (const auto& item : order) {
            billFile << left << setw(20) << item.first->getName()
                     << right << setw(10) << item.second
                     << right << setw(10) << fixed << setprecision(2) << item.first->getPrice() * item.second << endl;
        }

        billFile << "--------------------------------\n";
        billFile << left << setw(30) << "Total Amount:" << right << setw(10) << fixed << setprecision(2) << total << endl;
        billFile << "--------------------------------\n";
        billFile.close();
        cout << "Bill saved to bill.txt successfully." << endl;
    } else {
        cout << "Error: Unable to open file for writing." << endl;
    }
}

int main() {
    // Creating menu items using polymorphism
    vector<MenuItem*> menu;
    menu.push_back(new FoodItem("Pizza", 450.00, "Main Course"));
    menu.push_back(new FoodItem("Burger", 250.00, "Main Course"));
    menu.push_back(new FoodItem("Fries", 120.00, "Appetizer"));
    menu.push_back(new DrinkItem("Coke", 50.00, false));
    menu.push_back(new DrinkItem("Beer", 150.00, true));

    int choice, quantity;
    double totalBill = 0.0;
    vector<pair<MenuItem*, int>> customerOrder;

    cout << "--------------------------------\n";
    cout << "          MENU CARD\n";
    cout << "--------------------------------\n";
    cout << left << setw(20) << "Item Name" << " | " << left << setw(15) << "Category/Type" << " | " << "Price" << endl;
    cout << "--------------------------------\n";
    for (size_t i = 0; i < menu.size(); ++i) {
        cout << i + 1 << ". ";
        menu[i]->display();
    }
    cout << "--------------------------------\n";

    do {
        cout << "\nEnter item number to order (0 to finish): ";
        cin >> choice;

        if (choice > 0 && choice <= menu.size()) {
            cout << "Enter quantity: ";
            cin >> quantity;

            MenuItem* selectedItem = menu[choice - 1];
            double itemTotal = selectedItem->getPrice() * quantity;
            totalBill += itemTotal;

            customerOrder.push_back({selectedItem, quantity});
            cout << quantity << " " << selectedItem->getName() << "(s) added to your order." << endl;
        } else if (choice != 0) {
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);

    // Display final bill
    cout << "\n--------------------------------\n";
    cout << "          YOUR BILL\n";
    cout << "--------------------------------\n";
    cout << left << setw(20) << "Item" << right << setw(10) << "Qty" << right << setw(10) << "Price" << endl;
    cout << "--------------------------------\n";
    for (const auto& item : customerOrder) {
        cout << left << setw(20) << item.first->getName()
             << right << setw(10) << item.second
             << right << setw(10) << fixed << setprecision(2) << item.first->getPrice() * item.second << endl;
    }
    cout << "--------------------------------\n";
    cout << left << setw(30) << "Total Amount:" << right << setw(10) << fixed << setprecision(2) << totalBill << endl;
    cout << "--------------------------------\n";

    // Save the bill to a file
    saveBill(customerOrder, totalBill);

    // Clean up memory
    for (MenuItem* item : menu) {
        delete item;
    }
    menu.clear();

    return 0;
}