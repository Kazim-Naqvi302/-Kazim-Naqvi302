#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Internet of Bodies (IoB) Monitor - educational console simulation.
// Sensor values are simulated; this program is NOT a medical device.

struct Reading {
    string timestamp;
    double heartRate = 0.0;
    double temperature = 0.0;
    int oxygen = 0;
    int steps = 0;
    string note;
};

const string DATA_FILE = "iob_readings.csv";
const string USERNAME = "admin";
const string PASSWORD = "IoB@2026";
vector<Reading> readings;

string nowText() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
    return buffer;
}

string clean(string value) {
    replace(value.begin(), value.end(), ',', ';');
    replace(value.begin(), value.end(), '\n', ' ');
    return value;
}

void pauseScreen() {
    cout << "\nPress ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid choice. Enter a value from " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt, double low, double high) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid number. Enter a value from " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void heading(const string& title) {
    cout << "\n============================================================\n"
         << "  " << title << "\n"
         << "============================================================\n";
}

void loadReadings() {
    readings.clear();
    ifstream in(DATA_FILE);
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Reading r;
        string hr, temp, oxygen, steps;
        if (!getline(ss, r.timestamp, ',')) continue;
        if (!getline(ss, hr, ',')) continue;
        if (!getline(ss, temp, ',')) continue;
        if (!getline(ss, oxygen, ',')) continue;
        if (!getline(ss, steps, ',')) continue;
        getline(ss, r.note);
        try {
            r.heartRate = stod(hr);
            r.temperature = stod(temp);
            r.oxygen = stoi(oxygen);
            r.steps = stoi(steps);
            readings.push_back(r);
        } catch (...) {
            // Skip malformed rows instead of terminating the application.
        }
    }
}

bool saveReadings() {
    ofstream out(DATA_FILE);
    if (!out) {
        cout << "ERROR: Unable to write " << DATA_FILE << ".\n";
        return false;
    }
    out << fixed << setprecision(1);
    for (const Reading& r : readings) {
        out << clean(r.timestamp) << ',' << r.heartRate << ','
            << r.temperature << ',' << r.oxygen << ',' << r.steps
            << ',' << clean(r.note) << '\n';
    }
    return true;
}

bool login() {
    heading("SECURE ADMIN LOGIN");
    for (int attempt = 1; attempt <= 3; ++attempt) {
        string username, password;
        cout << "Username: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);
        if (username == USERNAME && password == PASSWORD) {
            cout << "\nAccess granted. Welcome to the IoB dashboard.\n";
            return true;
        }
        cout << "Incorrect credentials. Attempts remaining: " << 3 - attempt << "\n";
    }
    cout << "Maximum attempts reached. Session locked.\n";
    return false;
}

string statusFor(const Reading& r) {
    // Demonstration thresholds only; not clinical reference ranges.
    if (r.heartRate < 50 || r.heartRate > 120 ||
        r.temperature < 35.0 || r.temperature > 38.0 ||
        r.oxygen < 94)
        return "REVIEW";
    return "WITHIN DEMO LIMITS";
}

void showReading(const Reading& r) {
    cout << fixed << setprecision(1)
         << "Recorded: " << r.timestamp << "\n"
         << "Heart rate: " << r.heartRate << " bpm\n"
         << "Temperature: " << r.temperature << " C\n"
         << "Oxygen saturation: " << r.oxygen << "%\n"
         << "Steps: " << r.steps << "\n"
         << "Demo status: " << statusFor(r) << "\n"
         << "Note: " << r.note << "\n";
}

void addManualReading() {
    heading("ENTER SIMULATED SENSOR READING");
    Reading r;
    r.timestamp = nowText();
    r.heartRate = readDouble("Heart rate (30-220 bpm): ", 30, 220);
    r.temperature = readDouble("Body temperature (30-45 C): ", 30, 45);
    r.oxygen = readInt("Oxygen saturation (50-100%): ", 50, 100);
    r.steps = readInt("Step count (0-100000): ", 0, 100000);
    cout << "Short note (optional): ";
    getline(cin, r.note);
    r.note = clean(r.note);
    readings.push_back(r);
    if (saveReadings()) {
        cout << "\nReading saved successfully.\n";
        showReading(r);
    }
}

void generateDemoReading() {
    heading("GENERATE SAMPLE SENSOR DATA");
    cout << "This creates fictional sample values for software demonstration only.\n";
    Reading r;
    r.timestamp = nowText();
    r.heartRate = 60 + (rand() % 41);
    r.temperature = 36.2 + (rand() % 15) / 10.0;
    r.oxygen = 95 + (rand() % 6);
    r.steps = rand() % 12001;
    r.note = "Simulated wearable sensor sample";
    readings.push_back(r);
    if (saveReadings()) {
        cout << "\nSample generated and stored.\n";
        showReading(r);
    }
}

void viewLatest() {
    heading("LATEST SENSOR READING");
    if (readings.empty()) {
        cout << "No readings available. Add a manual or simulated reading first.\n";
        return;
    }
    showReading(readings.back());
}

void viewHistory() {
    heading("READING HISTORY");
    if (readings.empty()) {
        cout << "No saved readings found.\n";
        return;
    }
    cout << left << setw(21) << "Timestamp" << setw(11) << "Heart"
         << setw(11) << "Temp C" << setw(10) << "SpO2"
         << setw(10) << "Steps" << "Demo status\n";
    cout << string(78, '-') << "\n";
    for (const Reading& r : readings) {
        cout << left << setw(21) << r.timestamp.substr(0, 19)
             << setw(11) << r.heartRate << setw(11) << r.temperature
             << setw(10) << (to_string(r.oxygen) + "%")
             << setw(10) << r.steps << statusFor(r) << "\n";
    }
    cout << "\nTotal records: " << readings.size() << "\n";
}

void dashboardSummary() {
    heading("DASHBOARD SUMMARY");
    if (readings.empty()) {
        cout << "No data yet. Generate a sample or enter a reading.\n";
        return;
    }
    const Reading& r = readings.back();
    cout << "Total saved readings : " << readings.size() << "\n"
         << "Last updated         : " << r.timestamp << "\n"
         << "Latest demo status   : " << statusFor(r) << "\n"
         << "Latest heart rate    : " << r.heartRate << " bpm\n"
         << "Latest oxygen level  : " << r.oxygen << "%\n";
    int reviewCount = 0;
    for (const Reading& item : readings)
        if (statusFor(item) == "REVIEW") ++reviewCount;
    cout << "Records flagged for review by demo rules: " << reviewCount << "\n";
}

void exportReport() {
    heading("EXPORT SUMMARY REPORT");
    ofstream out("iob_summary_report.txt");
    if (!out) {
        cout << "Could not create report file.\n";
        return;
    }
    out << "INTERNET OF BODIES - DEMONSTRATION REPORT\n"
        << "Generated: " << nowText() << "\n"
        << "Total readings: " << readings.size() << "\n\n";
    for (size_t i = 0; i < readings.size(); ++i) {
        out << "Reading " << i + 1 << "\n";
        out << "Timestamp: " << readings[i].timestamp << "\n";
        out << "Heart rate: " << readings[i].heartRate << " bpm\n";
        out << "Temperature: " << readings[i].temperature << " C\n";
        out << "Oxygen saturation: " << readings[i].oxygen << "%\n";
        out << "Steps: " << readings[i].steps << "\n";
        out << "Demo status: " << statusFor(readings[i]) << "\n\n";
    }
    out << "DISCLAIMER: Simulated/entered values are not medical advice or diagnosis.\n";
    cout << "Report exported to iob_summary_report.txt\n";
}

void privacyAndSecurity() {
    heading("PRIVACY AND SECURITY INFORMATION");
    cout << "1. Collect only the data required for a clear purpose.\n"
         << "2. Obtain informed user consent before collecting real data.\n"
         << "3. Use strong authentication and role-based access.\n"
         << "4. Encrypt data in transit and at rest in a real deployment.\n"
         << "5. Limit retention and provide a way to delete personal records.\n"
         << "6. Keep software and connected devices updated.\n"
         << "7. Never treat this demo's thresholds as clinical guidance.\n";
}

void mainMenu() {
    int choice;
    do {
        heading("INTERNET OF BODIES - ADMIN DASHBOARD");
        cout << "1. Dashboard summary\n"
             << "2. Generate simulated wearable reading\n"
             << "3. Enter reading manually\n"
             << "4. View latest reading\n"
             << "5. View reading history\n"
             << "6. Export text report\n"
             << "7. Privacy and security guide\n"
             << "8. Logout\n"
             << "0. Exit application\n";
        choice = readInt("Select option: ", 0, 8);
        switch (choice) {
            case 1: dashboardSummary(); pauseScreen(); break;
            case 2: generateDemoReading(); pauseScreen(); break;
            case 3: addManualReading(); pauseScreen(); break;
            case 4: viewLatest(); pauseScreen(); break;
            case 5: viewHistory(); pauseScreen(); break;
            case 6: exportReport(); pauseScreen(); break;
            case 7: privacyAndSecurity(); pauseScreen(); break;
            case 8: cout << "Logged out successfully.\n"; return;
            case 0: cout << "Application closed. Goodbye!\n"; return;
        }
    } while (true);
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    loadReadings();
    heading("INTERNET OF BODIES (IoB) MONITOR");
    cout << "C++17 educational simulation | Local file storage\n"
         << "Default username: admin\n"
         << "Default password: IoB@2026\n"
         << "\nIMPORTANT: All readings are simulated or manually entered.\n"
         << "This application is not a medical device and cannot diagnose.\n";
    if (login()) mainMenu();
    return 0;
}
