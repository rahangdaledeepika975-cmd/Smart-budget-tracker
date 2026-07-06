// SmartBudgetTracker.cpp
// Developed by: Nilesh, Harsh & Deepika
// Fancy console UI, Windows-only (uses <windows.h>, conio.h, Sleep, SetConsoleTextAttribute)
// Compile: g++ SmartBudgetTracker.cpp -std=c++17 -o SmartBudgetTracker

#include <bits/stdc++.h>
#include <windows.h>
#include <conio.h>
using namespace std;

// ---------------------- Utilities: Colors & Console ----------------------
enum ConsoleColor {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3, RED = 4, MAGENTA = 5,
    BROWN = 6, LIGHTGRAY = 7, DARKGRAY = 8, LIGHTBLUE = 9, LIGHTGREEN = 10,
    LIGHTCYAN = 11, LIGHTRED = 12, LIGHTMAGENTA = 13, YELLOW = 14, WHITE = 15
};

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void clearScreen() {
    system("cls");
}

void pauseConsole() {
    setColor(YELLOW);
    cout << "\nPress any key to continue . . .";
    setColor(LIGHTGRAY);
    _getch();
}

void drawLine(int width = 100, int color = LIGHTBLUE) {
    setColor(color);
    for (int i = 0; i < width; ++i) cout << "=";
    cout << "\n";
    setColor(LIGHTGRAY);
}

void centerText(const string &text, int width = 100, int color = LIGHTCYAN) {
    int pad = max(0, (width - (int)text.size()) / 2);
    cout << string(pad, ' ');
    setColor(color);
    cout << text << "\n";
    setColor(LIGHTGRAY);
}

// Animated loading bar (simple)
void loadingAnimation(const string &msg = "Loading", int loops = 1, int speed_ms = 20) {
    setColor(YELLOW);
    cout << msg << " ";
    setColor(GREEN);
    cout << "[";
    int total = 30;
    for (int l = 0; l < loops; ++l) {
        for (int i = 0; i <= total; ++i) {
            cout << char(219);
            cout.flush();
            Sleep(speed_ms);
        }
        if (l + 1 != loops) {
            cout << "]\r";
            cout << string(msg.size() + 1, ' ') << "\r";
            setColor(YELLOW);
            cout << msg << " ";
            setColor(GREEN);
            cout << "[";
        }
    }
    cout << "] Done!\n";
    setColor(LIGHTGRAY);
}

// small beep
void beepOk() { Beep(800, 80); }
void beepErr() { Beep(400, 180); }

// ---------------------- Data Model ----------------------
struct Expense {
    int id;
    string date;        // "DD/MM/YYYY"
    string category;
    string description;
    string paymentMethod; // "Cash", "Card", "UPI", etc.
    string expenseType;   // "Personal", "Business"
    double amount;

    string serialize() const {
        // CSV style with escaping for description
        string d = description;
        // replace any newline or comma by space for safety
        for (char &c : d) if (c == '\n' || c == ',' || c == '\r') c = ' ';
        stringstream ss;
        ss << id << "," << date << "," << category << "," << fixed << setprecision(2)
           << amount << "," << paymentMethod << "," << expenseType << "," << d;
        return ss.str();
    }

    static Expense deserialize(const string &line) {
        Expense e;
        string tmp;
        stringstream ss(line);
        getline(ss, tmp, ','); e.id = stoi(tmp);
        getline(ss, e.date, ',');
        getline(ss, e.category, ',');
        getline(ss, tmp, ','); e.amount = stod(tmp);
        getline(ss, e.paymentMethod, ',');
        getline(ss, e.expenseType, ',');
        getline(ss, e.description);
        return e;
    }
};

// ---------------------- Global Database ----------------------
vector<Expense> expenses;
int nextId = 1;
const string DATA_FILENAME = "smartbudget_data.csv";

// ---------------------- Persistence ----------------------
bool saveToFile(const string &filename = DATA_FILENAME) {
    ofstream ofs(filename);
    if (!ofs.is_open()) return false;
    for (auto &e : expenses) {
        ofs << e.serialize() << "\n";
    }
    ofs.close();
    return true;
}

bool loadFromFile(const string &filename = DATA_FILENAME) {
    ifstream ifs(filename);
    if (!ifs.is_open()) return false;
    expenses.clear();
    string line;
    int maxId = 0;
    while (getline(ifs, line)) {
        if (line.empty()) continue;
        Expense e = Expense::deserialize(line);
        expenses.push_back(e);
        if (e.id > maxId) maxId = e.id;
    }
    ifs.close();
    nextId = maxId + 1;
    return true;
}

// ---------------------- Display Helpers ----------------------
void printExpenseHeader() {
    setColor(LIGHTBLUE);
    cout << setw(5) << "ID" << " | " << setw(12) << "Date" << " | " << setw(12) << "Category"
         << " | " << setw(10) << "Amount" << " | " << setw(10) << "Payment" << " | "
         << setw(10) << "Type" << " | " << "Description\n";
    setColor(LIGHTGRAY);
    drawLine(100, LIGHTBLUE);
}

void showExpense(const Expense &e) {
    setColor(LIGHTGREEN);
    cout << setw(5) << e.id << " | " << setw(12) << e.date << " | " << setw(12) << e.category
         << " | " << setw(10) << fixed << setprecision(2) << e.amount
         << " | " << setw(10) << e.paymentMethod << " | " << setw(10) << e.expenseType << " | "<<e.description << "\n";;
 
}

// ---------------------- Functionalities ----------------------
void addExpenseInteractive() {
    clearScreen();
    drawLine();
    centerText("Add New Expense", 100, LIGHTCYAN);
    drawLine();

    Expense e;
    e.id = nextId++;

    cout << "Enter Date (DD/MM/YYYY): ";
    cin >> e.date;

    cout << "Enter Category (e.g., Food, Travel, Bills): ";
    cin >> ws;
    getline(cin, e.category);

    cout << "Enter Amount: ";
    while (!(cin >> e.amount) || e.amount < 0) {
        setColor(LIGHTRED);
        cout << "Invalid amount. Enter a positive number: ";
        setColor(LIGHTGRAY);
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Description: ";
    getline(cin, e.description);

    cout << "Enter Payment Method (Cash/Card/UPI): ";
    cin >> e.paymentMethod;

    cout << "Enter Expense Type (Personal/Business): ";
    cin >> e.expenseType;

    expenses.push_back(e);
    setColor(LIGHTGREEN);
    cout << "\nExpense added successfully (ID: " << e.id << ")!\n";
    setColor(LIGHTGRAY);
    beepOk();
    loadingAnimation("Saving", 1, 12);
    saveToFile();
    pauseConsole();
}

void viewAllExpenses() {
    clearScreen();
    drawLine();
    centerText("All Expenses", 100, LIGHTCYAN);
    drawLine();

    if (expenses.empty()) {
        setColor(LIGHTRED);
        cout << "No records found. Add some expenses first!\n";
        setColor(LIGHTGRAY);
    } else {
        printExpenseHeader();
        // Sort by date or id? Keep insertion order; also allow sorting later.
        for (auto &e : expenses) showExpense(e);
        drawLine();
    }
    pauseConsole();
}

void searchByCategory() {
    clearScreen();
    drawLine();
    centerText("Search Expenses: Category", 100, LIGHTCYAN);
    drawLine();

    string cat;
    cout << "Enter category to search: ";
    cin >> ws;
    getline(cin, cat);

    vector<Expense> found;
    for (auto &e : expenses) {
        if (e.category == cat) found.push_back(e);
    }
    if (found.empty()) {
        setColor(LIGHTRED);
        cout << "No expenses found under category \"" << cat << "\"\n";
        setColor(LIGHTGRAY);
    } else {
        setColor(LIGHTGREEN);
        cout << found.size() << " result(s) found:\n";
        setColor(LIGHTGRAY);
        printExpenseHeader();
        for (auto &e : found) showExpense(e);
    }
    pauseConsole();
}

void searchByDate() {
    clearScreen();
    drawLine();
    centerText("Search Expenses: Date", 100, LIGHTCYAN);
    drawLine();

    string dt;
    cout << "Enter date (DD/MM/YYYY): ";
    cin >> dt;

    vector<Expense> found;
    for (auto &e : expenses) if (e.date == dt) found.push_back(e);

    if (found.empty()) {
        setColor(LIGHTRED);
        cout << "No expenses found on date " << dt << "\n";
        setColor(LIGHTGRAY);
    } else {
        setColor(LIGHTGREEN);
        cout << found.size() << " expense(s) on " << dt << ":\n";
        setColor(LIGHTGRAY);
        printExpenseHeader();
        for (auto &e : found) showExpense(e);
    }
    pauseConsole();
}

void deleteExpense() {
    clearScreen();
    drawLine();
    centerText("Delete Expense", 100, LIGHTCYAN);
    drawLine();

    int id;
    cout << "Enter Expense ID to delete: ";
    cin >> id;
    auto it = find_if(expenses.begin(), expenses.end(), [id](const Expense &e){ return e.id == id; });
    if (it == expenses.end()) {
        setColor(LIGHTRED);
        cout << "No expense found with ID " << id << "\n";
        setColor(LIGHTGRAY);
        beepErr();
    } else {
        setColor(YELLOW);
        cout << "Are you sure you want to delete ID " << id << " (y/n)? ";
        char ch = _getch();
        cout << ch << "\n";
        if (ch == 'y' || ch == 'Y') {
            expenses.erase(it);
            setColor(LIGHTGREEN);
            cout << "Expense deleted.\n";
            setColor(LIGHTGRAY);
            saveToFile();
        } else {
            setColor(LIGHTBLUE);
            cout << "Delete canceled.\n";
            setColor(LIGHTGRAY);
        }
    }
    pauseConsole();
}

void editExpense() {
    clearScreen();
    drawLine();
    centerText("Edit Expense", 100, LIGHTCYAN);
    drawLine();

    int id;
    cout << "Enter Expense ID to edit: ";
    cin >> id;
    auto it = find_if(expenses.begin(), expenses.end(), [id](const Expense &e){ return e.id == id; });
    if (it == expenses.end()) {
        setColor(LIGHTRED);
        cout << "No expense with ID " << id << "\n";
        setColor(LIGHTGRAY);
        beepErr();
        pauseConsole();
        return;
    }
    Expense &e = *it;
    setColor(LIGHTBLUE);
    cout << "Editing Expense (ID: " << e.id << ")\n";
    setColor(LIGHTGRAY);

    cout << "Current Date (" << e.date << ") New (enter to keep): ";
    string tmp;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, tmp);
    if (!tmp.empty()) e.date = tmp;

    cout << "Current Category (" << e.category << ") New: ";
    getline(cin, tmp);
    if (!tmp.empty()) e.category = tmp;

    cout << "Current Amount (" << e.amount << ") New: ";
    getline(cin, tmp);
    if (!tmp.empty()) e.amount = stod(tmp);

    cout << "Current Description (" << e.description << ") New: ";
    getline(cin, tmp);
    if (!tmp.empty()) e.description = tmp;

    cout << "Current Payment Method (" << e.paymentMethod << ") New: ";
    getline(cin, tmp);
    if (!tmp.empty()) e.paymentMethod = tmp;

    cout << "Current Expense Type (" << e.expenseType << ") New: ";
    getline(cin, tmp);
    if (!tmp.empty()) e.expenseType = tmp;

    setColor(LIGHTGREEN);
    cout << "Expense updated.\n";
    setColor(LIGHTGRAY);
    saveToFile();
    pauseConsole();
}

void summaryStats() {
    clearScreen();
    drawLine();
    centerText("Summary Statistics", 100, LIGHTCYAN);
    drawLine();

    if (expenses.empty()) {
        setColor(LIGHTRED);
        cout << "No data to summarize.\n";
        setColor(LIGHTGRAY);
        pauseConsole();
        return;
    }

    double total = 0;
    map<string, double> byCategory;
    map<string, double> byPayment;
    for (auto &e : expenses) {
        total += e.amount;
        byCategory[e.category] += e.amount;
        byPayment[e.paymentMethod] += e.amount;
    }

    setColor(LIGHTGREEN);
    cout << "Total Spent: " << fixed << setprecision(2) << total << "\n\n";
    setColor(LIGHTCYAN);
    cout << "By Category:\n";
    setColor(LIGHTGRAY);
    for (auto &p : byCategory) {
        cout << "  " << setw(12) << p.first << " : " << fixed << setprecision(2) << p.second << "\n";
    }
    cout << "\n";
    setColor(LIGHTCYAN);
    cout << "By Payment Method:\n";
    setColor(LIGHTGRAY);
    for (auto &p: byPayment) {
        cout << "  " << setw(12) << p.first << " : " << fixed << setprecision(2) << p.second << "\n";
    }
    setColor(LIGHTGRAY);
    drawLine();
    pauseConsole();
}

void exportCSV() {
    clearScreen();
    drawLine();
    centerText("Export CSV", 100, LIGHTCYAN);
    drawLine();

    string outname;
    cout << "Enter filename to export (e.g., export.csv): ";
    cin >> outname;
    ofstream ofs(outname);
    if (!ofs.is_open()) {
        setColor(LIGHTRED);
        cout << "Failed to open file for writing\n";
        setColor(LIGHTGRAY);
        pauseConsole();
        return;
    }
    // header
    ofs << "ID,Date,Category,Amount,PaymentMethod,ExpenseType,Description\n";
    for (auto &e : expenses) ofs << e.serialize() << "\n";
    ofs.close();
    setColor(LIGHTGREEN);
    cout << "Exported " << expenses.size() << " records to " << outname << "\n";
    setColor(LIGHTGRAY);
    pauseConsole();
    // small delight
    beepOk();
}

void sortMenu() {
    clearScreen();
    drawLine();
    centerText("Sort Expenses", 100, LIGHTCYAN);
    drawLine();
    cout << "Sort by:\n1. ID (ascending)\n2. Amount (descending)\n3. Date (lexicographical)\n4. Category\nEnter choice: ";
    int ch; cin >> ch;
    if (ch == 1) sort(expenses.begin(), expenses.end(), [](const Expense &a, const Expense &b){ return a.id < b.id; });
    else if (ch == 2) sort(expenses.begin(), expenses.end(), [](const Expense &a, const Expense &b){ return a.amount > b.amount; });
    else if (ch == 3) sort(expenses.begin(), expenses.end(), [](const Expense &a, const Expense &b){ return a.date < b.date; });
    else if (ch == 4) sort(expenses.begin(), expenses.end(), [](const Expense &a, const Expense &b){ return a.category < b.category; });
    else {
        setColor(LIGHTRED);
        cout << "Invalid choice.\n";
        setColor(LIGHTGRAY);
        pauseConsole();
        return;
    }
    setColor(LIGHTGREEN);
    cout << "Sorted.\n";
    setColor(LIGHTGRAY);
    pauseConsole();
}

// ---------------------- Fancy Intro & About ----------------------

void fancyIntro() {
    clearScreen();

    setColor(LIGHTMAGENTA);
    cout << R"(   
   _____ __  ______    ____  ______   ____  __  ______  __________________   __________  ___   ________ __ __________ 
  / ___//  |/  /   |  / __ \/_  __/  / __ )/ / / / __ \/ ____/ ____/_  __/  /_  __/ __ \/   | / ____/ //_// ____/ __ \
  \__ \/ /|_/ / /| | / /_/ / / /    / __  / / / / / / / / __/ __/   / /      / / / /_/ / /| |/ /   / ,<  / __/ / /_/ /
 ___/ / /  / / ___ |/ _, _/ / /    / /_/ / /_/ / /_/ / /_/ / /___  / /      / / / _, _/ ___ / /___/ /| |/ /___/ _, _/ 
/____/_/  /_/_/  |_/_/ |_| /_/    /_____/\____/_____/\____/_____/ /_/      /_/ /_/ |_/_/  |_\____/_/ |_/_____/_/ |_|  
                                                                                                                      
)" << endl;
    setColor(LIGHTCYAN);
    //cout << "\n\n\t\t\tSMART BUDGET TRACKER\n"; option     
    centerText("Developed by: Nilesh, Harsh & Deepika",100,LIGHTBLUE); 
    centerText("Manage your expenses smartly and efficiently!",100,LIGHTGREEN);
    // 10 seconds tak title screen par dikhe
    Sleep(10000);
    loadingAnimation("Initializing Smart Budget Tracker", 1, 8);
    Sleep(300);
}

// About screen
void aboutScreen() {
    clearScreen();
    drawLine();
    centerText("About Smart Budget Tracker", 100, LIGHTCYAN);
    drawLine();
    cout << "Smart Budget Tracker is a simple console-based expense manager\n"
         << "built for quick tracking of daily expenses with friendly UI.\n\n";
    cout << "Features:\n"
         << " - Add, View, Search, Edit, Delete expenses\n"
         << " - Save and load from file (auto-saved)\n"
         << " - Summary statistics and CSV export\n"
         << " - Sort and filter options\n\n";
    cout << "Authors: Nilesh, Harsh & Deepika\n";
    drawLine();
    pauseConsole();
}

// ---------------------- Main Menu ----------------------
void mainMenu() {
    int choice = 0;
    do {
        clearScreen();
        drawLine();
        centerText("** Smart Budget Tracker ** ", 100, LIGHTCYAN);
        drawLine();
        setColor(YELLOW);
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Search (Category / Date)\n";
        cout << "4. Edit Expense\n";
        cout << "5. Delete Expense\n";
        cout << "6. Summary & Stats\n";
        cout << "7. Export CSV\n";
        cout << "8. Sort Expenses\n";
        cout << "9. About\n";
        cout << "10. Exit\n";
        setColor(LIGHTGRAY);
        drawLine();
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            setColor(LIGHTRED);
            cout << "Invalid input. Try again.\n";
            setColor(LIGHTGRAY);
            Sleep(800);
            continue;
        }
        switch (choice) {
            case 1: addExpenseInteractive(); break;
            case 2: viewAllExpenses(); break;
            case 3: {
                clearScreen();
                drawLine();
                centerText("Search Menu", 100, LIGHTCYAN);
                drawLine();
                cout << "1. Search by Category\n2. Search by Date\nEnter choice: ";
                int sc; cin >> sc;
                if (sc == 1) searchByCategory();
                else if (sc == 2) searchByDate();
                else {
                    setColor(LIGHTRED);
                    cout << "Invalid search choice.\n";
                    setColor(LIGHTGRAY);
                    pauseConsole();
                }
                break;
            }
            case 4: editExpense(); break;
            case 5: deleteExpense(); break;
            case 6: summaryStats(); break;
            case 7: exportCSV(); break;
            case 8: sortMenu(); break;
            case 9: aboutScreen(); break;
            case 10:
                clearScreen();
                setColor(LIGHTGREEN);
                centerText("Thanks for using Smart Budget Tracker!", 100, LIGHTGREEN);
                centerText("Developed by Nilesh, Harsh & Deepika", 100, LIGHTCYAN);
                loadingAnimation("Closing", 1, 10);
                setColor(LIGHTGRAY);
                break;
            default:
                setColor(LIGHTRED);
                cout << "Please choose a valid option.\n";
                setColor(LIGHTGRAY);
                Sleep(800);
                break;
        }
    } while (choice != 10);
}

// ---------------------- Entry Point ----------------------
int main() {
    // Try load previous data if exists
    loadFromFile();
    fancyIntro();
    mainMenu();
    return 0;
}