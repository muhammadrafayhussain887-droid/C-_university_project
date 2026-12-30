
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <limits>
using namespace std;
// Restaurant information
string restaurantName = "ABC Restaurant";

const int MAX_ITEMS = 50;

string foodName[MAX_ITEMS] = {
    "Burger", "Pizza", "Fries", "Sandwich"
};

int foodPrice[MAX_ITEMS] = {500, 1000, 300, 400};
int foodStock[MAX_ITEMS] = {20, 15, 30, 20};

int foodCount = 4;

int orderItem[50];
int orderQuantity[50];
int orderCount = 0;
void displayMenu();
void saveMenu();
// Main menu
void showMainMenu() {

    cout << "\n================================\n";
    cout << "       ABC RESTAURANT\n";
    cout << "================================\n";

    cout << "1. Buyer Panel\n";
    cout << "2. Seller Panel\n";
    cout << "3. Exit\n";

    cout << "================================\n";
}

// Buyer panel

void addOrder()
{
    displayMenu();

    int number, quantity;

    cout << "\nEnter food number: ";
    cin >> number;

    if (number < 1 || number > foodCount)
    {
        cout << "Invalid food number!\n";
        return;
    }

    cout << "Enter quantity: ";
    cin >> quantity;

    if (quantity <= 0)
    {
        cout << "Invalid quantity!\n";
        return;
    }

    int index = number - 1;

    if (quantity > foodStock[index])
    {
        cout << "Not enough stock available!\n";
        return;
    }

    for (int i = 0; i < orderCount; i++)
    {
        if (orderItem[i] == index)
        {
            if (orderQuantity[i] + quantity > foodStock[index])
            {
                cout << "Not enough stock!\n";
                return;
            }

            orderQuantity[i] += quantity;
            cout << "Order quantity updated!\n";
            return;
        }
    }

    if (orderCount >= 50)
    {
        cout << "Order is full!\n";
        return;
    }

    orderItem[orderCount] = index;
    orderQuantity[orderCount] = quantity;
    orderCount++;

    cout << "Food added to order successfully!\n";
}
void viewOrder()
{
    if (orderCount == 0)
    {
        cout << "\nYour order is empty!\n";
        return;
    }

    cout << "\n========== YOUR ORDER ==========\n";

    for (int i = 0; i < orderCount; i++)
    {
        int index = orderItem[i];

        cout << i + 1 << ". "
             << foodName[index]
             << " | Quantity: " << orderQuantity[i]
             << " | Price: " << foodPrice[index]
             << " | Total: "
             << foodPrice[index] * orderQuantity[i]
             << endl;
    }
}

void updateOrder()
{
    viewOrder();

    if (orderCount == 0)
        return;

    int number, quantity;

    cout << "Enter order number to update: ";
    cin >> number;

    if (number < 1 || number > orderCount)
    {
        cout << "Invalid order number!\n";
        return;
    }

    int index = orderItem[number - 1];

    cout << "Enter new quantity: ";
    cin >> quantity;

    if (quantity <= 0 || quantity > foodStock[index])
    {
        cout << "Invalid quantity!\n";
        return;
    }

    orderQuantity[number - 1] = quantity;

    cout << "Order updated successfully!\n";
}

void removeOrder()
{
    viewOrder();

    if (orderCount == 0)
        return;

    int number;

    cout << "Enter order number to remove: ";
    cin >> number;

    if (number < 1 || number > orderCount)
    {
        cout << "Invalid order number!\n";
        return;
    }

    for (int i = number - 1; i < orderCount - 1; i++)
    {
        orderItem[i] = orderItem[i + 1];
        orderQuantity[i] = orderQuantity[i + 1];
    }

    orderCount--;

    cout << "Item removed from order!\n";
}

void clearOrder()
{
    orderCount = 0;
    cout << "Your order has been cleared!\n";
}
void generateBill()
{
    if (orderCount == 0)
    {
        cout << "Your order is empty!\n";
        return;
    }

    int subtotal = 0;

    for (int i = 0; i < orderCount; i++)
    {
        int index = orderItem[i];

        if (orderQuantity[i] > foodStock[index])
        {
            cout << "Insufficient stock for "
                 << foodName[index] << endl;
            return;
        }

        subtotal += foodPrice[index] * orderQuantity[i];
    }

    double discount = 0;

    if (subtotal >= 2000)
        discount = subtotal * 0.10;

    double finalBill = subtotal - discount;

    cout << "\n========== CUSTOMER BILL ==========\n";

    for (int i = 0; i < orderCount; i++)
    {
        int index = orderItem[i];

        cout << foodName[index]
             << " | Quantity: " << orderQuantity[i]
             << " | Total: "
             << foodPrice[index] * orderQuantity[i]
             << endl;
    }

    cout << "\nSubtotal: Rs. " << subtotal;
    cout << "\nDiscount: Rs. " << discount;
    cout << "\nFinal Bill: Rs. " << finalBill << endl;

    int transactionID = 1;
    ifstream oldSales("sales.txt");
    string line;

    while (getline(oldSales, line))
        transactionID++;

    oldSales.close();

    ofstream salesFile("sales.txt", ios::app);

    salesFile << transactionID << "|"
              << subtotal << "|"
              << discount << "|"
              << finalBill << endl;

    salesFile.close();

    ofstream orderFile("orders.txt", ios::app);

    for (int i = 0; i < orderCount; i++)
    {
        int index = orderItem[i];

        orderFile << transactionID << "|"
                  << foodName[index] << "|"
                  << orderQuantity[i] << "|"
                  << foodPrice[index] << "|"
                  << foodPrice[index] * orderQuantity[i]
                  << endl;

        foodStock[index] -= orderQuantity[i];
    }

    orderFile.close();

    saveMenu();

    orderCount = 0;

    cout << "\nBill and transaction saved successfully!\n";
}
void saveMenu()
{
    ofstream file("menu.txt");

    for (int i = 0; i < foodCount; i++)
    {
        file << foodName[i] << "|"
             << foodPrice[i] << "|"
             << foodStock[i] << endl;
    }

    file.close();
}

void loadMenu()
{
    ifstream file("menu.txt");

    if (!file)
        return;

    string name;
    int price, stock;
    foodCount = 0;

    while (getline(file, name, '|') &&
           file >> price)
    {
        file.ignore();
        file >> stock;
        file.ignore();

        if (foodCount < MAX_ITEMS)
        {
            foodName[foodCount] = name;
            foodPrice[foodCount] = price;
            foodStock[foodCount] = stock;
            foodCount++;
        }
    }

    file.close();
}
void buyerPanel()
{
    int choice;

    do
    {
        cout << "\n========== BUYER PANEL ==========\n";
        cout << "1. Display Menu\n";
        cout << "2. Add Food to Order\n";
        cout << "3. View Order\n";
        cout << "4. Update Order\n";
        cout << "5. Remove Item\n";
        cout << "6. Clear Order\n";
        cout << "7. Generate Bill\n";
        cout << "8. Return to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: displayMenu(); break;
            case 2: addOrder(); break;
            case 3: viewOrder(); break;
            case 4: updateOrder(); break;
            case 5: removeOrder(); break;
            case 6: clearOrder(); break;
            case 7: generateBill(); break;
            case 8: break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 8);
}
void displayMenu()
{
    cout << "\n========== FOOD MENU ==========\n";

    cout << left << setw(5) << "No."
         << setw(20) << "Food"
         << setw(10) << "Price"
         << "Stock\n";

    for (int i = 0; i < foodCount; i++)
    {
        cout << left << setw(5) << i + 1
             << setw(20) << foodName[i]
             << setw(10) << foodPrice[i]
             << foodStock[i] << endl;
    }
}

void addFood()
{
    if (foodCount >= MAX_ITEMS)
    {
        cout << "Menu is full!\n";
        return;
    }

    cout << "Enter food name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, foodName[foodCount]);

    cout << "Enter price: ";
    cin >> foodPrice[foodCount];

    cout << "Enter stock quantity: ";
    cin >> foodStock[foodCount];

    if (foodName[foodCount].empty() ||
        foodPrice[foodCount] <= 0 ||
        foodStock[foodCount] < 0)
    {
        cout << "Invalid information. Food not added.\n";
        return;
    }

    foodCount++;
saveMenu();
    cout << "Food added successfully!\n";
}
void changePrice()
{
    displayMenu();

    int number;
    cout << "\nEnter food number to change price: ";
    cin >> number;

    if (number < 1 || number > foodCount)
    {
        cout << "Invalid food number!\n";
        return;
    }

    cout << "Enter new price: ";
    cin >> foodPrice[number - 1];

    if (foodPrice[number - 1] <= 0)
    {
        cout << "Invalid price!\n";
        return;
    }

    cout << "Price updated successfully!\n";
 saveMenu();
}

void removeFood()
{
    displayMenu();

    int number;
    cout << "\nEnter food number to remove: ";
    cin >> number;

    if (number < 1 || number > foodCount)
    {
        cout << "Invalid food number!\n";
        return;
    }

    for (int i = number - 1; i < foodCount - 1; i++)
    {
        foodName[i] = foodName[i + 1];
        foodPrice[i] = foodPrice[i + 1];
        foodStock[i] = foodStock[i + 1];
    }

    foodCount--;
saveMenu();
    cout << "Food removed successfully!\n";
}
// Seller panel
void sellerPanel()
{
    int choice;

    do
    {
        cout << "\n========== SELLER PANEL ==========\n";
        cout << "1. Display Food Menu\n";
        cout << "2. Add New Food\n";
        cout << "3. Change Food Price\n";
        cout << "4. Remove Food\n";
        cout << "5. Return to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: displayMenu(); break;
            case 2: addFood(); break;
            case 3: changePrice(); break;
            case 4: removeFood(); break;
            case 5: break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 5);
}

// Main function
int main() 
{
 loadMenu();
    int choice;

    do 
{

    showMainMenu();

    cout << "Enter your choice: ";
     cin >> choice;

     switch (choice) 
{

    case 1:
     buyerPanel();
      break;
      case 2:
     sellerPanel();
      break;
       case 3:
  cout << "\nThank you for visiting "
                     << restaurantName << "!\n";
                break;
            default:
    cout << "\nInvalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}

