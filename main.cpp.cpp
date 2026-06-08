#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
#include <limits>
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
    if (email.empty() || email.front() == '@' || email.front() == '.' || email.back() == '.') return false;
    size_t atPos = email.find('@');
    if (atPos == string::npos) return false;
    size_t dotPos = email.find('.', atPos);
    return (dotPos != string::npos && dotPos > atPos + 1 && dotPos < email.length() - 1);
}

bool isValidPhone(const string& phone) {
    if (phone.length() != 13) return false;
    if (phone.substr(0, 4) != "+250") return false;
    for (size_t i = 4; i < phone.length(); i++) {
        if (!isdigit((unsigned char)phone[i])) return false;
    }
    return true;
}

bool isValidPlate(const string& plate) {
    if (plate.length() != 7) return false;
    for (int i = 0; i < 3; i++) if (!isupper((unsigned char)plate[i])) return false;
    for (int i = 3; i < 6; i++) if (!isdigit((unsigned char)plate[i])) return false;
    if (!isupper((unsigned char)plate[6])) return false;
    return true;
}

void addVehicleRecord() {
    string plate, type, name, email, phone, yearStr;
    int year = 0;

    cout << "\n=========================================\n";
    cout << "        ADD NEW VEHICLE RECORD           \n";
    cout << "=========================================\n";

    do {
        cout << "Enter Plate Number (e.g., RAA123A): ";
        cin >> plate;
        if (!isValidPlate(plate))
            cout << ">> Invalid format! Ensure it matches e.g., RAA123A.\n";
    } while (!isValidPlate(plate));

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Vehicle Type (e.g., Sedan, SUV): ";
    getline(cin, type);

    while (true) {
        cout << "Enter Manufacturing Year (1900-2025): ";
        getline(cin, yearStr);
        stringstream ss(yearStr);
        ss >> year;
        if (!ss.fail() && year >= 1900 && year <= 2025) break;
        cout << ">> Invalid year! Enter a number between 1900 and 2025.\n";
    }

    cout << "Enter Owner Name: ";
    getline(cin, name);

    do {
        cout << "Enter Owner Email: ";
        cin >> email;
        if (!isValidEmail(email))
            cout << ">> Invalid email! Must contain '@' and '.' properly.\n";
    } while (!isValidEmail(email));

    do {
        cout << "Enter Owner Phone (e.g., +250788123456): ";
        cin >> phone;
        if (!isValidPhone(phone))
            cout << ">> Invalid phone number! Must start with +250 and be 13 chars.\n";
    } while (!isValidPhone(phone));

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    VehicleOwner owner(name, email, phone);
    Vehicle vehicle(plate, type, year, owner);

    ofstream outFile("records.txt", ios::app);
    if (outFile.is_open()) {
        outFile << vehicle.toCSV() << "\n";
        outFile.close();
        cout << "\n>> Record saved successfully to 'records.txt'!\n";
    } else {
        cout << ">> Error: Could not open file to save record.\n";
    }
}

void displayAllRecords() {
    ifstream inFile("records.txt");
    if (!inFile.is_open()) {
        cout << "\n>> No records found. Try adding a record first.\n";
        return;
    }

    string line;
    bool hasData = false;

    cout << "\n" << setfill('=') << setw(105) << "" << "\n" << setfill(' ');
    cout << left
         << setw(12) << "Plate No"
         << setw(15) << "Vehicle Type"
         << setw(8)  << "Year"
         << setw(20) << "Owner Name"
         << setw(25) << "Email"
         << setw(15) << "Phone" << "\n";
    cout << setfill('=') << setw(105) << "" << "\n" << setfill(' ');

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        hasData = true;

        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        cout << left
             << setw(12) << plate
             << setw(15) << type
             << setw(8)  << yearStr
             << setw(20) << name
             << setw(25) << email
             << setw(15) << phone << "\n";
    }

    cout << setfill('-') << setw(105) << "" << "\n" << setfill(' ');

    if (!hasData)
        cout << ">> No records to display.\n";

    inFile.close();
}

void searchVehicle() {
    string searchPlate;
    cout << "\nEnter Plate Number to search (e.g., RAA123A): ";
    cin >> searchPlate;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream inFile("records.txt");
    if (!inFile.is_open()) {
        cout << ">> No records available to search.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(inFile, line)) {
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
            cout << "\n=========================================\n";
            cout << "             RECORD FOUND                \n";
            cout << "=========================================\n";
            cout << "Plate Number  : " << plate << "\n";
            cout << "Vehicle Type  : " << type << "\n";
            cout << "Year          : " << yearStr << "\n";
            cout << "Owner Name    : " << name << "\n";
            cout << "Owner Email   : " << email << "\n";
            cout << "Owner Phone   : " << phone << "\n";
            cout << "=========================================\n";
            break;
        }
    }

    if (!found)
        cout << "\n>> Vehicle with plate number '" << searchPlate << "' does not exist in the system.\n";

    inFile.close();
}

int main() {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "   VEHICLE REGISTRATION & OWNER SYSTEM   \n";
        cout << "=========================================\n";
        cout << "1. Add New Vehicle Record\n";
        cout << "2. Display All Records (Table Format)\n";
        cout << "3. Search Vehicle by Plate Number\n";
        cout << "4. Exit\n";
        cout << "-----------------------------------------\n";
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: addVehicleRecord(); break;
            case 2: displayAllRecords(); break;
            case 3: searchVehicle(); break;
            case 4: cout << "\n>> Exiting the system. Thank you!\n"; break;
            default: cout << "\n>> Invalid choice! Please enter a number from 1 to 4.\n";
        }
    } while (choice != 4);

    return 0;
}
