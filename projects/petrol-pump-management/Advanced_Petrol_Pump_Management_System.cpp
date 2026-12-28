#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <ctime>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

// ============================================================
// ADVANCED PETROL PUMP MANAGEMENT SYSTEM
// Language: C++ (standard library only)
// Default login: admin
// Default password: 1234
// Data files are created automatically in the program folder.
// ============================================================

const string STOCK_FILE = "stock.txt";
const string SALES_FILE = "sales.txt";
const string EMPLOYEE_FILE = "employees.txt";
const string CUSTOMER_FILE = "customers.txt";
const string EXPENSE_FILE = "expenses.txt";

struct Sale {
    string id, date, time, fuel, customer;
    double liters = 0, rate = 0, amount = 0;
};

struct Employee {
    string id, name, phone, job, salary;
};

struct Customer {
    string id, name, phone, vehicle;
};

struct Expense {
    string id, date, title;
    double amount = 0;
};

double petrolStock = 5000;
double dieselStock = 5000;
double petrolPrice = 280;
double dieselPrice = 285;
double lowStockLimit = 500;

vector<Sale> sales;
vector<Employee> employees;
vector<Customer> customers;
vector<Expense> expenses;

// -------------------- General input helpers --------------------

string cleanField(string value) {
    // The pipe character is used as the file separator.
    replace(value.begin(), value.end(), '|', '/');
    return value;
}

string inputLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return cleanField(value);
}

double inputNumber(const string& prompt, double minimum = 0) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a number";
        if (minimum > 0) cout << " greater than or equal to " << minimum;
        cout << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int inputInt(const string& prompt, int minimum = 1, int maximum = 999999) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum && value <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid choice. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

vector<string> split(const string& line, char delimiter = '|') {
    vector<string> fields;
    string field;
    stringstream ss(line);
    while (getline(ss, field, delimiter)) fields.push_back(field);
    return fields;
}

string currentDate() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", local);
    return buffer;
}

string currentTime() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%H:%M:%S", local);
    return buffer;
}

string makeID(const string& prefix, int number) {
    ostringstream out;
    out << prefix << "-" << setw(5) << setfill('0') << number;
    return out.str();
}

void pauseScreen() {
    cout << "\nPress ENTER to continue...";
    cin.get();
}

void heading(const string& title) {
    cout << "\n============================================================\n";
    cout << "                 " << title << "\n";
    cout << "============================================================\n";
}

// -------------------- File save/load functions --------------------

void saveStock() {
    ofstream file(STOCK_FILE);
    if (!file) {
        cout << "Error: Could not save stock file.\n";
        return;
    }
    file << setprecision(12)
         << petrolStock << '\n' << dieselStock << '\n'
         << petrolPrice << '\n' << dieselPrice << '\n'
         << lowStockLimit << '\n';
}

void loadStock() {
    ifstream file(STOCK_FILE);
    if (file) {
        file >> petrolStock >> dieselStock >> petrolPrice
             >> dieselPrice >> lowStockLimit;
    }
    saveStock();
}

void saveSales() {
    ofstream file(SALES_FILE);
    for (const Sale& s : sales) {
        file << s.id << '|' << s.date << '|' << s.time << '|'
             << s.fuel << '|' << s.liters << '|' << s.rate << '|'
             << s.amount << '|' << s.customer << '\n';
    }
}

void loadSales() {
    sales.clear();
    ifstream file(SALES_FILE);
    string line;
    while (getline(file, line)) {
        vector<string> f = split(line);
        if (f.size() < 8) continue;
        try {
            Sale s;
            s.id = f[0]; s.date = f[1]; s.time = f[2]; s.fuel = f[3];
            s.liters = stod(f[4]); s.rate = stod(f[5]);
            s.amount = stod(f[6]); s.customer = f[7];
            sales.push_back(s);
        } catch (...) {
            // Ignore damaged or incomplete records.
        }
    }
}

void saveEmployees() {
    ofstream file(EMPLOYEE_FILE);
    for (const Employee& e : employees)
        file << e.id << '|' << e.name << '|' << e.phone << '|'
             << e.job << '|' << e.salary << '\n';
}

void loadEmployees() {
    employees.clear();
    ifstream file(EMPLOYEE_FILE);
    string line;
    while (getline(file, line)) {
        vector<string> f = split(line);
        if (f.size() >= 5)
            employees.push_back({f[0], f[1], f[2], f[3], f[4]});
    }
}

void saveCustomers() {
    ofstream file(CUSTOMER_FILE);
    for (const Customer& c : customers)
        file << c.id << '|' << c.name << '|' << c.phone
             << '|' << c.vehicle << '\n';
}

void loadCustomers() {
    customers.clear();
    ifstream file(CUSTOMER_FILE);
    string line;
    while (getline(file, line)) {
        vector<string> f = split(line);
        if (f.size() >= 4)
            customers.push_back({f[0], f[1], f[2], f[3]});
    }
}

void saveExpenses() {
    ofstream file(EXPENSE_FILE);
    for (const Expense& e : expenses)
        file << e.id << '|' << e.date << '|' << e.title
             << '|' << e.amount << '\n';
}

void loadExpenses() {
    expenses.clear();
    ifstream file(EXPENSE_FILE);
    string line;
    while (getline(file, line)) {
        vector<string> f = split(line);
        if (f.size() < 4) continue;
        try {
            expenses.push_back({f[0], f[1], f[2], stod(f[3])});
        } catch (...) {}
    }
}

void loadAllData() {
    loadStock();
    loadSales();
    loadEmployees();
    loadCustomers();
    loadExpenses();
}

// -------------------- Login --------------------

bool login() {
    heading("PETROL PUMP ADMIN LOGIN");
    const string correctUsername = "admin";
    const string correctPassword = "1234";

    for (int attempt = 1; attempt <= 3; ++attempt) {
        string username = inputLine("Username: ");
        string password = inputLine("Password: ");

        if (username == correctUsername && password == correctPassword) {
            cout << "\nLogin successful. Welcome, Admin!\n";
            return true;
        }
        cout << "Incorrect username or password. Attempts left: "
             << (3 - attempt) << "\n";
    }
    cout << "\nToo many incorrect attempts. Program closing.\n";
    return false;
}

// -------------------- Stock management --------------------

void viewStock() {
    heading("FUEL STOCK AND PRICE DETAILS");
    cout << fixed << setprecision(2);
    cout << "Petrol stock : " << petrolStock << " liters\n";
    cout << "Diesel stock : " << dieselStock << " liters\n";
    cout << "Petrol price : Rs. " << petrolPrice << " per liter\n";
    cout << "Diesel price : Rs. " << dieselPrice << " per liter\n";
    cout << "Low-stock alert level: " << lowStockLimit << " liters\n";

    if (petrolStock <= lowStockLimit)
        cout << "\nWARNING: Petrol stock is LOW. Please refill.\n";
    if (dieselStock <= lowStockLimit)
        cout << "WARNING: Diesel stock is LOW. Please refill.\n";
}

void addStock() {
    heading("ADD FUEL STOCK");
    cout << "1. Petrol\n2. Diesel\n";
    int choice = inputInt("Select fuel: ", 1, 2);
    double quantity = inputNumber("Enter quantity in liters: ", 0.01);

    if (choice == 1) petrolStock += quantity;
    else dieselStock += quantity;

    saveStock();
    cout << "\nStock updated successfully.\n";
}

void updatePrices() {
    heading("UPDATE FUEL PRICES");
    double newPetrol = inputNumber("New petrol price per liter: ", 0.01);
    double newDiesel = inputNumber("New diesel price per liter: ", 0.01);
    petrolPrice = newPetrol;
    dieselPrice = newDiesel;
    saveStock();
    cout << "\nFuel prices updated successfully.\n";
}

void setLowStockLimit() {
    heading("SET LOW STOCK ALERT");
    lowStockLimit = inputNumber("Enter alert level in liters: ", 0);
    saveStock();
    cout << "Low-stock alert level saved.\n";
}

// -------------------- ID helpers --------------------

bool saleIDExists(const string& id) {
    for (const Sale& s : sales) if (s.id == id) return true;
    return false;
}

bool employeeIDExists(const string& id, int ignoreIndex = -1) {
    for (int i = 0; i < (int)employees.size(); ++i)
        if (i != ignoreIndex && employees[i].id == id) return true;
    return false;
}

bool customerIDExists(const string& id, int ignoreIndex = -1) {
    for (int i = 0; i < (int)customers.size(); ++i)
        if (i != ignoreIndex && customers[i].id == id) return true;
    return false;
}

int nextSaleNumber() {
    int largest = 0;
    for (const Sale& s : sales) {
        size_t pos = s.id.find('-');
        if (pos != string::npos) {
            try { largest = max(largest, stoi(s.id.substr(pos + 1))); }
            catch (...) {}
        }
    }
    return largest + 1;
}

// -------------------- Fuel sale and bill --------------------

void sellFuel() {
    heading("FUEL SALE AND BILL GENERATION");
    cout << "1. Petrol (Rs. " << petrolPrice << "/liter)\n";
    cout << "2. Diesel (Rs. " << dieselPrice << "/liter)\n";
    int choice = inputInt("Select fuel type: ", 1, 2);

    string fuel = (choice == 1) ? "Petrol" : "Diesel";
    double available = (choice == 1) ? petrolStock : dieselStock;
    double rate = (choice == 1) ? petrolPrice : dieselPrice;

    cout << "Available " << fuel << " stock: " << available << " liters\n";
    double liters = inputNumber("Enter liters to sell: ", 0.01);

    if (liters > available) {
        cout << "\nSale cancelled: insufficient " << fuel << " stock.\n";
        return;
    }

    string customer = inputLine("Customer name (or walk-in): ");
    if (customer.empty()) customer = "Walk-in Customer";

    double amount = liters * rate;
    if (choice == 1) petrolStock -= liters;
    else dieselStock -= liters;

    Sale s;
    s.id = makeID("TXN", nextSaleNumber());
    s.date = currentDate();
    s.time = currentTime();
    s.fuel = fuel;
    s.customer = customer;
    s.liters = liters;
    s.rate = rate;
    s.amount = amount;
    sales.push_back(s);

    saveStock();
    saveSales();

    heading("CUSTOMER RECEIPT");
    cout << fixed << setprecision(2);
    cout << "Transaction ID : " << s.id << '\n';
    cout << "Date           : " << s.date << '\n';
    cout << "Time           : " << s.time << '\n';
    cout << "Customer       : " << s.customer << '\n';
    cout << "Fuel type      : " << s.fuel << '\n';
    cout << "Quantity       : " << s.liters << " liters\n";
    cout << "Rate per liter : Rs. " << s.rate << '\n';
    cout << "---------------------------------------------\n";
    cout << "TOTAL BILL     : Rs. " << s.amount << '\n';
    cout << "=============================================\n";
    cout << "          THANK YOU FOR VISITING!\n";
    cout << "=============================================\n";

    if (petrolStock <= lowStockLimit || dieselStock <= lowStockLimit)
        cout << "\nReminder: One or more fuel stocks are at/below alert level.\n";
}

// -------------------- Sales reports --------------------

void salesReport() {
    heading("SALES REPORT");
    if (sales.empty()) {
        cout << "No sales records found.\n";
        return;
    }

    double totalSales = 0, todaySales = 0;
    double petrolLiters = 0, dieselLiters = 0;
    double petrolRevenue = 0, dieselRevenue = 0;
    string today = currentDate();
    string month = today.substr(0, 7);
    double monthlySales = 0;

    cout << left << setw(15) << "Transaction"
         << setw(13) << "Date" << setw(10) << "Fuel"
         << right << setw(12) << "Liters"
         << setw(14) << "Amount" << '\n';
    cout << string(64, '-') << '\n';

    cout << fixed << setprecision(2);
    for (const Sale& s : sales) {
        cout << left << setw(15) << s.id
             << setw(13) << s.date << setw(10) << s.fuel
             << right << setw(12) << s.liters
             << setw(14) << s.amount << '\n';

        totalSales += s.amount;
        if (s.date == today) todaySales += s.amount;
        if (s.date.substr(0, 7) == month) monthlySales += s.amount;

        if (s.fuel == "Petrol") {
            petrolLiters += s.liters;
            petrolRevenue += s.amount;
        } else if (s.fuel == "Diesel") {
            dieselLiters += s.liters;
            dieselRevenue += s.amount;
        }
    }

    cout << string(64, '-') << '\n';
    cout << "Today's sales       : Rs. " << todaySales << '\n';
    cout << "This month's sales  : Rs. " << monthlySales << '\n';
    cout << "Total sales         : Rs. " << totalSales << '\n';
    cout << "Petrol sold         : " << petrolLiters
         << " liters | Revenue: Rs. " << petrolRevenue << '\n';
    cout << "Diesel sold         : " << dieselLiters
         << " liters | Revenue: Rs. " << dieselRevenue << '\n';
}

void searchTransaction() {
    heading("SEARCH TRANSACTION");
    string id = inputLine("Enter transaction ID (example TXN-00001): ");
    for (const Sale& s : sales) {
        if (s.id == id) {
            cout << fixed << setprecision(2);
            cout << "\nTransaction ID: " << s.id
                 << "\nDate: " << s.date
                 << "\nTime: " << s.time
                 << "\nCustomer: " << s.customer
                 << "\nFuel: " << s.fuel
                 << "\nLiters: " << s.liters
                 << "\nRate: Rs. " << s.rate
                 << "\nAmount: Rs. " << s.amount << '\n';
            return;
        }
    }
    cout << "Transaction not found.\n";
}

// -------------------- Employee management (CRUD) --------------------

void addEmployee() {
    heading("ADD EMPLOYEE");
    Employee e;
    e.id = inputLine("Employee ID: ");
    if (e.id.empty() || employeeIDExists(e.id)) {
        cout << "ID is empty or already exists. Employee not added.\n";
        return;
    }
    e.name = inputLine("Employee name: ");
    e.phone = inputLine("Phone number: ");
    e.job = inputLine("Job / designation: ");
    e.salary = inputLine("Monthly salary: ");
    employees.push_back(e);
    saveEmployees();
    cout << "Employee added successfully.\n";
}

void viewEmployees() {
    heading("EMPLOYEE RECORDS");
    if (employees.empty()) {
        cout << "No employee records found.\n";
        return;
    }
    for (const Employee& e : employees) {
        cout << "\nID: " << e.id << "\nName: " << e.name
             << "\nPhone: " << e.phone << "\nJob: " << e.job
             << "\nMonthly salary: " << e.salary << "\n";
        cout << "---------------------------------------------\n";
    }
}

void searchEmployee() {
    heading("SEARCH EMPLOYEE");
    string id = inputLine("Enter employee ID: ");
    for (const Employee& e : employees) {
        if (e.id == id) {
            cout << "\nID: " << e.id << "\nName: " << e.name
                 << "\nPhone: " << e.phone << "\nJob: " << e.job
                 << "\nMonthly salary: " << e.salary << '\n';
            return;
        }
    }
    cout << "Employee not found.\n";
}

void updateEmployee() {
    heading("UPDATE EMPLOYEE");
    string id = inputLine("Enter employee ID to update: ");
    for (int i = 0; i < (int)employees.size(); ++i) {
        if (employees[i].id == id) {
            cout << "Leave a field empty to keep its old value.\n";
            string value;
            value = inputLine("New name [" + employees[i].name + "]: ");
            if (!value.empty()) employees[i].name = value;
            value = inputLine("New phone [" + employees[i].phone + "]: ");
            if (!value.empty()) employees[i].phone = value;
            value = inputLine("New job [" + employees[i].job + "]: ");
            if (!value.empty()) employees[i].job = value;
            value = inputLine("New salary [" + employees[i].salary + "]: ");
            if (!value.empty()) employees[i].salary = value;
            saveEmployees();
            cout << "Employee updated successfully.\n";
            return;
        }
    }
    cout << "Employee not found.\n";
}

void deleteEmployee() {
    heading("DELETE EMPLOYEE");
    string id = inputLine("Enter employee ID to delete: ");
    for (auto it = employees.begin(); it != employees.end(); ++it) {
        if (it->id == id) {
            string confirm = inputLine("Type YES to confirm deletion: ");
            if (confirm == "YES") {
                employees.erase(it);
                saveEmployees();
                cout << "Employee deleted.\n";
            } else cout << "Deletion cancelled.\n";
            return;
        }
    }
    cout << "Employee not found.\n";
}

void employeeMenu() {
    int choice;
    do {
        heading("EMPLOYEE MANAGEMENT");
        cout << "1. Add employee\n2. View all employees\n3. Search employee\n";
        cout << "4. Update employee\n5. Delete employee\n0. Back\n";
        choice = inputInt("Choice: ", 0, 5);
        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

// -------------------- Customer management (CRUD) --------------------

void addCustomer() {
    heading("ADD CUSTOMER");
    Customer c;
    c.id = inputLine("Customer ID: ");
    if (c.id.empty() || customerIDExists(c.id)) {
        cout << "ID is empty or already exists. Customer not added.\n";
        return;
    }
    c.name = inputLine("Customer name: ");
    c.phone = inputLine("Phone number: ");
    c.vehicle = inputLine("Vehicle number/type: ");
    customers.push_back(c);
    saveCustomers();
    cout << "Customer added successfully.\n";
}

void viewCustomers() {
    heading("CUSTOMER RECORDS");
    if (customers.empty()) {
        cout << "No customer records found.\n";
        return;
    }
    for (const Customer& c : customers) {
        cout << "\nID: " << c.id << "\nName: " << c.name
             << "\nPhone: " << c.phone << "\nVehicle: " << c.vehicle << '\n';
        cout << "---------------------------------------------\n";
    }
}

void searchCustomer() {
    heading("SEARCH CUSTOMER");
    string id = inputLine("Enter customer ID: ");
    for (const Customer& c : customers) {
        if (c.id == id) {
            cout << "\nID: " << c.id << "\nName: " << c.name
                 << "\nPhone: " << c.phone << "\nVehicle: " << c.vehicle << '\n';
            return;
        }
    }
    cout << "Customer not found.\n";
}

void updateCustomer() {
    heading("UPDATE CUSTOMER");
    string id = inputLine("Enter customer ID to update: ");
    for (Customer& c : customers) {
        if (c.id == id) {
            cout << "Leave a field empty to keep its old value.\n";
            string value;
            value = inputLine("New name [" + c.name + "]: ");
            if (!value.empty()) c.name = value;
            value = inputLine("New phone [" + c.phone + "]: ");
            if (!value.empty()) c.phone = value;
            value = inputLine("New vehicle [" + c.vehicle + "]: ");
            if (!value.empty()) c.vehicle = value;
            saveCustomers();
            cout << "Customer updated successfully.\n";
            return;
        }
    }
    cout << "Customer not found.\n";
}

void deleteCustomer() {
    heading("DELETE CUSTOMER");
    string id = inputLine("Enter customer ID to delete: ");
    for (auto it = customers.begin(); it != customers.end(); ++it) {
        if (it->id == id) {
            string confirm = inputLine("Type YES to confirm deletion: ");
            if (confirm == "YES") {
                customers.erase(it);
                saveCustomers();
                cout << "Customer deleted.\n";
            } else cout << "Deletion cancelled.\n";
            return;
        }
    }
    cout << "Customer not found.\n";
}

void customerMenu() {
    int choice;
    do {
        heading("CUSTOMER MANAGEMENT");
        cout << "1. Add customer\n2. View all customers\n3. Search customer\n";
        cout << "4. Update customer\n5. Delete customer\n0. Back\n";
        choice = inputInt("Choice: ", 0, 5);
        switch (choice) {
            case 1: addCustomer(); break;
            case 2: viewCustomers(); break;
            case 3: searchCustomer(); break;
            case 4: updateCustomer(); break;
            case 5: deleteCustomer(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

// -------------------- Expense management and profit --------------------

void addExpense() {
    heading("ADD BUSINESS EXPENSE");
    Expense e;
    e.id = makeID("EXP", (int)expenses.size() + 1);
    e.date = currentDate();
    e.title = inputLine("Expense description: ");
    e.amount = inputNumber("Expense amount (Rs.): ", 0.01);
    expenses.push_back(e);
    saveExpenses();
    cout << "Expense saved. Expense ID: " << e.id << '\n';
}

void viewExpenses() {
    heading("EXPENSE RECORDS");
    if (expenses.empty()) {
        cout << "No expense records found.\n";
        return;
    }
    double total = 0;
    cout << fixed << setprecision(2);
    for (const Expense& e : expenses) {
        cout << e.id << " | " << e.date << " | "
             << e.title << " | Rs. " << e.amount << '\n';
        total += e.amount;
    }
    cout << "\nTotal recorded expenses: Rs. " << total << '\n';
}

void profitReport() {
    heading("ESTIMATED BUSINESS PROFIT REPORT");
    double revenue = 0, totalExpenses = 0;
    for (const Sale& s : sales) revenue += s.amount;
    for (const Expense& e : expenses) totalExpenses += e.amount;

    // This is an estimated cash surplus, not a formal accounting profit.
    // Cost of purchasing fuel, taxes and other liabilities are not recorded.
    cout << fixed << setprecision(2);
    cout << "Total recorded sales     : Rs. " << revenue << '\n';
    cout << "Total recorded expenses  : Rs. " << totalExpenses << '\n';
    cout << "Estimated balance        : Rs. " << revenue - totalExpenses << '\n';
    cout << "\nNote: This is sales minus entered expenses only. "
         << "It is not net profit because fuel purchase cost, taxes and "
         << "other costs are not included.\n";
}

void expenseMenu() {
    int choice;
    do {
        heading("EXPENSE MANAGEMENT");
        cout << "1. Add expense\n2. View expenses\n3. Estimated profit report\n0. Back\n";
        choice = inputInt("Choice: ", 0, 3);
        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewExpenses(); break;
            case 3: profitReport(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

// -------------------- Main dashboard --------------------

void dashboard() {
    int choice;
    do {
        heading("PETROL PUMP MANAGEMENT SYSTEM");
        cout << "1.  View fuel stock and prices\n";
        cout << "2.  Add fuel stock\n";
        cout << "3.  Update fuel prices\n";
        cout << "4.  Sell fuel / Generate bill\n";
        cout << "5.  Sales report (daily/monthly/total)\n";
        cout << "6.  Search transaction\n";
        cout << "7.  Employee management\n";
        cout << "8.  Customer management\n";
        cout << "9.  Expense management / Profit report\n";
        cout << "10. Set low-stock alert level\n";
        cout << "11. Logout\n";
        cout << "0.  Exit program\n";
        cout << "------------------------------------------------------------\n";

        choice = inputInt("Enter your choice: ", 0, 11);

        switch (choice) {
            case 1: viewStock(); pauseScreen(); break;
            case 2: addStock(); pauseScreen(); break;
            case 3: updatePrices(); pauseScreen(); break;
            case 4: sellFuel(); pauseScreen(); break;
            case 5: salesReport(); pauseScreen(); break;
            case 6: searchTransaction(); pauseScreen(); break;
            case 7: employeeMenu(); break;
            case 8: customerMenu(); break;
            case 9: expenseMenu(); break;
            case 10: setLowStockLimit(); pauseScreen(); break;
            case 11:
                cout << "\nLogged out successfully.\n";
                return;
            case 0:
                cout << "\nThank you for using Petrol Pump Management System.\n";
                return;
        }
    } while (true);
}

int main() {
    loadAllData();

    heading("WELCOME TO PETROL PUMP MANAGEMENT SYSTEM");
    cout << "Default username: admin\n";
    cout << "Default password: 1234\n";
    cout << "\nIMPORTANT: Change the default credentials in the source code "
         << "before using this for real business.\n";

    if (login()) dashboard();

    return 0;
}