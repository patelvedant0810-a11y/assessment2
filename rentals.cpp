#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

class Bike {
private:
    int code;
    std::string name;
    double rate;
    double deposit;
    bool available;

public:
    Bike(int c, const std::string& n, double r, double d, bool avail = true)
        : code(101), name(n), rate(100.0), deposit(300.0), available(avail) {
        setCode(c);
        setRate(r);
        setDeposit(d);
    }

    virtual ~Bike() = default;

    int getCode() const { return code; }
    std::string getName() const { return name; }
    double getRate() const { return rate; }
    double getDeposit() const { return deposit; }
    bool isAvailable() const { return available; }

    bool setCode(int c) {
        if (c <= 0) {
            std::cout << "Invalid code: must be greater than 0.\n";
            return false;
        }
        code = c;
        return true;
    }

    bool setRate(double r) {
        if (r <= 0.0) {
            std::cout << "Invalid rate: must be greater than 0.\n";
            return false;
        }
        rate = r;
        return true;
    }

    bool setDeposit(double d) {
        if (d <= 0.0) {
            std::cout << "Invalid deposit: must be greater than 0.\n";
            return false;
        }
        deposit = d;
        return true;
    }

    void setAvailable(bool avail) { available = avail; }

    virtual double charge(int days) const = 0;
    virtual int getTypeId() const = 0;
    virtual std::string getTypeName() const = 0;
    virtual int getMaxDays() const = 0;
    virtual double getLateRate() const = 0;

    virtual void show() const {
        std::cout << std::left << std::setw(6) << code
                  << std::setw(12) << name
                  << std::setw(14) << getTypeName()
                  << "Rs. " << std::setw(8) << std::fixed << std::setprecision(2) << rate
                  << "Rs. " << std::setw(10) << deposit
                  << (available ? "Yes" : "No") << "\n";
    }
};

class CityBike : public Bike {
public:
    CityBike(int c, const std::string& n, bool avail = true)
        : Bike(c, n, 150.0, 500.0, avail) {}

    double charge(int days) const override {
        return days * getRate();
    }

    int getTypeId() const override { return 1; }
    std::string getTypeName() const override { return "City bike"; }
    int getMaxDays() const override { return 7; }
    double getLateRate() const override { return 300.0; }
};

class GearedBike : public Bike {
public:
    GearedBike(int c, const std::string& n, bool avail = true)
        : Bike(c, n, 250.0, 1000.0, avail) {}

    double charge(int days) const override {
        double base = days * getRate();
        if (days >= 5) {
            return base * 0.90;
        }
        return base;
    }

    int getTypeId() const override { return 2; }
    std::string getTypeName() const override { return "Geared bike"; }
    int getMaxDays() const override { return 10; }
    double getLateRate() const override { return 400.0; }
};

class KidsBike : public Bike {
public:
    KidsBike(int c, const std::string& n, bool avail = true)
        : Bike(c, n, 100.0, 300.0, avail) {}

    double charge(int days) const override {
        int freeDays = days / 3;
        int billedDays = days - freeDays;
        return billedDays * getRate();
    }

    int getTypeId() const override { return 3; }
    std::string getTypeName() const override { return "Kids bike"; }
    int getMaxDays() const override { return 7; }
    double getLateRate() const override { return 150.0; }
};

struct RentalRecord {
    int rentalId;
    std::string customer;
    std::string phone;
    int itemCode;
    std::string itemName;
    int days;
    double chargeAmount;
    double depositAmount;
    double lateFee;
    bool returned;
};

class PedalPointSystem {
private:
    static const int ITEM_COUNT = 6;
    Bike* items[ITEM_COUNT];
    std::vector<RentalRecord> rentals;
    int nextRentalId;

    Bike* findItem(int code) const {
        for (int i = 0; i < ITEM_COUNT; ++i) {
            if (items[i]->getCode() == code) {
                return items[i];
            }
        }
        return nullptr;
    }

    int findRentalByItem(int code) const {
        for (size_t i = 0; i < rentals.size(); ++i) {
            if (rentals[i].itemCode == code && !rentals[i].returned) {
                return rentals[i].rentalId;
            }
        }
        return -1;
    }

    bool isValidPhone(const std::string& phone) const {
        if (phone.length() != 10) return false;
        for (char ch : phone) {
            if (ch < '0' || ch > '9') return false;
        }
        return true;
    }

    void initDefaultItems() {
        items[0] = new CityBike(101, "Roadster", true);
        items[1] = new CityBike(102, "Breeze", true);
        items[2] = new GearedBike(103, "Ridge", true);
        items[3] = new GearedBike(104, "Trail", true);
        items[4] = new KidsBike(105, "Sparky", true);
        items[5] = new KidsBike(106, "Tiny", true);
    }

public:
    PedalPointSystem() : nextRentalId(1) {
        for (int i = 0; i < ITEM_COUNT; ++i) {
            items[i] = nullptr;
        }
        loadData();
    }

    ~PedalPointSystem() {
        for (int i = 0; i < ITEM_COUNT; ++i) {
            delete items[i];
        }
    }

    void loadData() {
        std::ifstream itemFile("items.txt");
        if (itemFile.is_open()) {
            int idx = 0;
            int code, typeId, availInt;
            std::string name;
            double rate, deposit;
            while (idx < ITEM_COUNT && (itemFile >> code >> typeId >> name >> rate >> deposit >> availInt)) {
                bool avail = (availInt == 1);
                if (typeId == 1) items[idx] = new CityBike(code, name, avail);
                else if (typeId == 2) items[idx] = new GearedBike(code, name, avail);
                else items[idx] = new KidsBike(code, name, avail);
                idx++;
            }
            itemFile.close();
            if (idx != ITEM_COUNT) {
                for (int i = 0; i < idx; ++i) delete items[i];
                initDefaultItems();
            }
        } else {
            initDefaultItems();
        }

        std::ifstream rentalFile("rentals.txt");
        if (rentalFile.is_open()) {
            RentalRecord r;
            int retInt;
            int maxId = 0;
            while (rentalFile >> r.rentalId >> r.customer >> r.phone >> r.itemCode
                              >> r.itemName >> r.days >> r.chargeAmount >> r.depositAmount
                              >> r.lateFee >> retInt) {
                r.returned = (retInt == 1);
                rentals.push_back(r);
                if (r.rentalId > maxId) maxId = r.rentalId;
            }
            nextRentalId = maxId + 1;
            rentalFile.close();
        }
    }

    void saveData() const {
        std::ofstream itemFile("items.txt");
        if (itemFile.is_open()) {
            for (int i = 0; i < ITEM_COUNT; ++i) {
                itemFile << items[i]->getCode() << " "
                         << items[i]->getTypeId() << " "
                         << items[i]->getName() << " "
                         << std::fixed << std::setprecision(2) << items[i]->getRate() << " "
                         << items[i]->getDeposit() << " "
                         << (items[i]->isAvailable() ? 1 : 0) << "\n";
            }
            itemFile.close();
        }

        std::ofstream rentalFile("rentals.txt");
        if (rentalFile.is_open()) {
            for (const auto& r : rentals) {
                rentalFile << r.rentalId << " "
                           << r.customer << " "
                           << r.phone << " "
                           << r.itemCode << " "
                           << r.itemName << " "
                           << r.days << " "
                           << std::fixed << std::setprecision(2) << r.chargeAmount << " "
                           << r.depositAmount << " "
                           << r.lateFee << " "
                           << (r.returned ? 1 : 0) << "\n";
            }
            rentalFile.close();
        }
    }

    void listItems() const {
        std::cout << "\n-------------------------------------------------------------------\n";
        std::cout << std::left << std::setw(6) << "Code"
                  << std::setw(12) << "Name"
                  << std::setw(14) << "Type"
                  << std::setw(12) << "Rate/Day"
                  << std::setw(14) << "Deposit"
                  << "Available\n";
        std::cout << "-------------------------------------------------------------------\n";
        for (int i = 0; i < ITEM_COUNT; ++i) {
            items[i]->show();
        }
        std::cout << "-------------------------------------------------------------------\n";
    }

    void newRental() {
        int code, days;
        std::string customer, phone;

        std::cout << "Enter item code (101-106): ";
        if (!(std::cin >> code)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Rejected. Invalid input.\n";
            return;
        }

        if (code < 101 || code > 106) {
            std::cout << "Rejected. Item code must be between 101 and 106.\n";
            return;
        }

        Bike* bike = findItem(code);
        if (!bike) {
            std::cout << "Rejected. Item not found.\n";
            return;
        }

        std::cout << "Enter rental days: ";
        if (!(std::cin >> days) || days <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Rejected. Days must be at least 1.\n";
            return;
        }

        std::cout << "Enter customer name (no spaces): ";
        std::cin >> customer;

        std::cout << "Enter 10-digit phone: ";
        std::cin >> phone;
        if (!isValidPhone(phone)) {
            std::cout << "Rejected. Phone number must be exactly 10 digits.\n";
            return;
        }

        if (!bike->isAvailable()) {
            int activeId = findRentalByItem(code);
            std::cout << "Rejected. Item " << code << " is out on rental " << activeId << ".\n";
            return;
        }

        if (days > bike->getMaxDays()) {
            std::string lowerType = bike->getTypeName();
            lowerType[0] = static_cast<char>(std::tolower(static_cast<unsigned char>(lowerType[0])));
            std::cout << "Rejected. A " << lowerType << " can be rented for at most "
                      << bike->getMaxDays() << " days.\n";
            return;
        }

        double rentCharge = bike->charge(days);
        double dep = bike->getDeposit();
        double payNow = rentCharge + dep;

        RentalRecord rec;
        rec.rentalId = nextRentalId++;
        rec.customer = customer;
        rec.phone = phone;
        rec.itemCode = bike->getCode();
        rec.itemName = bike->getName();
        rec.days = days;
        rec.chargeAmount = rentCharge;
        rec.depositAmount = dep;
        rec.lateFee = 0.0;
        rec.returned = false;

        rentals.push_back(rec);
        bike->setAvailable(false);

        std::cout << "\n================ RENTAL RECEIPT ================\n";
        std::cout << "Rental ID : " << rec.rentalId << "\n";
        std::cout << "Customer  : " << rec.customer << " (" << rec.phone << ")\n";
        std::cout << "Item      : " << rec.itemCode << " - " << rec.itemName
                  << " (" << bike->getTypeName() << ")\n";
        std::cout << "Days      : " << rec.days << "\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Charge    : Rs. " << rec.chargeAmount << "\n";
        std::cout << "Deposit   : Rs. " << rec.depositAmount << "\n";
        std::cout << "Pay Now   : Rs. " << payNow << "\n";
        std::cout << "================================================\n";
    }

    void returnItem() {
        int rId, actualDays;
        std::cout << "Enter rental ID: ";
        if (!(std::cin >> rId)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid rental ID.\n";
            return;
        }

        int targetIdx = -1;
        for (size_t i = 0; i < rentals.size(); ++i) {
            if (rentals[i].rentalId == rId) {
                targetIdx = static_cast<int>(i);
                break;
            }
        }

        if (targetIdx == -1) {
            std::cout << "Rental ID not found.\n";
            return;
        }

        if (rentals[targetIdx].returned) {
            std::cout << "Rental " << rId << " is already returned.\n";
            return;
        }

        std::cout << "Enter days actually used: ";
        if (!(std::cin >> actualDays) || actualDays <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid days.\n";
            return;
        }

        Bike* bike = findItem(rentals[targetIdx].itemCode);
        int extraDays = (actualDays > rentals[targetIdx].days) ? (actualDays - rentals[targetIdx].days) : 0;
        double lateFee = extraDays * (bike ? bike->getLateRate() : 0.0);
        double refund = rentals[targetIdx].depositAmount - lateFee;

        rentals[targetIdx].lateFee = lateFee;
        rentals[targetIdx].returned = true;
        if (bike) bike->setAvailable(true);

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n--- Return Summary (Rental " << rId << ") ---\n";
        std::cout << "Late fee       : Rs. " << lateFee << "\n";
        std::cout << "Deposit refund : Rs. " << refund << "\n";
        std::cout << "Item " << rentals[targetIdx].itemCode << " is now available.\n";
    }

    void searchByType() const {
        int typeChoice;
        std::cout << "Enter type (1 City bike, 2 Geared bike, 3 Kids bike): ";
        if (!(std::cin >> typeChoice) || typeChoice < 1 || typeChoice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid type. Choose 1, 2, or 3.\n";
            return;
        }

        std::cout << "\n--- Matching Items ---\n";
        for (int i = 0; i < ITEM_COUNT; ++i) {
            if (items[i]->getTypeId() == typeChoice) {
                std::cout << "Code: " << items[i]->getCode()
                          << " | Name: " << items[i]->getName()
                          << " | Rate: Rs. " << std::fixed << std::setprecision(2) << items[i]->getRate()
                          << " | Available: " << (items[i]->isAvailable() ? "Yes" : "No") << "\n";
            }
        }
    }

    void rentalReport() const {
        std::cout << "\n==================== RENTAL REPORT ====================\n";
        double totalCharges = 0.0;
        double totalLateFees = 0.0;

        for (const auto& r : rentals) {
            std::cout << "ID: " << r.rentalId
                      << " | Customer: " << r.customer
                      << " | Item: " << r.itemCode << " (" << r.itemName << ")"
                      << " | Days: " << r.days
                      << " | Charge: Rs. " << std::fixed << std::setprecision(2) << r.chargeAmount
                      << " | Status: " << (r.returned ? "Returned" : "Open") << "\n";
            totalCharges += r.chargeAmount;
            totalLateFees += r.lateFee;
        }

        int outCount = 0;
        for (int i = 0; i < ITEM_COUNT; ++i) {
            if (!items[i]->isAvailable()) outCount++;
        }

        std::cout << "-------------------------------------------------------\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Items out       : " << outCount << " of " << ITEM_COUNT << "\n";
        std::cout << "Total charges   : Rs. " << totalCharges << "\n";
        std::cout << "Total late fees : Rs. " << totalLateFees << "\n";
        std::cout << "Next rental ID  : " << nextRentalId << "\n";
        std::cout << "=======================================================\n";
    }

    void run() {
        int choice = 0;
        do {
            std::cout << "\n=== PEDAL POINT COUNTER MENU ===\n"
                      << "1. List items\n"
                      << "2. New rental\n"
                      << "3. Return item\n"
                      << "4. Search by type\n"
                      << "5. Rental report\n"
                      << "6. Save & Exit\n"
                      << "Enter choice (1-6): ";

            if (!(std::cin >> choice) || choice < 1 || choice > 6) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid choice. Enter 1 to 6.\n";
                continue;
            }

            switch (choice) {
                case 1: listItems(); break;
                case 2: newRental(); break;
                case 3: returnItem(); break;
                case 4: searchByType(); break;
                case 5: rentalReport(); break;
                case 6:
                    saveData();
                    std::cout << "Data saved to items.txt and rentals.txt. Goodbye!\n";
                    break;
            }
        } while (choice != 6);
    }
};

int main() {
    PedalPointSystem app;
    app.run();
    return 0;
}
