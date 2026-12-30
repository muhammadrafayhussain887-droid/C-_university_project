
#include <iostream>
#include <iomanip>
#include <string>
#include <stream>
#include <limits>
using namespace std;
// Restaurant information
string restaurantName = "ABC
 Restaurant";

const int MAX_ITEMS = 50;

string foodName[MAX_ITEMS] = {
    "Burger", "Pizza", "Fries", "Sandwich"
};

int foodPrice[MAX_ITEMS] = {500, 1000, 300, 400};
int foodStock[MAX_ITEMS] = {20, 15, 30, 20};

int foodCount = 4;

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
void buyerPanel()
 {
    cout << "\nWelcome to Buyer Panel!\n";
    cout << "You can order food here.\n";
}

// Seller panel
void sellerPanel()
 {
    cout << "\nWelcome to Seller Panel!\n";
    cout << "You can manage restaurant here.\n";
}

// Main function
int main() 
{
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

