#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>

using namespace std;

class User {
private:
    string name;
    string email;
    string phone;

public:
    User() : name(""), email(""), phone("") {}

    User(string n, string e, string p) : name(n), email(e), phone(p) {}

    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }

    // Setters
    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    void setPhone(string p) { phone = p; }
};

class VehicleOwner : public User {
public:
    VehicleOwner() : User() {}

    VehicleOwner(string n, string e, string p) : User(n, e, p) {}
};

class Vehicle {
private:
    string plateNumber;
    string vehicleType;
    int year;
    VehicleOwner owner; 

public:
    Vehicle() : plateNumber(""), vehicleType(""), year(0), owner() {}

    Vehicle(string plate, string type, int y, VehicleOwner o) 
        : plateNumber(plate), vehicleType(type), year(y), owner(o) {}

    string getPlateNumber() const { return plateNumber; }
    string getVehicleType() const { return vehicleType; }
    int getYear() const { return year; }
    VehicleOwner getOwner() const { return owner; }

    string toCSV() const {
        return plateNumber + "," + vehicleType + "," + to_string(year) + "," +
               owner.getName() + "," + owner.getEmail() + "," + owner.getPhone();
    }
};

bool isValidEmail(const string& email) {
    if (email.empty()) return false;
    size_t atPos = email.find('@');
    size_t dotPos = email.find('.', atPos); 

    if (atPos == string::npos || dotPos == string::npos) return false;
    
    if (email.front() == '@' || email.front() == '.' || 
        email.back() == '@' || email.back() == '.') {
        return false;
    }
    return true;
}

bool isValidPhone(const string& phone) {
    if (phone.length() != 13) return false;
    if (phone.substr(0, 4) != "+250") return false;
    
    for (size_t i = 4; i < phone.length(); i++) {
        if (!isdigit(phone[i])) return false;
    }
    return true;
}

bool isValidPlate(const string& plate) {
    if (plate.length() != 7) return false;
    
    for (int i = 0; i < 3; i++) {
        if (!isalpha(plate[i])) return false;
    }
    for (int i = 3; i < 6; i++) {
        if (!isdigit(plate[i])) return false;
    }
    if (!isalpha(plate[6])) return false;

    return true;
}
string toUpperCase(string str) {
    for (char &c : str) c = toupper(c);
    return str;
}

void addVehicleRecord() {
    string plate, type, name, email, phone;
    string yearStr;
    int year;

    cout << "\n--- Register New Vehicle & Owner ---\n";

    while (true) {
        cout << "Enter Plate Number (e.g., RAA123A): ";
        cin >> plate;
        plate = toUpperCase(plate);
        if (isValidPlate(plate)) break;
        cout << ">> Invalid Plate Number format! Try again.\n";
    }

    cin.ignore();
    cout << "Enter Vehicle Type (e.g., Sedan, SUV): ";
    getline(cin, type);

    while (true) {
        cout << "Enter Manufacture Year: ";
        getline(cin, yearStr);
        try {
            year = stoi(yearStr);
            if (year > 1900 && year <= 2026) break; 
            cout << ">> Please enter a realistic year.\n";
        } catch (...) {
            cout << ">> Invalid numeric input. Try again.\n";
        }
    }

    cout << "Enter Owner Full Name: ";
    getline(cin, name);

    while (true) {
        cout << "Enter Owner Email: ";
        cin >> email;
        if (isValidEmail(email)) break;
        cout << ">> Invalid Email format! Must contain '@' and '.' and be structured correctly.\n";
    }

    while (true) {
        cout << "Enter Owner Phone (+250...): ";
        cin >> phone;
        if (isValidPhone(phone)) break;
        cout << ">> Invalid Phone! Must start with +250 and contain 13 characters in total.\n";
    }

    VehicleOwner owner(name, email, phone);
    Vehicle vehicle(plate, type, year, owner);

    ofstream file("records.txt", ios::app);
    if (file.is_open()) {
        file << vehicle.toCSV() << "\n";
        file.close();
        cout << "\n[Success] Record saved successfully to records.txt!\n";
    } else {
        cout << "\n[Error] Could not open records.txt to save data.\n";
    }
}

void displayAllRecords() {
    ifstream file("records.txt");
    if (!file.is_open()) {
        cout << "\n[Info] No records found. The file records.txt does not exist yet.\n";
        return;
    }

    cout << "\n" << string(115, '=') << "\n";
    cout << left << setw(15) << "Plate No" 
         << setw(15) << "Vehicle Type" 
         << setw(10) << "Year" 
         << setw(25) << "Owner Name" 
         << setw(30) << "Email" 
         << setw(15) << "Phone" << "\n";
    cout << string(115, '=') << "\n";

    string line;
    int count = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        int year = 0;
        stringstream yearStream(yearStr);
        yearStream >> year;

        cout << left << setw(15) << plate 
             << setw(15) << type 
             << setw(10) << year 
             << setw(25) << name 
             << setw(30) << email 
             << setw(15) << phone << "\n";
        count++;
    }
    
    cout << string(115, '=') << "\n";
    cout << "Total Records Registered: " << count << "\n\n";
    file.close();
}

void searchVehicleRecord() {
    ifstream file("records.txt");
    if (!file.is_open()) {
        cout << "\n[Error] No records available to search. file records.txt missing.\n";
        return;
    }

    string searchPlate;
    cout << "\nEnter Plate Number to search (e.g., RAA123A): ";
    cin >> searchPlate;
    searchPlate = toUpperCase(searchPlate);

    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        if (plate == searchPlate) {
            found = true;
            cout << "\n================ RECORD FOUND ================\n";
            cout << " VEHICLE DETAILS:\n";
            cout << "   Plate Number : " << plate << "\n";
            cout << "   Vehicle Type : " << type << "\n";
            cout << "   Mfg Year     : " << yearStr << "\n";
            cout << " OWNER DETAILS:\n";
            cout << "   Full Name    : " << name << "\n";
            cout << "   Email Address: " << email << "\n";
            cout << "   Phone Number : " << phone << "\n";
            cout << "==============================================\n";
            break;
        }
    }

    if (!found) {
        cout << "\n[Result] Clear Message: Vehicle with Plate Number '" << searchPlate << "' does not exist in the system.\n";
    }

    file.close();
}

int main() {
    int choice;

    while (true) {
        cout << "==================================================\n";
        cout << "  VEHICLE REGISTRATION & OWNER MANAGEMENT SYSTEM  \n";
        cout << "==================================================\n";
        cout << "1. Register New Vehicle & Owner\n";
        cout << "2. Display All Stored Records (Table)\n";
        cout << "3. Search Vehicle by Plate Number\n";
        cout << "4. Exit System\n";
        cout << "--------------------------------------------------\n";
        cout << "Enter your selection (1-4): ";
        
        if (!(cin >> choice)) {
            cout << ">> Invalid choice execution. Please select a valid option number.\n\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addVehicleRecord();
                break;
            case 2:
                displayAllRecords();
                break;
            case 3:
                searchVehicleRecord();
                break;
            case 4:
                cout << "\nThank you for using the Transport Authority Management System. Goodbye!\n";
                return 0;
            default:
                cout << ">> Choice out of range! Please pick an option between 1 and 4.\n\n";
        }
    }
    return 0;
}