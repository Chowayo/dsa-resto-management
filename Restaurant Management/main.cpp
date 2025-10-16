#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

// Function to pause and wait for user
void pressEnterToContinue() {
    cout << endl << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// DATA STRUCTURES

// Menu item structure
struct MenuItem {
    int id;
    string name;
    double price;
    string category;
};

// BST Node for menu
struct BSTNode {
    MenuItem data;
    BSTNode *left;
    BSTNode *right;

    BSTNode(MenuItem item) : data(item), left(nullptr), right(nullptr) {}
};

// Order structure
struct Order {
    int orderId;
    int tableNumber;
    vector<MenuItem> items;
    double totalAmount;
    string status;
};

// MENU MANAGER CLASS

class MenuManager {
private:
    BSTNode* root;

    // Insert item into BST
    BSTNode* insert(BSTNode* node, MenuItem item) {
        if (node == nullptr) {
            return new BSTNode(item);
        }
        if (item.id < node->data.id) {
            node->left = insert(node->left, item);
        } else if (item.id > node->data.id) {
            node->right = insert(node->right, item);
        }
        return node;
    }

    // Display menu in order
    void inorder(BSTNode* node) {
        if (node != nullptr) {
            inorder(node->left);
            cout << left << setw(5) << node->data.id
                 << setw(25) << node->data.name
                 << setw(15) << node->data.category
                 << "$" << fixed << setprecision(2) << node->data.price << endl;
            inorder(node->right);
        }
    }

    // Collect all menu items into a vector
    void collectItems(BSTNode* node, vector<MenuItem>& items) {
        if (node != nullptr) {
            collectItems(node->left, items);
            items.push_back(node->data);
            collectItems(node->right, items);
        }
    }

    // Search for item by ID
    BSTNode* search(BSTNode* node, int id) {
        if (node == nullptr || node->data.id == id) {
            return node;
        }
        if (id < node->data.id) {
            return search(node->left, id);
        }
        return search(node->right, id);
    }

    // Find minimum node
    BSTNode* findMin(BSTNode* node) {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Delete node from BST
    BSTNode* deleteNode(BSTNode* node, int id) {
        if (node == nullptr) {
            return node;
        }

        if (id < node->data.id) {
            node->left = deleteNode(node->left, id);
        } else if (id > node->data.id) {
            node->right = deleteNode(node->right, id);
        } else {
            // Node with one child or no child
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            // Node with two children
            BSTNode* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data.id);
        }
        return node;
    }

public:
    MenuManager() : root(nullptr) {}

    // Add menu item
    void addMenuItem(MenuItem item) {
        root = insert(root, item);
    }

    // Display full menu
    void displayMenu() {
        if (root == nullptr) {
            cout << "Menu is currently empty." << endl;
            return;
        }
        cout << left << setw(5) << "ID" << setw(25) << "Name" << setw(15) << "Category" << "Price" << endl;
        cout << string(60, '-') << endl;
        inorder(root);
    }

    // Display menu sorted by price using Insertion Sort
    void displayMenuByPrice() {
        if (root == nullptr) {
            cout << "Menu is currently empty." << endl;
            return;
        }

        vector<MenuItem> items;
        collectItems(root, items);

        // Insertion Sort by price
        for (size_t i = 1; i < items.size(); i++) {
            MenuItem key = items[i];
            int j = i - 1;
            while (j >= 0 && items[j].price > key.price) {
                items[j + 1] = items[j];
                j = j - 1;
            }
            items[j + 1] = key;
        }

        cout << "--- Menu Sorted by Price (Insertion Sort) ---" << endl << endl;
        cout << left << setw(5) << "ID" << setw(25) << "Name" << setw(15) << "Category" << "Price" << endl;
        cout << string(60, '-') << endl;
        for (size_t i = 0; i < items.size(); i++) {
            cout << left << setw(5) << items[i].id
                 << setw(25) << items[i].name
                 << setw(15) << items[i].category
                 << "$" << fixed << setprecision(2) << items[i].price << endl;
        }
    }

    // Find menu item by ID
    MenuItem* findMenuItem(int id) {
        BSTNode* result = search(root, id);
        if (result != nullptr) {
            return &(result->data);
        }
        return nullptr;
    }

    // Remove menu item
    void removeMenuItem(int id) {
        if (findMenuItem(id) == nullptr) {
            cout << "Error: Menu item with ID " << id << " not found." << endl;
            return;
        }
        root = deleteNode(root, id);
        cout << "Menu item with ID " << id << " removed successfully." << endl;
    }
};

// GLOBAL VARIABLES

MenuManager menuManager;
queue<Order> kitchenQueue;
stack<Order> orderHistory;
map<int, Order> activeOrders;
set<int> occupiedTables;
vector<Order> completedOrders;
int nextOrderId = 1;

// SORTING ALGORITHMS

// Insertion Sort
void insertionSortOrders(vector<Order>& orders) {
    for (size_t i = 1; i < orders.size(); i++) {
        Order key = orders[i];
        int j = i - 1;
        while (j >= 0 && orders[j].totalAmount > key.totalAmount) {
            orders[j + 1] = orders[j];
            j = j - 1;
        }
        orders[j + 1] = key;
    }
}

// Quick Sort Helper - Partition
int partition(vector<Order>& orders, int low, int high) {
    double pivot = orders[high].totalAmount;
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (orders[j].totalAmount < pivot) {
            i++;
            swap(orders[i], orders[j]);
        }
    }
    swap(orders[i + 1], orders[high]);
    return (i + 1);
}

// Quick Sort
void quickSortOrders(vector<Order>& orders, int low, int high) {
    if (low < high) {
        int pi = partition(orders, low, high);
        quickSortOrders(orders, low, pi - 1);
        quickSortOrders(orders, pi + 1, high);
    }
}

// FUNCTIONS FOR MENU MANAGEMENT

void handleDisplaySortedMenu() {
    system("cls");
    menuManager.displayMenuByPrice();
}

void handleAddMenuItem() {
    system("cls");
    cout << "--- Add New Menu Item ---" << endl << endl;
    cout << "Current Menu Items:" << endl;
    menuManager.displayMenu();
    cout << endl;

    MenuItem newItem;

    cout << "Enter Item ID (or 0 to go back): ";
    while (!(cin >> newItem.id)) {
        cout << "Invalid input. Please enter a number for ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (newItem.id == 0) {
        return;
    }

    // Check if ID already exists
    if (menuManager.findMenuItem(newItem.id) != nullptr) {
        cout << endl << "Error: An item with this ID already exists." << endl;
        return;
    }

    cout << "Enter Item Name: ";
    cin.ignore();
    getline(cin, newItem.name);

    cout << "Enter Item Category: ";
    getline(cin, newItem.category);

    cout << "Enter Item Price: ";
    while (!(cin >> newItem.price) || newItem.price < 0) {
        cout << "Invalid input. Please enter a positive number for price: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    menuManager.addMenuItem(newItem);
    cout << endl << "Menu item '" << newItem.name << "' added successfully!" << endl;
}

void handleRemoveMenuItem() {
    system("cls");
    cout << "--- Remove Menu Item ---" << endl << endl;
    menuManager.displayMenu();

    cout << endl << "Enter the ID of the item to remove (or 0 to go back): ";
    int id;
    while (!(cin >> id)) {
        cout << "Invalid input. Please enter a number for ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (id == 0) {
        return;
    }

    menuManager.removeMenuItem(id);
}

// FUNCTIONS FOR ORDER MANAGEMENT

void handleTakeOrder() {
    system("cls");
    cout << "--- Take a New Order ---" << endl << endl;

    Order newOrder;
    newOrder.orderId = nextOrderId;
    newOrder.status = "Pending";
    newOrder.totalAmount = 0.0;

    cout << "Enter Table Number (or 0 to go back): ";
    while (!(cin >> newOrder.tableNumber)) {
        cout << "Invalid input. Please enter a number for the table: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (newOrder.tableNumber == 0) {
        return;
    }

    // Check if table is occupied
    if (occupiedTables.count(newOrder.tableNumber)) {
        cout << "Error: Table " << newOrder.tableNumber << " is already occupied." << endl;
        return;
    }

    system("cls");
    cout << "--- Available Menu ---" << endl;
    menuManager.displayMenu();
    cout << endl << "--- Adding Items to Order " << newOrder.orderId << " for Table " << newOrder.tableNumber << " ---" << endl;

    int itemId;
    while (true) {
        cout << "Enter Item ID to add, or 0 to finish: ";
        while (!(cin >> itemId)) {
            cout << "Invalid input. Please enter a number for ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (itemId == 0) {
            break;
        }

        MenuItem* item = menuManager.findMenuItem(itemId);
        if (item != nullptr) {
            newOrder.items.push_back(*item);
            newOrder.totalAmount = newOrder.totalAmount + item->price;
            cout << "'" << item->name << "' added to order. Current Total: $" << fixed << setprecision(2) << newOrder.totalAmount << endl;
        } else {
            cout << "Item with ID " << itemId << " not found." << endl;
        }
    }

    if (newOrder.items.empty()) {
        cout << endl << "Order cancelled as no items were added." << endl;
    } else {
        activeOrders[newOrder.orderId] = newOrder;
        kitchenQueue.push(newOrder);
        occupiedTables.insert(newOrder.tableNumber);
        orderHistory.push(newOrder);
        nextOrderId++;
        cout << endl << "Order placed successfully! Order ID: " << newOrder.orderId << endl;
    }
}

void handleViewKitchenQueue() {
    system("cls");
    cout << "--- Kitchen Order Queue ---" << endl << endl;

    if (kitchenQueue.empty()) {
        cout << "The kitchen queue is empty." << endl;
    } else {
        queue<Order> tempQueue = kitchenQueue;
        int position = 1;
        while (!tempQueue.empty()) {
            Order order = tempQueue.front();
            tempQueue.pop();
            cout << position << ". Order ID: " << order.orderId
                 << ", Table: " << order.tableNumber
                 << ", Items: " << order.items.size()
                 << ", Total: $" << fixed << setprecision(2) << order.totalAmount << endl;
            position++;
        }
    }
}

void handleServeOrder() {
    system("cls");
    cout << "--- Serve Order from Kitchen ---" << endl << endl;

    if (kitchenQueue.empty()) {
        cout << "No orders in the kitchen to serve." << endl;
        return;
    }

    Order orderToServe = kitchenQueue.front();
    kitchenQueue.pop();

    // Update status in active orders
    activeOrders[orderToServe.orderId].status = "Served";

    cout << "Order " << orderToServe.orderId << " for Table " << orderToServe.tableNumber
         << " has been marked as 'Served'." << endl;
}

void handleGenerateBill() {
    system("cls");
    cout << "--- Generate Bill ---" << endl << endl;

    if (activeOrders.empty()) {
        cout << "No active orders to generate a bill for." << endl;
        return;
    }

    cout << "Active Orders:" << endl;
    for (auto const& pair : activeOrders) {
        cout << "  - Order ID: " << pair.first << " (Table: " << pair.second.tableNumber << ", Status: " << pair.second.status << ")" << endl;
    }

    cout << endl << "Enter Order ID to generate bill (or 0 to go back): ";
    int orderId;
    cin >> orderId;

    if (orderId == 0) {
        return;
    }

    if (activeOrders.find(orderId) == activeOrders.end()) {
        cout << "Error: Order ID not found." << endl;
        return;
    }

    Order order = activeOrders[orderId];

    system("cls");
    cout << "--- Bill for Order " << order.orderId << " ---" << endl;
    cout << "Table Number: " << order.tableNumber << endl;
    cout << string(40, '-') << endl;

    double subtotal = 0.0;
    for (size_t i = 0; i < order.items.size(); i++) {
        cout << left << setw(25) << order.items[i].name
             << "$" << fixed << setprecision(2) << order.items[i].price << endl;
        subtotal = subtotal + order.items[i].price;
    }

    double tax = subtotal * 0.12; // 12% tax
    double total = subtotal + tax;

    cout << string(40, '-') << endl;
    cout << left << setw(25) << "Subtotal:" << "$" << fixed << setprecision(2) << subtotal << endl;
    cout << left << setw(25) << "Tax (12%):" << "$" << fixed << setprecision(2) << tax << endl;
    cout << left << setw(25) << "Total Amount:" << "$" << fixed << setprecision(2) << total << endl;
    cout << string(40, '-') << endl;

    cout << endl << "Bill generated successfully." << endl;
}

void handleFinalizeOrder() {
    system("cls");
    cout << "--- Finalize Order and Free Table ---" << endl << endl;

    if (activeOrders.empty()) {
        cout << "No active orders to finalize." << endl;
        return;
    }

    cout << "Active Orders:" << endl;
    for (auto const& pair : activeOrders) {
        cout << "  - Order ID: " << pair.first << " (Table: " << pair.second.tableNumber << ", Status: " << pair.second.status << ")" << endl;
    }

    cout << endl << "Enter Order ID to finalize (or 0 to go back): ";
    int orderId;
    cin >> orderId;

    if (orderId == 0) {
        return;
    }

    if (activeOrders.find(orderId) == activeOrders.end()) {
        cout << "Error: Order ID not found." << endl;
        return;
    }

    Order order = activeOrders[orderId];

    // Finalize the order
    order.status = "Paid";
    completedOrders.push_back(order);
    occupiedTables.erase(order.tableNumber);
    activeOrders.erase(orderId);

    cout << endl << "Order " << orderId << " finalized successfully." << endl;
    cout << "Table " << order.tableNumber << " is now available." << endl;
}

void handleViewReports() {
    system("cls");
    cout << "--- Reports ---" << endl << endl;

    if (completedOrders.empty()) {
        cout << "No completed orders to generate reports from." << endl;
        return;
    }

    vector<Order> reportData = completedOrders;

    // Automatically use Quick Sort for reports
    quickSortOrders(reportData, 0, reportData.size() - 1);
    cout << "--- Report Sorted by Total Amount (Quick Sort) ---" << endl << endl;

    cout << left << setw(10) << "Order ID" << setw(10) << "Table" << "Total Amount" << endl;
    cout << string(40, '-') << endl;
    for (size_t i = 0; i < reportData.size(); i++) {
        cout << left << setw(10) << reportData[i].orderId
             << setw(10) << reportData[i].tableNumber
             << "$" << fixed << setprecision(2) << reportData[i].totalAmount << endl;
    }
}

// MENU FUNCTIONS

void showMenuManagementMenu() {
    int choice;
    do {
        system("cls");
        cout << "--- Menu Management ---" << endl;
        cout << "1. Add New Menu Item" << endl;
        cout << "2. Display Full Menu" << endl;
        cout << "3. Display Menu Sorted by Price" << endl;
        cout << "4. Remove Menu Item" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            handleAddMenuItem();
            pressEnterToContinue();
        } else if (choice == 2) {
            system("cls");
            cout << "--- Full Restaurant Menu ---" << endl << endl;
            menuManager.displayMenu();
            pressEnterToContinue();
        } else if (choice == 3) {
            handleDisplaySortedMenu();
            pressEnterToContinue();
        } else if (choice == 4) {
            handleRemoveMenuItem();
            pressEnterToContinue();
        } else if (choice == 0) {
            // Go back
        } else {
            cout << "Invalid choice. Please try again." << endl;
            pressEnterToContinue();
        }
    } while (choice != 0);
}

void showOrderManagementMenu() {
    int choice;
    do {
        system("cls");
        cout << "--- Order Management ---" << endl;
        cout << "1. Take New Order" << endl;
        cout << "2. View Kitchen Queue" << endl;
        cout << "3. Serve Order from Queue" << endl;
        cout << "4. Generate Bill" << endl;
        cout << "5. Finalize Order and Free Table" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            handleTakeOrder();
            pressEnterToContinue();
        } else if (choice == 2) {
            handleViewKitchenQueue();
            pressEnterToContinue();
        } else if (choice == 3) {
            handleServeOrder();
            pressEnterToContinue();
        } else if (choice == 4) {
            handleGenerateBill();
            pressEnterToContinue();
        } else if (choice == 5) {
            handleFinalizeOrder();
            pressEnterToContinue();
        } else if (choice == 0) {
            // Go back
        } else {
            cout << "Invalid choice. Please try again." << endl;
            pressEnterToContinue();
        }
    } while (choice != 0);
}

// INITIALIZE DATA

void initializeData() {
    menuManager.addMenuItem({101, "Cheeseburger", 9.99, "Main"});
    menuManager.addMenuItem({102, "Caesar Salad", 7.50, "Appetizer"});
    menuManager.addMenuItem({103, "French Fries", 3.99, "Side"});
    menuManager.addMenuItem({201, "Cola", 1.99, "Drink"});
    menuManager.addMenuItem({202, "Iced Tea", 1.99, "Drink"});
    menuManager.addMenuItem({301, "Chocolate Cake", 5.00, "Dessert"});
}

int main() {
    initializeData();
    int choice;

    do {
        system("cls");
        cout << "=======================================" << endl;
        cout << "  Restaurant Order Management System" << endl;
        cout << "=======================================" << endl;
        cout << "1. Menu Management" << endl;
        cout << "2. Order Management" << endl;
        cout << "3. View Reports" << endl;
        cout << "0. Exit" << endl;
        cout << "---------------------------------------" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        // Check for invalid input
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        if (choice == 1) {
            showMenuManagementMenu();
        } else if (choice == 2) {
            showOrderManagementMenu();
        } else if (choice == 3) {
            handleViewReports();
            pressEnterToContinue();
        } else if (choice == 0) {
            cout << "Thank you for using the system. Goodbye!" << endl;
        } else {
            cout << "Invalid choice. Please try again." << endl;
            pressEnterToContinue();
        }
    } while (choice != 0);

    return 0;
}
