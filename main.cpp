
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <limits>
using namespace std;

struct Product
{
    int id;
    string name;
    string category;
    double price;
    int quantity;
    int reorderLevel;
};

struct Transaction
{
    int transactionID;
    int productID;
    string productName;
    string type;
    int quantity;
    string date;
};

struct UndoData
{
    int productID;
    int oldQuantity;
};

struct Request
{
    int productID;
    int quantity;
};

// ================= INPUT FUNCTIONS =================

int getInt(string message)
{
    int value;
    while (true)
    {
        cout << message;
        string line;
        getline(cin, line);
        stringstream ss(line);

        if (ss >> value && !(ss >> ws && !ss.eof()))
            return value;

        cout << "Invalid input. Enter an integer.\n";
    }
}

double getDouble(string message)
{
    double value;
    while (true)
    {
        cout << message;
        string line;
        getline(cin, line);
        stringstream ss(line);

        if (ss >> value && !(ss >> ws && !ss.eof()) && value >= 0)
            return value;

        cout << "Invalid input. Enter a non-negative number.\n";
    }
}

string getText(string message)
{
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

string getDate()
{
    time_t now = time(0);
    tm* local = localtime(&now);

    char buffer[30];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M", local);

    return buffer;
}

// ================= BINARY SEARCH TREE =================

struct Node
{
    Product data;
    Node* left;
    Node* right;

    Node(Product p)
    {
        data = p;
        left = NULL;
        right = NULL;
    }
};

class BST
{
private:
    Node* root;

    Node* insert(Node* node, Product p)
    {
        if (node == NULL)
            return new Node(p);

        if (p.id < node->data.id)
            node->left = insert(node->left, p);
        else if (p.id > node->data.id)
            node->right = insert(node->right, p);

        return node;
    }

    Node* search(Node* node, int id)
    {
        if (node == NULL || node->data.id == id)
            return node;

        if (id < node->data.id)
            return search(node->left, id);

        return search(node->right, id);
    }

    Node* minimum(Node* node)
    {
        while (node != NULL && node->left != NULL)
            node = node->left;

        return node;
    }

    Node* deleteNode(Node* node, int id)
    {
        if (node == NULL)
            return NULL;

        if (id < node->data.id)
            node->left = deleteNode(node->left, id);

        else if (id > node->data.id)
            node->right = deleteNode(node->right, id);

        else
        {
            if (node->left == NULL)
            {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            else if (node->right == NULL)
            {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = minimum(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data.id);
        }

        return node;
    }

    void display(Node* node)
    {
        if (node == NULL)
            return;

        display(node->left);

        cout << left
             << setw(10) << node->data.id
             << setw(20) << node->data.name
             << setw(15) << node->data.category
             << setw(12) << node->data.price
             << setw(12) << node->data.quantity
             << setw(12) << node->data.reorderLevel
             << endl;

        display(node->right);
    }

    void save(Node* node, ofstream& file)
    {
        if (node == NULL)
            return;

        save(node->left, file);

        file << node->data.id << "|"
             << node->data.name << "|"
             << node->data.category << "|"
             << node->data.price << "|"
             << node->data.quantity << "|"
             << node->data.reorderLevel << endl;

        save(node->right, file);
    }

    void count(Node* node, int& total)
    {
        if (node == NULL)
            return;

        total++;
        count(node->left, total);
        count(node->right, total);
    }

    void collect(Node* node, Product arr[], int& index)
    {
        if (node == NULL)
            return;

        collect(node->left, arr, index);
        arr[index++] = node->data;
        collect(node->right, arr, index);
    }

    void clear(Node* node)
    {
        if (node == NULL)
            return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST()
    {
        root = NULL;
    }

    ~BST()
    {
        clear(root);
    }

    bool insertProduct(Product p)
    {
        if (search(root, p.id) != NULL)
            return false;

        root = insert(root, p);
        return true;
    }

    Product* searchProduct(int id)
    {
        Node* result = search(root, id);

        if (result == NULL)
            return NULL;

        return &result->data;
    }

    void deleteProduct(int id)
    {
        root = deleteNode(root, id);
    }

    void displayAll()
    {
        if (root == NULL)
        {
            cout << "\nNo products available.\n";
            return;
        }

        cout << "\n";
        cout << left
             << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Category"
             << setw(12) << "Price"
             << setw(12) << "Quantity"
             << setw(12) << "Reorder"
             << endl;

        cout << string(81, '-') << endl;

        display(root);
    }

    int totalProducts()
    {
        int total = 0;
        count(root, total);
        return total;
    }

    void saveProducts()
    {
        ofstream file("products.txt");

        if (file.is_open())
        {
            save(root, file);
            file.close();
        }
    }

    void loadProducts()
    {
        ifstream file("products.txt");
        string line;

        while (getline(file, line))
        {
            stringstream ss(line);
            Product p;
            string price;

            string id, quantity, reorder;

            if (!getline(ss, id, '|') ||
                !getline(ss, p.name, '|') ||
                !getline(ss, p.category, '|') ||
                !getline(ss, price, '|') ||
                !getline(ss, quantity, '|') ||
                !getline(ss, reorder))
                continue;

            try
            {
                p.id = stoi(id);
                p.price = stod(price);
                p.quantity = stoi(quantity);
                p.reorderLevel = stoi(reorder);

                if (p.id > 0 && p.price >= 0 &&
                    p.quantity >= 0 && p.reorderLevel >= 0)
                    insertProduct(p);
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }

    int getArray(Product arr[])
    {
        int index = 0;
        collect(root, arr, index);
        return index;
    }
};

// ================= LINKED LIST =================

struct TransactionNode
{
    Transaction data;
    TransactionNode* next;

    TransactionNode(Transaction t)
    {
        data = t;
        next = NULL;
    }
};

class TransactionList
{
private:
    TransactionNode* head;
    TransactionNode* tail;

public:
    TransactionList()
    {
        head = NULL;
        tail = NULL;
    }

    ~TransactionList()
    {
        while (head != NULL)
        {
            TransactionNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void addTransaction(Transaction t)
    {
        TransactionNode* newNode = new TransactionNode(t);

        if (head == NULL)
            head = tail = newNode;
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void removeLast()
    {
        if (head == NULL)
            return;

        if (head == tail)
        {
            delete head;
            head = tail = NULL;
            return;
        }

        TransactionNode* temp = head;

        while (temp->next != tail)
            temp = temp->next;

        delete tail;
        tail = temp;
        tail->next = NULL;
    }

    void displayTransactions()
    {
        if (head == NULL)
        {
            cout << "\nNo transactions found.\n";
            return;
        }

        cout << "\nTRANSACTION HISTORY\n";
        cout << string(75, '-') << endl;

        TransactionNode* temp = head;

        while (temp != NULL)
        {
            cout << "Transaction ID: " << temp->data.transactionID
                 << " | Product ID: " << temp->data.productID
                 << " | Name: " << temp->data.productName
                 << " | Type: " << temp->data.type
                 << " | Quantity: " << temp->data.quantity
                 << " | Date: " << temp->data.date << endl;

            temp = temp->next;
        }
    }

    void saveTransactions()
    {
        ofstream file("transactions.txt");

        TransactionNode* temp = head;

        while (temp != NULL)
        {
            file << temp->data.transactionID << "|"
                 << temp->data.productID << "|"
                 << temp->data.productName << "|"
                 << temp->data.type << "|"
                 << temp->data.quantity << "|"
                 << temp->data.date << endl;

            temp = temp->next;
        }

        file.close();
    }

    void loadTransactions(int& nextID)
    {
        ifstream file("transactions.txt");
        string line;

        while (getline(file, line))
        {
            stringstream ss(line);
            Transaction t;

            string transactionID, productID, quantity;

            if (!getline(ss, transactionID, '|') ||
                !getline(ss, productID, '|') ||
                !getline(ss, t.productName, '|') ||
                !getline(ss, t.type, '|') ||
                !getline(ss, quantity, '|') ||
                !getline(ss, t.date))
                continue;

            try
            {
                t.transactionID = stoi(transactionID);
                t.productID = stoi(productID);
                t.quantity = stoi(quantity);

                addTransaction(t);

                if (t.transactionID >= nextID)
                    nextID = t.transactionID + 1;
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }
};

// ================= STACK =================

class UndoStack
{
private:
    UndoData arr[500];
    int top;

public:
    UndoStack()
    {
        top = -1;
    }

    bool push(UndoData data)
    {
        if (top == 499)
        {
            cout << "Undo stack is full.\n";
            return false;
        }

        arr[++top] = data;
        return true;
    }

    bool pop(UndoData& data)
    {
        if (top == -1)
            return false;

        data = arr[top--];
        return true;
    }
};

// ================= QUEUE =================

class ReplenishmentQueue
{
private:
    Request arr[500];
    int front;
    int rear;
    int count;

public:
    ReplenishmentQueue()
    {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool enqueue(Request r)
    {
        if (count == 500)
        {
            cout << "Queue is full.\n";
            return false;
        }

        rear = (rear + 1) % 500;
        arr[rear] = r;
        count++;

        return true;
    }

    bool dequeue(Request& r)
    {
        if (count == 0)
            return false;

        r = arr[front];
        front = (front + 1) % 500;
        count--;

        return true;
    }

    void display()
    {
        if (count == 0)
        {
            cout << "\nNo pending requests.\n";
            return;
        }

        cout << "\nPENDING REPLENISHMENT REQUESTS\n";

        for (int i = 0; i < count; i++)
        {
            int index = (front + i) % 500;

            cout << "Product ID: " << arr[index].productID
                 << " | Requested Quantity: "
                 << arr[index].quantity << endl;
        }
    }
};

// ================= GLOBAL OBJECTS =================

BST inventory;
TransactionList history;
UndoStack undoStack;
ReplenishmentQueue requests;

int nextTransactionID = 1;

// ================= TRANSACTION FUNCTION =================

void recordTransaction(Product p, string type, int quantity)
{
    Transaction t;

    t.transactionID = nextTransactionID++;
    t.productID = p.id;
    t.productName = p.name;
    t.type = type;
    t.quantity = quantity;
    t.date = getDate();

    history.addTransaction(t);
    history.saveTransactions();
}

// ================= PRODUCT MANAGEMENT =================

void addProduct()
{
    Product p;

    cout << "\nADD NEW PRODUCT\n";

    p.id = getInt("Enter Product ID: ");

    if (p.id <= 0)
    {
        cout << "Product ID must be positive.\n";
        return;
    }

    if (inventory.searchProduct(p.id) != NULL)
    {
        cout << "Product ID already exists.\n";
        return;
    }

    p.name = getText("Enter Product Name: ");
    p.category = getText("Enter Category: ");

    if (p.name.empty() || p.category.empty())
    {
        cout << "Name and category cannot be empty.\n";
        return;
    }

    p.price = getDouble("Enter Price: ");
    p.quantity = getInt("Enter Quantity: ");
    p.reorderLevel = getInt("Enter Reorder Level: ");

    if (p.quantity < 0 || p.reorderLevel < 0)
    {
        cout << "Invalid quantity or reorder level.\n";
        return;
    }

    if (inventory.insertProduct(p))
    {
        inventory.saveProducts();
        cout << "\nProduct added successfully!\n";
    }
}

void searchProduct()
{
    int id = getInt("\nEnter Product ID: ");

    Product* p = inventory.searchProduct(id);

    if (p == NULL)
    {
        cout << "Product not found.\n";
        return;
    }

    cout << "\nProduct Details\n";
    cout << "ID: " << p->id << endl;
    cout << "Name: " << p->name << endl;
    cout << "Category: " << p->category << endl;
    cout << "Price: " << p->price << endl;
    cout << "Quantity: " << p->quantity << endl;
    cout << "Reorder Level: " << p->reorderLevel << endl;
}

void updateProduct()
{
    int id = getInt("\nEnter Product ID to update: ");

    Product* p = inventory.searchProduct(id);

    if (p == NULL)
    {
        cout << "Product not found.\n";
        return;
    }

    cout << "\nEnter New Details\n";

    string name = getText("New Name: ");
    string category = getText("New Category: ");
    double price = getDouble("New Price: ");
    int reorder = getInt("New Reorder Level: ");

    if (name.empty() || category.empty() || reorder < 0)
    {
        cout << "Invalid product details.\n";
        return;
    }

    p->name = name;
    p->category = category;
    p->price = price;
    p->reorderLevel = reorder;

    inventory.saveProducts();

    cout << "Product updated successfully.\n";
}

void deleteProduct()
{
    int id = getInt("\nEnter Product ID to delete: ");

    Product* p = inventory.searchProduct(id);

    if (p == NULL)
    {
        cout << "Product not found.\n";
        return;
    }

    string confirm = getText("Are you sure? (yes/no): ");

    if (confirm == "yes" || confirm == "YES")
    {
        inventory.deleteProduct(id);
        inventory.saveProducts();

        cout << "Product deleted successfully.\n";
    }
    else
    {
        cout << "Deletion cancelled.\n";
    }
}

// ================= STOCK MANAGEMENT =================

void stockIn()
{
    int id = getInt("\nEnter Product ID: ");

    Product* p = inventory.searchProduct(id);

    if (p == NULL)
    {
        cout << "Product not found.\n";
        return;
    }

    int quantity = getInt("Enter received quantity: ");

    if (quantity <= 0)
    {
        cout << "Quantity must be greater than zero.\n";
        return;
    }

    if (quantity > numeric_limits<int>::max() - p->quantity)
    {
        cout << "Quantity is too large.\n";
        return;
    }

    UndoData data = {id, p->quantity};

    if (!undoStack.push(data))
        return;

    p->quantity += quantity;

    recordTransaction(*p, "Stock In", quantity);
    inventory.saveProducts();

    cout << "Stock received successfully.\n";
    cout << "New Quantity: " << p->quantity << endl;
}

void stockOut()
{
    int id = getInt("\nEnter Product ID: ");

    Product* p = inventory.searchProduct(id);

    if (p == NULL)
    {
        cout << "Product not found.\n";
        return;
    }

    int quantity = getInt("Enter issued quantity: ");

    if (quantity <= 0)
    {
        cout << "Quantity must be greater than zero.\n";
        return;
    }

    if (quantity > p->quantity)
    {
        cout << "Insufficient stock available!\n";
        return;
    }

    UndoData data = {id, p->quantity};

    if (!undoStack.push(data))
        return;

    p->quantity -= quantity;

    recordTransaction(*p, "Stock Out", quantity);
    inventory.saveProducts();

    cout << "Stock issued successfully.\n";
    cout << "Remaining Quantity: " << p->quantity << endl;
}

// ================= UNDO OPERATION =================

void undoOperation()
{
    UndoData data;

    if (!undoStack.pop(data))
    {
        cout << "\nNo operation available to undo.\n";
        return;
    }

    Product* p = inventory.searchProduct(data.productID);

    if (p == NULL)
    {
        cout << "Product no longer exists. Undo unavailable.\n";
        return;
    }

    p->quantity = data.oldQuantity;

    history.removeLast();
    history.saveTransactions();
    inventory.saveProducts();

    cout << "\nLast stock operation undone successfully.\n";
    cout << "Restored Quantity: " << p->quantity << endl;
}

// ================= LOW STOCK REPORT =================

void lowStockReport()
{
    Product arr[1000];
    int total = inventory.getArray(arr);

    bool found = false;

    cout << "\nLOW STOCK PRODUCTS\n";

    for (int i = 0; i < total; i++)
    {
        if (arr[i].quantity <= arr[i].reorderLevel)
        {
            cout << "ID: " << arr[i].id
                 << " | Name: " << arr[i].name
                 << " | Quantity: " << arr[i].quantity
                 << " | Reorder Level: " << arr[i].reorderLevel
                 << endl;

            found = true;
        }
    }

    if (!found)
        cout << "No low-stock products.\n";
}

void outOfStockReport()
{
    Product arr[1000];
    int total = inventory.getArray(arr);

    bool found = false;

    cout << "\nOUT OF STOCK PRODUCTS\n";

    for (int i = 0; i < total; i++)
    {
        if (arr[i].quantity == 0)
        {
            cout << "ID: " << arr[i].id
                 << " | Name: " << arr[i].name << endl;

            found = true;
        }
    }

    if (!found)
        cout << "No out-of-stock products.\n";
}

// ================= SORTING =================

void sortProducts()
{
    Product arr[1000];
    int total = inventory.getArray(arr);

    if (total == 0)
    {
        cout << "No products available.\n";
        return;
    }

    if (total > 1000)
    {
        cout << "Too many products for this sorting operation.\n";
        return;
    }

    cout << "\nSORT PRODUCTS\n";
    cout << "1. By Price\n";
    cout << "2. By Quantity\n";
    cout << "3. By Name\n";

    int choice = getInt("Choose option: ");

    if (choice < 1 || choice > 3)
    {
        cout << "Invalid option.\n";
        return;
    }

    // Selection Sort

    for (int i = 0; i < total - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < total; j++)
        {
            bool smaller = false;

            if (choice == 1)
                smaller = arr[j].price < arr[minIndex].price;

            else if (choice == 2)
                smaller = arr[j].quantity < arr[minIndex].quantity;

            else
                smaller = arr[j].name < arr[minIndex].name;

            if (smaller)
                minIndex = j;
        }

        Product temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }

    cout << "\nSORTED PRODUCTS\n";

    for (int i = 0; i < total; i++)
    {
        cout << arr[i].id << " | "
             << arr[i].name << " | "
             << arr[i].price << " | "
             << arr[i].quantity << endl;
    }
}

// ================= INVENTORY REPORT =================

void inventoryReport()
{
    Product arr[1000];
    int total = inventory.getArray(arr);

    if (total > 1000)
    {
        cout << "Too many products for this report.\n";
        return;
    }

    double totalValue = 0;
    int totalQuantity = 0;
    int lowStock = 0;
    int outOfStock = 0;

    for (int i = 0; i < total; i++)
    {
        totalValue += arr[i].price * arr[i].quantity;
        totalQuantity += arr[i].quantity;

        if (arr[i].quantity <= arr[i].reorderLevel)
            lowStock++;

        if (arr[i].quantity == 0)
            outOfStock++;
    }

    cout << "\nINVENTORY SUMMARY\n";
    cout << "------------------------------\n";
    cout << "Total Products: " << total << endl;
    cout << "Total Stock Quantity: " << totalQuantity << endl;
    cout << "Low Stock Products: " << lowStock << endl;
    cout << "Out of Stock Products: " << outOfStock << endl;
    cout << "Total Inventory Value: Rs. "
         << fixed << setprecision(2) << totalValue << endl;
}

// ================= REPLENISHMENT QUEUE =================

void addReplenishmentRequest()
{
    int id = getInt("\nEnter Product ID: ");

    Product* p = inventory.searchProduct(id);

    if (p == NULL)
    {
        cout << "Product not found.\n";
        return;
    }

    int quantity = getInt("Enter requested quantity: ");

    if (quantity <= 0)
    {
        cout << "Quantity must be positive.\n";
        return;
    }

    Request r = {id, quantity};

    if (requests.enqueue(r))
        cout << "Replenishment request added.\n";
}

void processReplenishment()
{
    Request r;

    if (!requests.dequeue(r))
    {
        cout << "No pending requests.\n";
        return;
    }

    Product* p = inventory.searchProduct(r.productID);

    if (p == NULL ||
        r.quantity > numeric_limits<int>::max() - p->quantity)
    {
        cout << "Request could not be processed. Product missing or quantity too large.\n";
        return;
    }

    UndoData data = {r.productID, p->quantity};

    if (!undoStack.push(data))
    {
        requests.enqueue(r);
        return;
    }

    p->quantity += r.quantity;

    recordTransaction(*p, "Stock In", r.quantity);
    inventory.saveProducts();

    cout << "Replenishment processed successfully.\n";
    cout << "Product: " << p->name << endl;
    cout << "New Quantity: " << p->quantity << endl;
}

// ================= MAIN MENU =================

void displayMenu()
{
    cout << "\n";
    cout << "========================================\n";
    cout << "       INVENTORY MANAGEMENT SYSTEM      \n";
    cout << "========================================\n";

    cout << "1. Add Product\n";
    cout << "2. Display All Products\n";
    cout << "3. Search Product\n";
    cout << "4. Update Product\n";
    cout << "5. Delete Product\n";
    cout << "6. Stock In\n";
    cout << "7. Stock Out\n";
    cout << "8. Low Stock Report\n";
    cout << "9. Out of Stock Report\n";
    cout << "10. Transaction History\n";
    cout << "11. Undo Last Stock Operation\n";
    cout << "12. Add Replenishment Request\n";
    cout << "13. View Replenishment Queue\n";
    cout << "14. Process Replenishment\n";
    cout << "15. Sort Products\n";
    cout << "16. Inventory Summary\n";
    cout << "0. Exit\n";

    cout << "========================================\n";
}

// ================= MAIN FUNCTION =================

int main()
{
    inventory.loadProducts();
    history.loadTransactions(nextTransactionID);

    int choice;

    do
    {
        displayMenu();

        choice = getInt("Enter your choice: ");

        switch (choice)
        {
        case 1:
            addProduct();
            break;

        case 2:
            inventory.displayAll();
            break;

        case 3:
            searchProduct();
            break;

        case 4:
            updateProduct();
            break;

        case 5:
            deleteProduct();
            break;

        case 6:
            stockIn();
            break;

        case 7:
            stockOut();
            break;

        case 8:
            lowStockReport();
            break;

        case 9:
            outOfStockReport();
            break;

        case 10:
            history.displayTransactions();
            break;

        case 11:
            undoOperation();
            break;

        case 12:
            addReplenishmentRequest();
            break;

        case 13:
            requests.display();
            break;

        case 14:
            processReplenishment();
            break;

        case 15:
            sortProducts();
            break;

        case 16:
            inventoryReport();
            break;

        case 0:
            inventory.saveProducts();
            history.saveTransactions();
            cout << "\nData saved successfully.\n";
            cout << "Thank you for using Inventory Management System!\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
