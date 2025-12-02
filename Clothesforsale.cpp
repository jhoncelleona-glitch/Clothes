#include <iostream>
#include <string>
#include <map>
#include <iomanip>
#include <limits>
using namespace std;
// Structure to hold item details
struct Item {
    int stock;
    double price;
};
// Global inventory map
map<string, Item> inventory = {
    {"t-shirt", {50, 15.99}},
    {"pants", {30, 45.50}},
    {"underwear", {100, 8.00}},
    {"socks", {150, 4.25}}
};
void displayInventory() {
    cout << "\n--- Current Inventory ---" << endl;
    cout << left << setw(12) << "Item" << setw(8) << "Stock" << "Price" << endl;
    cout << "----------------------------" << endl;
    for (const auto& pair : inventory) {
        cout << left << setw(12) << pair.first << setw(8) << pair.second.stock
             << fixed << setprecision(2) << "\(" << pair.second.price << endl;
    }
    cout << "----------------------------" << endl;
}
void processSale() {
    cout << "\n--- Processing New Sale ---" << endl;
    double orderTotal = 0.0;
    string itemName;
    int quantity;
    while (true) {
        cout << "Enter item to purchase (t-shirt, pants, underwear, socks, or 'done' to finish): ";
        cin >> itemName;
        // Convert input to lowercase for easier matching
        for (char &c : itemName) c = tolower(c);
        if (itemName == "done") {

            break;

        }

        if (inventory.count(itemName)) {

            cout << "How many " << itemName << "s would you like to buy? ";

            

            // Input validation for quantity

            while (!(cin >> quantity) || quantity <= 0) {

                cout << "Invalid input. Please enter a positive whole number: ";

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

            }

            if (quantity <= inventory[itemName].stock) {

                double cost = quantity * inventory[itemName].price;

                orderTotal += cost;

                inventory[itemName].stock -= quantity;

                cout << "Added " << quantity << " x " << itemName << " to the order. Subtotal: \)" << fixed << setprecision(2) << cost << endl;

            } else {

                cout << "Sorry, we only have " << inventory[itemName].stock << " " << itemName << "s in stock." << endl;

            }

        } else {

            cout << "Item not recognized. Please check the spelling." << endl;
        }

        // Clear buffer after reading quantity/item name if loop continues

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    }

    cout << "\n--- Sale Summary ---" << endl;

    if (orderTotal > 0) {

        const double taxRate = 0.08;

        double taxAmount = orderTotal * taxRate;

        double finalTotal = orderTotal + taxAmount;

        cout << "Subtotal: \(" << fixed << setprecision(2) << orderTotal << endl;

        cout << "Sales Tax (8\%): \)" << taxAmount << endl;

        cout << "Final Total: \(" << finalTotal << endl;

        // Payment simulation

        double payment;

        while (true) {

            cout << "Enter amount paid: \)";

            if (cin >> payment && payment >= finalTotal) {

                double change = payment - finalTotal;

                cout << "Payment received. Your change is: $" << fixed << setprecision(2) << change << endl;

                cout << "Thank you for shopping with us!" << endl;

                break;

            } else if (cin.fail()) {

                cout << "Invalid input for payment." << endl;

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

            } else {

                cout << "Insufficient payment. Please enter more money." << endl;

            }

        }

    } else {

        cout << "No items purchased." << endl;

    }

}

int main() {

    cout << "Welcome to the Clothing Store Management System (C++)." << endl;

    int choice;

    while (true) {

        cout << "\n--- Main Menu ---" << endl;

        cout << "1. View Current Inventory" << endl;

        cout << "2. Process a Sale" << endl;

        cout << "3. Exit System" << endl;

        cout << "Enter your choice (1, 2, or 3): ";

        if (!(cin >> choice)) {

            cout << "Invalid input. Please enter a number." << endl;

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;

        }

        switch (choice) {

            case 1:

                displayInventory();

                break;

            case 2:

                processSale();

                break;

            case 3:

                cout << "Exiting the system. Goodbye!" << endl;

               return 0;
            default:
                cout << "Invalid choice. Please select 1, 2, or 3." << endl;

        }    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
