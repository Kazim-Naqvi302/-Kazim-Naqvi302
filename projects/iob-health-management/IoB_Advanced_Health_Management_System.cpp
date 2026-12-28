#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <map>

using namespace std;

/*
  INTERNET OF BODIES (IoB) - ADVANCED HEALTH MANAGEMENT SYSTEM
  AICT educational project | C++17 | Local file-based storage
  IMPORTANT: This is a classroom simulation. It does not connect to real
  medical sensors, cloud services, or AI models and is not a medical device.
  Do not enter real or sensitive patient information.
*/

namespace Config {
    const string USERS = "iob_users.txt";
    const string RECORDS = "iob_health_records.txt";
    const string DEVICES = "iob_devices.txt";
    const string LOGS = "iob_activity_log.txt";
    const string ADMIN_USER = "admin";
    const string ADMIN_PASS = "admin123";
}

struct User {
    string username, password, fullName, age, gender, phone, email, status;
};
struct Reading {
    long long id = 0;
    string username, dateTime, notes;
    double heartRate = 0, glucose = 0, spo2 = 0, temperature = 0;
    int systolic = 0, diastolic = 0, steps = 0;
};
struct Device {
    long long id = 0;
    string username, name, category, model, status, registeredAt;
};

string clean(string s) {
    for (char &c : s) if (c == '|') c = '/';
    return s;
}
string nowText() {
    time_t t = time(nullptr);
    tm *p = localtime(&t);
    char b[40]{};
    if (!p) return "Unknown";
    strftime(b, sizeof(b), "%Y-%m-%d %H:%M:%S", p);
    return b;
}
void divider(char c='=', int n=78) { for (int i=0;i<n;i++) cout<<c; cout<<'\n'; }
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    string dummy; getline(cin, dummy);
}
string askLine(const string& prompt) {
    cout << prompt;
    string s; getline(cin, s);
    return clean(s);
}
int askInt(const string& prompt, int low, int high) {
    while (true) {
        cout << prompt;
        int x;
        if (cin >> x && x >= low && x <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
double askDouble(const string& prompt, double low, double high) {
    while (true) {
        cout << prompt;
        double x;
        if (cin >> x && x >= low && x <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Invalid input. Enter a value from " << low << " to " << high << ".\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
void logAction(const string& actor, const string& action) {
    ofstream f(Config::LOGS, ios::app);
    if (f) f << nowText() << '|' << clean(actor) << '|' << clean(action) << '\n';
}

vector<User> loadUsers() {
    vector<User> out; ifstream f(Config::USERS); string row;
    while (getline(f,row)) {
        stringstream s(row); User u;
        getline(s,u.username,'|'); getline(s,u.password,'|'); getline(s,u.fullName,'|');
        getline(s,u.age,'|'); getline(s,u.gender,'|'); getline(s,u.phone,'|');
        getline(s,u.email,'|'); getline(s,u.status);
        if (!u.username.empty()) out.push_back(u);
    }
    return out;
}
vector<Reading> loadReadings() {
    vector<Reading> out; ifstream f(Config::RECORDS); string row;
    while (getline(f,row)) {
        stringstream s(row); Reading r; string a,b,c,d,e,g,h,id;
        getline(s,id,'|'); getline(s,r.username,'|'); getline(s,r.dateTime,'|');
        getline(s,a,'|'); getline(s,b,'|'); getline(s,c,'|'); getline(s,d,'|');
        getline(s,e,'|'); getline(s,g,'|'); getline(s,h,'|'); getline(s,r.notes);
        try {
            r.id=stoll(id); r.heartRate=stod(a); r.glucose=stod(b); r.spo2=stod(c);
            r.temperature=stod(d); r.systolic=stoi(e); r.diastolic=stoi(g); r.steps=stoi(h);
            out.push_back(r);
        } catch (...) { /* Ignore damaged/incomplete rows safely. */ }
    }
    return out;
}
vector<Device> loadDevices() {
    vector<Device> out; ifstream f(Config::DEVICES); string row;
    while (getline(f,row)) {
        stringstream s(row); Device d; string id;
        getline(s,id,'|'); getline(s,d.username,'|'); getline(s,d.name,'|');
        getline(s,d.category,'|'); getline(s,d.model,'|'); getline(s,d.status,'|'); getline(s,d.registeredAt);
        try { d.id=stoll(id); if (!d.username.empty()) out.push_back(d); } catch (...) {}
    }
    return out;
}
long long nextId(const string& file) {
    long long largest=0; ifstream f(file); string row;
    while (getline(f,row)) { string id=row.substr(0,row.find('|')); try { largest=max(largest,stoll(id)); } catch (...) {} }
    return largest+1;
}
bool saveUser(const User& u) {
    ofstream f(Config::USERS,ios::app); if(!f) return false;
    f<<u.username<<'|'<<u.password<<'|'<<u.fullName<<'|'<<u.age<<'|'<<u.gender<<'|'<<u.phone<<'|'<<u.email<<'|'<<u.status<<'\n';
    return static_cast<bool>(f);
}
bool saveReading(const Reading& r) {
    ofstream f(Config::RECORDS,ios::app); if(!f) return false;
    f<<r.id<<'|'<<r.username<<'|'<<r.dateTime<<'|'<<r.heartRate<<'|'<<r.glucose<<'|'<<r.spo2<<'|'<<r.temperature<<'|'<<r.systolic<<'|'<<r.diastolic<<'|'<<r.steps<<'|'<<r.notes<<'\n';
    return static_cast<bool>(f);
}
bool saveDevice(const Device& d) {
    ofstream f(Config::DEVICES,ios::app); if(!f) return false;
    f<<d.id<<'|'<<d.username<<'|'<<d.name<<'|'<<d.category<<'|'<<d.model<<'|'<<d.status<<'|'<<d.registeredAt<<'\n';
    return static_cast<bool>(f);
}
bool usernameExists(const string& name) {
    for (const auto& u:loadUsers()) if(u.username==name) return true;
    return false;
}
User* findUser(vector<User>& users,const string& name) {
    for(auto& u:users) if(u.username==name) return &u;
    return nullptr;
}
bool rewriteUsers(const vector<User>& users) {
    ofstream f(Config::USERS,ios::trunc); if(!f) return false;
    for(const auto&u:users) f<<u.username<<'|'<<u.password<<'|'<<u.fullName<<'|'<<u.age<<'|'<<u.gender<<'|'<<u.phone<<'|'<<u.email<<'|'<<u.status<<'\n';
    return static_cast<bool>(f);
}
bool rewriteDevices(const vector<Device>& devices) {
    ofstream f(Config::DEVICES,ios::trunc); if(!f) return false;
    for(const auto&d:devices) f<<d.id<<'|'<<d.username<<'|'<<d.name<<'|'<<d.category<<'|'<<d.model<<'|'<<d.status<<'|'<<d.registeredAt<<'\n';
    return static_cast<bool>(f);
}

void banner() {
    divider('=');
    cout << "                 INTERNET OF BODIES (IoB)\n"
         << "           ADVANCED SMART HEALTH MANAGEMENT SYSTEM\n";
    divider('=');
    cout << "AICT PROJECT | C++17 | LOCAL DATA STORAGE | EDUCATIONAL SIMULATION\n";
    divider('-');
}
void showAbout() {
    divider(); cout << "                 INTERNET OF BODIES - PROJECT OVERVIEW\n"; divider('-');
    cout << "DEFINITION\nIoB connects the human body with digital devices that collect and share\nhealth-related or biological information.\n\n"
         << "WORKING FLOW\nHuman body -> Sensors -> Wearable/implantable/ingestible device -> Bluetooth/Wi-Fi\n-> Phone or gateway -> Cloud/data processing -> AI or rule-based analysis\n-> User/health professional receives information or alerts.\n\n"
         << "MAIN COMPONENTS\n1. Biological sensors  2. Wearable devices  3. Implantable devices\n4. Ingestible devices  5. Connectivity  6. Cloud/data processing\n7. AI/data analysis    8. Mobile applications and dashboards\n\n"
         << "THREE TYPES\nWearable: smartwatch, fitness band, health patch.\nImplantable: pacemaker, insulin pump, medical implant.\nIngestible: smart pill or electronic monitoring capsule.\n\n"
         << "APPLICATIONS\nHealthcare, diabetes monitoring, heart monitoring, fitness, sports,\nrehabilitation, medical research and remote patient monitoring.\n\n"
         << "IoT vs IoB vs BCI\nIoT connects general smart devices; IoB connects body-related devices and\nbiological data; BCI translates brain signals into computer commands.\n";
    divider(); pauseScreen();
}
void showEvolutionFuture() {
    divider(); cout << "                 EVOLUTION AND FUTURE OF IoB\n"; divider('-');
    cout << "1. Traditional health checks and manual measurements.\n"
         << "2. Fitness bands and wearable activity trackers.\n"
         << "3. Connected medical devices and smart implants.\n"
         << "4. Remote monitoring through phones and networks.\n"
         << "5. AI-assisted pattern analysis and personalized insights.\n\n"
         << "FUTURE POSSIBILITIES\n- Better remote monitoring and connected medical implants.\n"
         << "- More personalized healthcare and rehabilitation.\n"
         << "- Improved sensors and predictive analytics for clinical review.\n"
         << "- More accessible digital health services.\n\n"
         << "PAKISTAN: Potential areas include diabetes care, cardiac monitoring,\nremote/rural healthcare and health awareness. Challenges include affordability,\nconnectivity, digital literacy, privacy and healthcare infrastructure.\n";
    divider(); pauseScreen();
}
void showBenefitsSecurity() {
    divider(); cout << "                 BENEFITS, RISKS AND SECURITY\n"; divider('-');
    cout << "ADVANTAGES\n- Continuous or frequent monitoring where device supports it.\n- Easier access to health information and remote monitoring.\n- Automatic data collection and personalized insights.\n- May help identify unusual readings earlier.\n\n"
         << "CHALLENGES\n- Privacy risks and unauthorized access.\n- Cyberattacks, data theft or manipulated readings.\n- Device cost, battery, maintenance and connectivity issues.\n- Sensor errors, technical failures and unequal access.\n\n"
         << "SECURITY MEASURES\n- Strong unique passwords and multi-factor authentication.\n- Encryption and secure device communication.\n- Software updates and access controls.\n- User consent, minimum data collection and secure backups.\n\n"
         << "AI NOTE: AI is optional in IoB. This program uses simple demonstration\nrules only; it does not run a trained AI model or provide medical diagnosis.\n";
    divider(); pauseScreen();
}

void registerUser() {
    divider(); cout << "                    NEW USER REGISTRATION\n"; divider('-');
    User u;
    do {
        u.username=askLine("Create username (no | character): ");
        if(u.username.empty()) cout<<"Username cannot be empty.\n";
        else if(usernameExists(u.username)) cout<<"Username already exists. Try another.\n";
    } while(u.username.empty()||usernameExists(u.username));
    do { u.password=askLine("Create password (minimum 6 characters): "); if(u.password.size()<6) cout<<"Use at least 6 characters.\n"; } while(u.password.size()<6);
    u.fullName=askLine("Full name: "); u.age=to_string(askInt("Age (1-120): ",1,120));
    u.gender=askLine("Gender (optional): "); u.phone=askLine("Phone (optional): "); u.email=askLine("Email (optional): "); u.status="Active";
    if(saveUser(u)) { logAction(u.username,"New account registered"); cout<<"\nAccount created successfully. You can now log in.\n"; }
    else cout<<"Could not save account. Check folder permissions.\n";
    pauseScreen();
}
bool loginUser(string& active) {
    divider(); cout<<"                         USER LOGIN\n"; divider('-');
    for (int attempt=1; attempt<=3; ++attempt) {
        string n=askLine("Username: "), p=askLine("Password: ");
        for(const auto&u:loadUsers()) if(u.username==n && u.password==p) {
            if(u.status!="Active") { cout<<"This account is disabled. Contact administrator.\n"; return false; }
            active=n; logAction(n,"User logged in"); cout<<"Login successful. Welcome, "<<u.fullName<<"!\n"; return true;
        }
        cout<<"Incorrect username or password. Attempts remaining: "<<(3-attempt)<<"\n";
        logAction(n,"Failed user login attempt");
    }
    cout<<"Login locked for this session after three failed attempts.\n";
    return false;
}
bool loginAdmin() {
    divider(); cout<<"                         ADMIN LOGIN\n"; divider('-');
    for (int attempt=1; attempt<=3; ++attempt) {
        string u=askLine("Admin username: "),p=askLine("Admin password: ");
        if(u==Config::ADMIN_USER && p==Config::ADMIN_PASS) { logAction("ADMIN","Administrator logged in"); cout<<"Admin login successful.\n"; return true; }
        cout<<"Invalid admin credentials. Attempts remaining: "<<(3-attempt)<<"\n";
        logAction("UNKNOWN","Failed admin login attempt");
    }
    cout<<"Administrator login locked for this session after three failed attempts.\n";
    return false;
}

void printReading(const Reading&r) {
    cout<<fixed<<setprecision(1)<<"Record ID: "<<r.id<<" | User: "<<r.username<<" | Date: "<<r.dateTime<<'\n'
        <<"Heart rate: "<<r.heartRate<<" bpm | Glucose: "<<r.glucose<<" mg/dL | SpO2: "<<r.spo2<<" %\n"
        <<"Temperature: "<<r.temperature<<" C | Blood pressure: "<<r.systolic<<"/"<<r.diastolic<<" mmHg\n"
        <<"Daily steps: "<<r.steps<<" | Notes: "<<r.notes<<'\n';
}
void analyzeReading(const Reading&r) {
    divider('-'); cout<<"         DEMONSTRATION HEALTH READING CHECK\n"; divider('-');
    cout<<"This is a simple classroom rule checker, not a diagnosis.\n";
    if(r.heartRate<60||r.heartRate>100) cout<<"[NOTICE] Heart rate is outside the demo adult resting range.\n"; else cout<<"[OK] Heart rate did not trigger the demo rule.\n";
    if(r.glucose<70||r.glucose>180) cout<<"[NOTICE] Glucose triggered the broad demo threshold; timing/context matter.\n"; else cout<<"[OK] Glucose did not trigger the demo rule.\n";
    if(r.spo2<95) cout<<"[NOTICE] SpO2 is below the demo threshold.\n"; else cout<<"[OK] SpO2 did not trigger the demo rule.\n";
    if(r.temperature<36.0||r.temperature>37.5) cout<<"[NOTICE] Temperature triggered the demo rule.\n"; else cout<<"[OK] Temperature did not trigger the demo rule.\n";
    if(r.systolic>=140||r.diastolic>=90) cout<<"[NOTICE] Blood pressure triggered the simplified demo rule.\n"; else cout<<"[INFO] Blood pressure did not trigger the simplified high-reading rule.\n";
    cout<<"If a person is concerned about a reading or symptoms, they should seek\nqualified medical advice. Do not make treatment decisions from this program.\n";
}
void addReading(const string& user) {
    divider(); cout<<"                  ADD NEW SIMULATED HEALTH RECORD\n"; divider('-');
    Reading r; r.id=nextId(Config::RECORDS); r.username=user; r.dateTime=nowText();
    r.heartRate=askDouble("Heart rate (30-220 bpm): ",30,220);
    r.glucose=askDouble("Blood glucose (20-600 mg/dL): ",20,600);
    r.spo2=askDouble("Oxygen saturation (50-100%): ",50,100);
    r.temperature=askDouble("Temperature (30-45 C): ",30,45);
    r.systolic=askInt("Systolic pressure (50-250): ",50,250);
    r.diastolic=askInt("Diastolic pressure (30-150): ",30,150);
    r.steps=askInt("Daily steps (0-100000): ",0,100000); r.notes=askLine("Notes (optional): ");
    if(saveReading(r)) { logAction(user,"Added health record ID "+to_string(r.id)); cout<<"\nRecord saved successfully.\n"; printReading(r); analyzeReading(r); }
    else cout<<"Unable to save record.\n";
    pauseScreen();
}
void myHistory(const string& user) {
    divider(); cout<<"                       MY HEALTH HISTORY\n"; divider('-');
    auto all=loadReadings(); int count=0;
    for(auto it=all.rbegin();it!=all.rend();++it) if(it->username==user) { divider('.'); printReading(*it); ++count; }
    cout<<"\nTotal records: "<<count<<'\n'; if(!count) cout<<"No records yet. Add your first simulated reading.\n";
    pauseScreen();
}
void latestReading(const string& user) {
    auto all=loadReadings();
    for(auto it=all.rbegin();it!=all.rend();++it) if(it->username==user) { divider(); cout<<"                  LATEST HEALTH SUMMARY\n"; printReading(*it); analyzeReading(*it); pauseScreen(); return; }
    cout<<"No health record found.\n"; pauseScreen();
}
void registerDevice(const string& user) {
    divider(); cout<<"                     REGISTER IoB DEVICE\n"; divider('-');
    Device d; d.id=nextId(Config::DEVICES); d.username=user; d.name=askLine("Device name: ");
    d.model=askLine("Model (optional): "); cout<<"1. Wearable\n2. Implantable\n3. Ingestible\n";
    int c=askInt("Select category: ",1,3); d.category=(c==1?"Wearable":c==2?"Implantable":"Ingestible");
    d.status="Active"; d.registeredAt=nowText();
    if(d.name.empty()) { cout<<"Device name cannot be empty.\n"; pauseScreen(); return; }
    if(saveDevice(d)) { logAction(user,"Registered device ID "+to_string(d.id)); cout<<"Device registered (simulated only).\n"; }
    else cout<<"Could not save device.\n";
    pauseScreen();
}
void listMyDevices(const string& user) {
    divider(); cout<<"                       MY REGISTERED DEVICES\n"; divider('-');
    int n=0; for(const auto&d:loadDevices()) if(d.username==user) {
        cout<<"ID: "<<d.id<<" | "<<d.name<<" | "<<d.category<<" | "<<d.model<<" | "<<d.status<<" | "<<d.registeredAt<<'\n'; ++n;
    }
    if(!n) cout<<"No devices registered.\n";
    cout<<"Note: Device registration is simulated; no physical device is connected.\n"; pauseScreen();
}
void changePassword(const string& user) {
    auto users=loadUsers(); User* u=findUser(users,user);
    if(!u) { cout<<"User not found.\n"; pauseScreen(); return; }
    string old=askLine("Current password: "); if(old!=u->password) { cout<<"Current password is incorrect.\n"; pauseScreen(); return; }
    string np=askLine("New password (minimum 6 characters): ");
    if(np.size()<6) { cout<<"Password too short. No change made.\n"; pauseScreen(); return; }
    u->password=np;
    if(rewriteUsers(users)) { cout<<"Password updated.\n"; logAction(user,"Changed password"); } else cout<<"Could not update password.\n";
    pauseScreen();
}
void editProfile(const string& user) {
    auto users=loadUsers(); User* u=findUser(users,user);
    if(!u) { cout<<"User not found.\n"; pauseScreen(); return; }
    cout<<"Current name: "<<u->fullName<<" | Age: "<<u->age<<" | Phone: "<<u->phone<<" | Email: "<<u->email<<'\n';
    string v=askLine("New full name (Enter to keep current): "); if(!v.empty()) u->fullName=v;
    v=askLine("New phone (Enter to keep current): "); if(!v.empty()) u->phone=v;
    v=askLine("New email (Enter to keep current): "); if(!v.empty()) u->email=v;
    if(rewriteUsers(users)) { cout<<"Profile updated.\n"; logAction(user,"Updated profile"); } else cout<<"Could not update profile.\n";
    pauseScreen();
}
void userDashboard(const string& user) {
    while(true) {
        divider(); cout<<"                   USER DASHBOARD | "<<user<<'\n'; divider('-');
        cout<<" 1. Add new health reading\n 2. View complete health history\n 3. View latest summary and alerts\n"
            <<" 4. Register IoB device\n 5. View my registered devices\n 6. Update my profile\n 7. Change password\n"
            <<" 8. Learn about IoB and its working\n 9. Applications, benefits and security\n10. Evolution and future of IoB\n 0. Logout\n";
        int c=askInt("Choose option: ",0,10);
        switch(c) {
            case 1:addReading(user);break; case 2:myHistory(user);break; case 3:latestReading(user);break;
            case 4:registerDevice(user);break; case 5:listMyDevices(user);break; case 6:editProfile(user);break;
            case 7:changePassword(user);break; case 8:showAbout();break; case 9:showBenefitsSecurity();break;
            case 10:showEvolutionFuture();break;
            case 0:logAction(user,"User logged out"); cout<<"You have logged out successfully.\n"; return;
        }
    }
}

void adminUsers() {
    divider(); cout<<"                    ADMIN - USER MANAGEMENT\n"; divider('-');
    auto users=loadUsers(); if(users.empty()) cout<<"No users registered.\n";
    for(const auto&u:users) cout<<"Username: "<<u.username<<" | Name: "<<u.fullName<<" | Age: "<<u.age<<" | Status: "<<u.status<<" | Email: "<<u.email<<'\n';
    cout<<"Total users: "<<users.size()<<'\n'; pauseScreen();
}
void adminToggleUser() {
    auto users=loadUsers(); string name=askLine("Enter username to enable/disable: "); User* u=findUser(users,name);
    if(!u) { cout<<"User not found.\n"; pauseScreen(); return; }
    u->status=(u->status=="Active"?"Disabled":"Active");
    if(rewriteUsers(users)) { cout<<"Account status changed to: "<<u->status<<'\n'; logAction("ADMIN","Changed status for "+name); }
    else cout<<"Could not update account.\n";
    pauseScreen();
}
void adminSearchRecords() {
    string name=askLine("Search records by username: "); auto all=loadReadings(); int n=0;
    divider(); cout<<"                    SEARCH RESULTS\n"; divider('-');
    for(const auto&r:all) if(r.username==name) { printReading(r); divider('.'); ++n; }
    cout<<"Matching records: "<<n<<'\n'; pauseScreen();
}
void adminAllRecords() {
    auto all=loadReadings(); divider(); cout<<"                    ALL HEALTH RECORDS\n"; divider('-');
    if(all.empty()) cout<<"No records available.\n";
    for(const auto&r:all) { printReading(r); divider('.'); }
    cout<<"Total records: "<<all.size()<<'\n'; pauseScreen();
}
void adminDevices() {
    auto all=loadDevices(); divider(); cout<<"                    ALL REGISTERED DEVICES\n"; divider('-');
    if(all.empty()) cout<<"No devices registered.\n";
    for(const auto&d:all) cout<<"ID: "<<d.id<<" | User: "<<d.username<<" | "<<d.name<<" | "<<d.category<<" | "<<d.model<<" | "<<d.status<<'\n';
    cout<<"Total devices: "<<all.size()<<'\n'; pauseScreen();
}
void adminDeviceStatus() {
    auto all=loadDevices(); long long id=askInt("Enter device ID: ",1,1000000000);
    bool found=false;
    for(auto&d:all) if(d.id==id) { found=true; d.status=(d.status=="Active"?"Inactive":"Active"); cout<<"Device status changed to "<<d.status<<".\n"; logAction("ADMIN","Changed device status ID "+to_string(id)); break; }
    if(!found) cout<<"Device ID not found.\n";
    else if(!rewriteDevices(all)) cout<<"Could not save device status.\n";
    pauseScreen();
}
void adminStatistics() {
    auto u=loadUsers(); auto r=loadReadings(); auto d=loadDevices();
    map<string,int> byUser;
    for(const auto&x:r) byUser[x.username]++;
    divider(); cout<<"                    SYSTEM ANALYTICS REPORT\n"; divider('-');
    cout<<"Registered users : "<<u.size()<<'\n'<<"Health records   : "<<r.size()<<'\n'<<"IoB devices      : "<<d.size()<<'\n';
    cout<<"\nRecords per user\n"; for(const auto&x:byUser) cout<<"- "<<x.first<<": "<<x.second<<" record(s)\n";
    if(!r.empty()) {
        double total=0; for(const auto&x:r) total+=x.heartRate;
        cout<<fixed<<setprecision(1)<<"\nAverage recorded heart rate (all demo records): "<<total/static_cast<double>(r.size())<<" bpm\n";
    }
    cout<<"\nThese statistics describe manually entered demo data only.\n"; pauseScreen();
}
string csvCell(const string& value) {
    string escaped="\"";
    for (char ch : value) {
        if (ch=='\"') escaped += "\"\"";
        else escaped += ch;
    }
    escaped += "\"";
    return escaped;
}
void exportCsv() {
    auto records=loadReadings(); ofstream f("iob_health_report.csv");
    if(!f) { cout<<"Could not create CSV report.\n"; pauseScreen(); return; }
    f<<"RecordID,Username,DateTime,HeartRate,Glucose,SpO2,Temperature,Systolic,Diastolic,Steps,Notes\n";
    for(const auto&r:records) {
        f<<r.id<<','<<csvCell(r.username)<<','<<csvCell(r.dateTime)<<','<<r.heartRate<<','<<r.glucose<<','<<r.spo2<<','
         <<r.temperature<<','<<r.systolic<<','<<r.diastolic<<','<<r.steps<<','<<csvCell(r.notes)<<'\n';
    }
    if (!f) { cout<<"An error occurred while writing the CSV report.\n"; pauseScreen(); return; }
    cout<<"CSV report exported to iob_health_report.csv ("<<records.size()<<" records).\n";
    logAction("ADMIN","Exported CSV report"); pauseScreen();
}
void viewLogs() {
    ifstream f(Config::LOGS); string row; divider(); cout<<"                    SYSTEM ACTIVITY LOG\n"; divider('-');
    if(!f) cout<<"No activity has been recorded.\n";
    while(getline(f,row)) cout<<row<<'\n';
    pauseScreen();
}
void backupData() {
    const vector<pair<string,string>> files={{Config::USERS,"backup_iob_users.txt"},{Config::RECORDS,"backup_iob_health_records.txt"},{Config::DEVICES,"backup_iob_devices.txt"},{Config::LOGS,"backup_iob_activity_log.txt"}};
    bool allOk=true;
    for(const auto&p:files) {
        ifstream in(p.first,ios::binary);
        if(!in) { cout<<"Skipped (not found): "<<p.first<<'\n'; continue; }
        ofstream out(p.second,ios::binary);
        if(!out) { cout<<"Failed: "<<p.second<<'\n'; allOk=false; continue; }
        out<<in.rdbuf(); if(!out) allOk=false;
        cout<<"Backup created: "<<p.second<<'\n';
    }
    cout<<(allOk?"Backup operation completed.\n":"Some backup files could not be created.\n");
    logAction("ADMIN","Created local data backup"); pauseScreen();
}
void adminDashboard() {
    while(true) {
        divider(); cout<<"                  ADMINISTRATOR CONTROL PANEL\n"; divider('-');
        cout<<" 1. View all registered users\n 2. Enable/disable user account\n 3. View all health records\n"
            <<" 4. Search health records by username\n 5. View all registered IoB devices\n 6. Enable/disable device\n"
            <<" 7. System analytics and statistics\n 8. Export health records to CSV\n 9. View activity/audit log\n"
            <<"10. Create local data backup\n11. Project information and references\n 0. Admin logout\n";
        int c=askInt("Choose option: ",0,11);
        switch(c) {
            case 1:adminUsers();break; case 2:adminToggleUser();break; case 3:adminAllRecords();break;
            case 4:adminSearchRecords();break; case 5:adminDevices();break; case 6:adminDeviceStatus();break;
            case 7:adminStatistics();break; case 8:exportCsv();break; case 9:viewLogs();break; case 10:backupData();break;
            case 11:showAbout();showBenefitsSecurity();showEvolutionFuture();break;
            case 0:logAction("ADMIN","Administrator logged out"); cout<<"Admin logged out successfully.\n"; return;
        }
    }
}
void references() {
    divider(); cout<<"                    PROJECT REFERENCES\n"; divider('-');
    cout<<"1. RAND - The Internet of Bodies: Opportunities, Risks, and Governance\n   https://www.rand.org/pubs/research_reports/RR3226.html\n\n"
        <<"2. OECD - Digital Health\n   https://www.oecd.org/en/topics/policy-issues/digital-health.html\n\n"
        <<"3. World Health Organization - Digital Health\n   https://www.who.int/health-topics/digital-health\n\n"
        <<"4. U.S. FDA - Digital Health Center of Excellence\n   https://www.fda.gov/medical-devices/digital-health-center-excellence\n\n"
        <<"5. IEEE - Internet of Bodies research\n   https://ieeexplore.ieee.org/\n";
    divider(); pauseScreen();
}
void mainMenu() {
    while(true) {
        banner();
        cout<<" 1. New user registration\n 2. User login\n 3. Administrator login\n"
            <<" 4. What is IoB? Components, types and working\n 5. Evolution and future of IoB\n"
            <<" 6. Benefits, challenges and security\n 7. Project references\n 0. Exit system\n";
        int c=askInt("Select option: ",0,7);
        if(c==1) registerUser();
        else if(c==2) { string active; if(loginUser(active)) userDashboard(active); else pauseScreen(); }
        else if(c==3) { if(loginAdmin()) adminDashboard(); else pauseScreen(); }
        else if(c==4) showAbout(); else if(c==5) showEvolutionFuture(); else if(c==6) showBenefitsSecurity();
        else if(c==7) references();
        else { logAction("SYSTEM","Application closed"); cout<<"\nThank you for using the IoB Advanced Health Management System.\n"; break; }
    }
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    mainMenu();
    return 0;
}