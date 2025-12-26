#include <iostream>
#include <iomanip>
#include <fstream>
#include <ctime>
#include <string>
#include <limits>
using namespace std;

// -------- Pause Screen --------
void waitForUser() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// -------- Base Class --------
class Vehicle {
protected:
    string type;
    double ratePerKm;
public:
    Vehicle(string t, double r) {
        type = t;
        ratePerKm = r;
    }
    virtual double calculateToll(double distance) = 0;
    string getType() { return type; }
    double getRate() { return ratePerKm; }
};

// -------- Derived Classes --------
class Car : public Vehicle {
public:
    Car() : Vehicle("Car", 2.5) {}
    double calculateToll(double distance) override { return distance * ratePerKm; }
};
class Bike : public Vehicle {
public:
    Bike() : Vehicle("Bike", 1.2) {}
    double calculateToll(double distance) override { return distance * ratePerKm; }
};
class Bus : public Vehicle {
public:
    Bus() : Vehicle("Bus", 4.0) {}
    double calculateToll(double distance) override { return distance * ratePerKm; }
};
class Truck : public Vehicle {
public:
    Truck() : Vehicle("Truck", 6.5) {}
    double calculateToll(double distance) override { return distance * ratePerKm; }
};

// -------- Receipt Class --------
class Receipt {
public:
    static long long receiptID;
    static string getDateTime() {
        time_t now = time(nullptr);
        tm *lt = localtime(&now);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", lt);
        return buffer;
    }
    static long long generateID() {
        return ++receiptID;
    }
};
long long Receipt::receiptID = 1000;

// -------- File Manager --------
class FileManager {
public:
    static void saveTransaction(string vehicle, double distance, double rate,
                                double amount, long long receiptID, string datetime) {
        ofstream file("transactions.csv", ios::app);
        file << receiptID << "," << datetime << "," << vehicle << ","
             << distance << "," << rate << "," << amount << "\n";
        file.close();
    }
};

// -------- TollBooth --------
class TollBooth {
    double totalRevenue = 0;
    int totalVehicles = 0;

public:
    void processVehicle(Vehicle *v) {
        double distance;

        // Valid numeric input for distance
        while (true) {
            cout << "Enter distance travelled (in km): ";
            cin >> distance;
            if (cin.fail() || distance <= 0) {
                cout << "Invalid input — enter a positive number only.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else break;
        }

        // Validate y/n input
        string gov;
        bool isExempt = false;
        while (true) {
            cout << "Is this a government exempt vehicle? (y/n): ";
            cin >> gov;
            if (gov == "y" || gov == "Y" || gov == "yes" || gov == "YES") {
                isExempt = true;
                break;
            } else if (gov == "n" || gov == "N" || gov == "no" || gov == "NO") {
                isExempt = false;
                break;
            } else {
                cout << "Invalid input — only y or n allowed.\n";
            }
        }

        double amount = isExempt ? 0.0 : v->calculateToll(distance);
        long long receipt = Receipt::generateID();
        string datetime = Receipt::getDateTime();

        totalRevenue += amount;
        totalVehicles++;

        FileManager::saveTransaction(v->getType(), distance, v->getRate(), amount, receipt, datetime);

        cout << "\n----------- TOLL RECEIPT -----------\n";
        cout << "Receipt ID      : " << receipt << endl;
        cout << "Date & Time     : " << datetime << endl;
        cout << "Vehicle Type    : " << v->getType() << endl;
        cout << "Distance (km)   : " << distance << endl;
        cout << "Rate per km     : ₹" << v->getRate() << endl;
        cout << "Gov. Exemption  : " << (isExempt ? "YES" : "NO") << endl;
        cout << "Total Toll Fee  : ₹" << fixed << setprecision(2) << amount << endl;
        cout << "-------------------------------------\n";

        waitForUser();
    }

    void showReport() {
        cout << "\n=========== DAILY REPORT ===========" << endl;
        cout << "Total Vehicles Passed : " << totalVehicles << endl;
        cout << "Total Toll Collection : ₹" << fixed << setprecision(2) << totalRevenue << endl;
        cout << "Transactions stored in transactions.csv" << endl;
        cout << "====================================\n";
        waitForUser();
    }
};

// -------- Main Function --------
int main() {
    TollBooth tb;
    int choice;

    Car car;
    Bike bike;
    Bus bus;
    Truck truck;

    while (true) {
        cout << "\n=========== TOLL GATE SYSTEM ===========" << endl;
        cout << "1. Car\n2. Bike\n3. Bus\n4. Truck\n5. View Report\n6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: tb.processVehicle(&car); break;
            case 2: tb.processVehicle(&bike); break;
            case 3: tb.processVehicle(&bus); break;
            case 4: tb.processVehicle(&truck); break;
            case 5: tb.showReport(); break;
            case 6: cout << "Exiting system...\n"; return 0;
            default: cout << "Invalid choice — try again.\n";
        }
    }
}