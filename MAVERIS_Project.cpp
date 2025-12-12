#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

class Item
{
private:
    string code;
    string name;
    int stock;
    double price;

public:
    Item() {}

    Item(string c, string n, int s, double p)
    {
        code = c;
        name = n;
        stock = s;
        price = p;
    }

    string getCode() { return code; }
    string getName() { return name; }
    int getStock() { return stock; }
    double getPrice() { return price; }

    void setName(string n) { name = n; }
    void setStock(int s) { stock = s; }
    void setPrice(double p) { price = p; }

    void display()
    {
        cout << code << " | " << name
             << " | Stock: " << stock
             << " | Price: " << price << endl;
    }
};

class Inventory
{
private:
    vector<Item> items;

public:
    void clearScreen()
    {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void waitForEnter()
    {
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
        clearScreen();
    }

    // ============================
    // LOAD JSON
    // ============================
    void loadFromJSON()
    {
        clearScreen();
        ifstream file("data.json");
        if (!file.is_open())
        {
            cout << "File data.json not found.\n";
            waitForEnter();
            return;
        }

        string json((istreambuf_iterator<char>(file)),
                    istreambuf_iterator<char>());
        file.close();

        items.clear();

        // parsing sederhana (manual)
        stringstream ss(json);
        string segment;

        while (getline(ss, segment, '{'))
        {
            if (segment.find("code") == string::npos)
                continue;

            string code, name;
            int stock = 0;
            double price = 0;

            // ambil code
            size_t pos = segment.find("\"code\"");
            if (pos != string::npos)
            {
                size_t start = segment.find("\"", pos + 6) + 1;
                size_t end = segment.find("\"", start);
                code = segment.substr(start, end - start);
            }

            // ambil name
            pos = segment.find("\"name\"");
            if (pos != string::npos)
            {
                size_t start = segment.find("\"", pos + 6) + 1;
                size_t end = segment.find("\"", start);
                name = segment.substr(start, end - start);
            }

            // ambil stock
            pos = segment.find("\"stock\"");
            if (pos != string::npos)
            {
                size_t start = segment.find(":", pos) + 1;
                stock = stoi(segment.substr(start));
            }

            // ambil price
            pos = segment.find("\"price\"");
            if (pos != string::npos)
            {
                size_t start = segment.find(":", pos) + 1;
                price = stod(segment.substr(start));
            }

            items.push_back(Item(code, name, stock, price));
        }

        cout << "Data successfully loaded from JSON.\n";
        waitForEnter();
    }

    // ============================
    // SAVE JSON
    // ============================
    void saveToJSON()
    {
        clearScreen();
        ofstream file("data.json");
        file << "[\n";

        for (int i = 0; i < items.size(); i++)
        {
            file << "  {\n";
            file << "    \"code\": \"" << items[i].getCode() << "\",\n";
            file << "    \"name\": \"" << items[i].getName() << "\",\n";
            file << "    \"stock\": " << items[i].getStock() << ",\n";
            file << "    \"price\": " << items[i].getPrice() << "\n";
            if (i == items.size() - 1)
                file << "  }\n";
            else
                file << "  },\n";
        }

        file << "]";
        file.close();
        cout << "Data successfully saved to JSON.\n";
        waitForEnter();
    }

    // ============================
    // CRUD FUNGSI
    // ============================
    void addItem()
    {
        char choice;
        do
        {
            clearScreen();
            string code, name;
            int stock;
            double price;

            cout << "Input Code : ";
            cin >> code;
            cout << "Input Name : ";
            cin.ignore();
            getline(cin, name);
            cout << "Input Stock: ";
            cin >> stock;
            cout << "Input Price: ";
            cin >> price;

            items.push_back(Item(code, name, stock, price));
            cout << "Item successfully added.\n";

            cout << "\nAdd more item? (y/n): ";
            cin >> choice;
        } while (choice == 'y' || choice == 'Y');
    }

    int findIndex(string code)
    {
        clearScreen();
        for (int i = 0; i < items.size(); i++)
        {
            if (items[i].getCode() == code)
                return i;
        }
        return -1;
    }

    void editItem()
    {
        char choice;
        do
        {
            clearScreen();
            string code;
            cout << "Enter item code to edit: ";
            cin >> code;

            int idx = findIndex(code);
            if (idx == -1)
            {
                cout << "Item not found.\n";
                cout << "\nEdit more item? (y/n): ";
                cin >> choice;
                continue;
            }

            int newStock;
            double newPrice;

            cout << "New Stock : ";
            cin >> newStock;
            cout << "New Price: ";
            cin >> newPrice;

            items[idx].setStock(newStock);
            items[idx].setPrice(newPrice);

            cout << "Item successfully updated.\n";

            cout << "\nEdit more item? (y/n): ";
            cin >> choice;
        } while (choice == 'y' || choice == 'Y');
    }

    void deleteItem()
    {
        char choice;
        do
        {
            clearScreen();
            string code;
            cout << "Item code to delete: ";
            cin >> code;

            int idx = findIndex(code);
            if (idx == -1)
            {
                cout << "Item not found.\n";
                cout << "\nDelete more item? (y/n): ";
                cin >> choice;
                continue;
            }

            cout << "\nItem details:\n";
            items[idx].display();
            
            char confirm;
            cout << "\nAre you sure you want to delete this item? (y/n): ";
            cin >> confirm;
            
            if (confirm == 'y' || confirm == 'Y')
            {
                items.erase(items.begin() + idx);
                cout << "Item successfully deleted.\n";
            }
            else
            {
                cout << "Delete cancelled.\n";
            }

            cout << "\nDelete more item? (y/n): ";
            cin >> choice;
        } while (choice == 'y' || choice == 'Y');
    }

    void showItems()
    {
        clearScreen();
        cout << "\n===== LIST ITEM =====\n";
        if (items.empty())
        {
            cout << "No data.\n";
            waitForEnter();
            return;
        }
        for (Item &item : items)
            item.display();
        waitForEnter();
    }

    void searchItem()
    {
        char choice;
        do
        {
            clearScreen();
            string code;
            cout << "Enter item code: ";
            cin >> code;

            int idx = findIndex(code);
            if (idx == -1)
            {
                cout << "Item not found.\n";
                cout << "\nSearch more item? (y/n): ";
                cin >> choice;
                continue;
            }

            cout << "Item found:\n";
            items[idx].display();

            cout << "\nSearch more item? (y/n): ";
            cin >> choice;
        } while (choice == 'y' || choice == 'Y');
    }
};

int main()
{
    Inventory inv;

    int choice;

    inv.clearScreen();

    do
    {
        cout << "\n===== INVENTORY =====\n";
        cout << "1. Add Item\n";
        cout << "2. Edit Item\n";
        cout << "3. Delete Item\n";
        cout << "4. Show All Items\n";
        cout << "5. Find Item\n";
        cout << "6. Save JSON\n";
        cout << "7. Load JSON\n";
        cout << "0. Exit\n";
        cout << "Choose Menu: ";
        
        while (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input, please enter a valid number!\n";
            cout << "Choose Menu: ";
        }

        switch (choice)
        {
        case 1:
            inv.addItem();
            inv.clearScreen();
            break;
        case 2:
            inv.editItem();
            inv.clearScreen();
            break;
        case 3:
            inv.deleteItem();
            inv.clearScreen();
            break;
        case 4:
            inv.showItems();
            break;
        case 5:
            inv.searchItem();
            inv.clearScreen();
            break;
        case 6:
            inv.saveToJSON();
            break;
        case 7:
            inv.loadFromJSON();
            break;
        case 0:
            inv.clearScreen();
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid input, please enter a valid number!\n";
            break;
        }

    } while (choice != 0);

    return 0;
}