// Pedal Point - bicycle rental counter program (M5-A1)
// Build: g++ -Wall -o rentals rentals.cpp
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// ---------------------------------------------------------------
// Item classes
// ---------------------------------------------------------------
class Item {
private:
    int code;
    string name;
    double rate;
    double deposit;
    bool available;

public:
    Item(int c, const string& n, double r, double d, bool a = true)
        : code(c), name(n), rate(r), deposit(d), available(a) {}
    virtual ~Item() {}

    // getters
    int getCode() const { return code; }
    string getName() const { return name; }
    double getRate() const { return rate; }
    double getDeposit() const { return deposit; }
    bool isAvailable() const { return available; }

    // setters: reject values of 0 or less
    bool setCode(int c) { if (c <= 0) return false; code = c; return true; }
    bool setRate(double r) { if (r <= 0) return false; rate = r; return true; }
    bool setDeposit(double d) { if (d <= 0) return false; deposit = d; return true; }
    void setAvailable(bool a) { available = a; }

    // each type decides its own price
    virtual double charge(int days) const = 0;

    // type details (used for validation and late fees)
    virtual int typeNo() const = 0;
    virtual string typeName() const = 0;
    virtual int maxDays() const = 0;
    virtual double lateFeePerDay() const = 0;

    virtual void show() const {
        cout << left << setw(6) << code << setw(10) << name << setw(14) << typeName()
             << right << fixed << setprecision(2)
             << setw(9) << rate << setw(10) << deposit << "   "
             << (available ? "Yes" : "No") << endl;
    }
};

class CityBike : public Item {
public:
    CityBike(int c, const string& n, bool a = true) : Item(c, n, 150.0, 500.0, a) {}
    double charge(int days) const override { return days * getRate(); }
    int typeNo() const override { return 1; }
    string typeName() const override { return "City bike"; }
    int maxDays() const override { return 7; }
    double lateFeePerDay() const override { return 300.0; }
};

class GearedBike : public Item {
public:
    GearedBike(int c, const string& n, bool a = true) : Item(c, n, 250.0, 1000.0, a) {}
    double charge(int days) const override {
        double total = days * getRate();
        if (days >= 5) total = total * 0.90;   // 10% off for 5+ days
        return total;
    }
    int typeNo() const override { return 2; }
    string typeName() const override { return "Geared bike"; }
    int maxDays() const override { return 10; }
    double lateFeePerDay() const override { return 400.0; }
};

class KidsBike : public Item {
public:
    KidsBike(int c, const string& n, bool a = true) : Item(c, n, 100.0, 300.0, a) {}
    double charge(int days) const override {
        int paidDays = days - days / 3;          // every 3rd day is free
        return paidDays * getRate();
    }
    int typeNo() const override { return 3; }
    string typeName() const override { return "Kids bike"; }
    int maxDays() const override { return 7; }
    double lateFeePerDay() const override { return 150.0; }
};

// ---------------------------------------------------------------
// Rental record
// ---------------------------------------------------------------
struct Rental {
    int id;
    string customer;
    string phone;
    int itemCode;
    int days;
    double charge;
    double deposit;
    bool returned;
    int daysUsed;
    double lateFee;
};

// ---------------------------------------------------------------
// Shop: everything private except run()
// ---------------------------------------------------------------
class RentalShop {
private:
    static const int ITEM_COUNT = 6;
    Item* items[ITEM_COUNT];
    vector<Rental> rentals;
    int nextId;

    // ----- input helpers -----
    bool readLine(const string& prompt, string& out) {
        cout << prompt;
        if (!getline(cin, out)) return false;
        size_t a = out.find_first_not_of(" \t\r");
        size_t b = out.find_last_not_of(" \t\r");
        out = (a == string::npos) ? "" : out.substr(a, b - a + 1);
        return true;
    }

    // whole number only; returns false if not a valid number
    static bool toInt(const string& s, int& value) {
        if (s.empty() || s.size() > 6) return false;
        for (size_t i = 0; i < s.size(); i++)
            if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
        value = stoi(s);
        return true;
    }

    static bool validPhone(const string& s) {
        if (s.size() != 10) return false;
        for (size_t i = 0; i < s.size(); i++)
            if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
        return true;
    }

    static bool validName(const string& s) {
        if (s.empty() || s.size() > 30) return false;
        for (size_t i = 0; i < s.size(); i++)
            if (!isalnum(static_cast<unsigned char>(s[i]))) return false;
        return true;
    }

    // ----- lookups -----
    Item* findItem(int code) {
        for (int i = 0; i < ITEM_COUNT; i++)
            if (items[i]->getCode() == code) return items[i];
        return nullptr;
    }

    Rental* findRental(int id) {
        for (size_t i = 0; i < rentals.size(); i++)
            if (rentals[i].id == id) return &rentals[i];
        return nullptr;
    }

    // ----- startup -----
    void createDefaultItems() {
        items[0] = new CityBike(101, "Roadster");
        items[1] = new CityBike(102, "Breeze");
        items[2] = new GearedBike(103, "Ridge");
        items[3] = new GearedBike(104, "Trail");
        items[4] = new KidsBike(105, "Sparky");
        items[5] = new KidsBike(106, "Tiny");
    }

    // items.txt line: code name type available
    bool loadItems() {
        ifstream in("items.txt");
        if (!in) return false;
        int count = 0;
        Item* temp[ITEM_COUNT] = {nullptr};
        int code, type, avail;
        string name;
        while (count < ITEM_COUNT && in >> code >> name >> type >> avail) {
            if (type == 1) temp[count] = new CityBike(code, name, avail == 1);
            else if (type == 2) temp[count] = new GearedBike(code, name, avail == 1);
            else if (type == 3) temp[count] = new KidsBike(code, name, avail == 1);
            else break;
            count++;
        }
        if (count != ITEM_COUNT) {          // damaged or empty file: start fresh
            for (int i = 0; i < count; i++) delete temp[i];
            return false;
        }
        for (int i = 0; i < ITEM_COUNT; i++) items[i] = temp[i];
        return true;
    }

    // rentals.txt line: id customer phone code days charge deposit returned daysUsed lateFee
    void loadRentals() {
        ifstream in("rentals.txt");
        if (!in) return;
        Rental r;
        int ret;
        while (in >> r.id >> r.customer >> r.phone >> r.itemCode >> r.days
                  >> r.charge >> r.deposit >> ret >> r.daysUsed >> r.lateFee) {
            r.returned = (ret == 1);
            rentals.push_back(r);
            if (r.id >= nextId) nextId = r.id + 1;
        }
    }

    void save() {
        ofstream outItems("items.txt");
        for (int i = 0; i < ITEM_COUNT; i++)
            outItems << items[i]->getCode() << " " << items[i]->getName() << " "
                     << items[i]->typeNo() << " " << (items[i]->isAvailable() ? 1 : 0) << "\n";
        ofstream outRentals("rentals.txt");
        outRentals << fixed << setprecision(2);
        for (size_t i = 0; i < rentals.size(); i++) {
            const Rental& r = rentals[i];
            outRentals << r.id << " " << r.customer << " " << r.phone << " "
                       << r.itemCode << " " << r.days << " " << r.charge << " "
                       << r.deposit << " " << (r.returned ? 1 : 0) << " "
                       << r.daysUsed << " " << r.lateFee << "\n";
        }
    }

    // ----- menu actions -----
    void listItems() {
        cout << "\n" << left << setw(6) << "Code" << setw(10) << "Name" << setw(14) << "Type"
             << right << setw(9) << "Rate" << setw(10) << "Deposit" << "   Available" << endl;
        cout << string(58, '-') << endl;
        for (int i = 0; i < ITEM_COUNT; i++) items[i]->show();
    }

    void newRental() {
        string codeText, daysText, name, phone;
        int code, days;

        // read all four answers first, then check them (matches the test sheet)
        if (!readLine("Item code (101-106): ", codeText)) return;
        if (!readLine("Days: ", daysText)) return;
        if (!readLine("Customer name (no spaces): ", name)) return;
        if (!readLine("Phone (10 digits): ", phone)) return;

        if (!toInt(codeText, code) || code < 101 || code > 106) {
            cout << "Rejected. Item code must be 101 to 106." << endl;
            return;
        }
        Item* item = findItem(code);
        if (item == nullptr) {
            cout << "Rejected. Item not found." << endl;
            return;
        }
        if (!item->isAvailable()) {
            cout << "Rejected. Item " << code << " is already out on rental." << endl;
            return;
        }
        if (!toInt(daysText, days) || days < 1) {
            cout << "Rejected. Days must be a whole number of 1 or more." << endl;
            return;
        }
        if (days > item->maxDays()) {
            cout << "Rejected. A " << item->typeName() << " can be rented for at most "
                 << item->maxDays() << " days." << endl;
            return;
        }
        if (!validName(name)) {
            cout << "Rejected. Name must be letters/digits only, no spaces." << endl;
            return;
        }
        if (!validPhone(phone)) {
            cout << "Rejected. Phone must be exactly 10 digits." << endl;
            return;
        }

        Rental r;
        r.id = nextId++;
        r.customer = name;
        r.phone = phone;
        r.itemCode = code;
        r.days = days;
        r.charge = item->charge(days);
        r.deposit = item->getDeposit();
        r.returned = false;
        r.daysUsed = 0;
        r.lateFee = 0;
        rentals.push_back(r);
        item->setAvailable(false);

        cout << fixed << setprecision(2);
        cout << "\n----- RECEIPT -----" << endl;
        cout << "Rental ID : " << r.id << endl;
        cout << "Customer  : " << r.customer << endl;
        cout << "Phone     : " << r.phone << endl;
        cout << "Item      : " << item->getCode() << " " << item->getName() << endl;
        cout << "Days      : " << r.days << endl;
        cout << "Charge    : Rs. " << r.charge << endl;
        cout << "Deposit   : Rs. " << r.deposit << endl;
        cout << "Pay now   : Rs. " << (r.charge + r.deposit) << endl;
        cout << "-------------------" << endl;
    }

    void returnItem() {
        string s;
        int id, used;
        if (!readLine("Rental ID: ", s)) return;
        if (!toInt(s, id)) {
            cout << "Invalid rental ID." << endl;
            return;
        }
        Rental* r = findRental(id);
        if (r == nullptr) {
            cout << "No such rental." << endl;
            return;
        }
        if (r->returned) {
            cout << "Rental " << id << " is already returned." << endl;
            return;
        }
        if (!readLine("Days actually used: ", s)) return;
        if (!toInt(s, used) || used < 1 || used > 365) {
            cout << "Days used must be a whole number from 1 to 365." << endl;
            return;
        }

        Item* item = findItem(r->itemCode);
        int extra = used > r->days ? used - r->days : 0;
        double lateFee = extra * item->lateFeePerDay();
        double refund = r->deposit - lateFee;

        r->returned = true;
        r->daysUsed = used;
        r->lateFee = lateFee;
        item->setAvailable(true);

        cout << fixed << setprecision(2);
        cout << "\nRental " << r->id << " returned (" << item->getName() << ")." << endl;
        cout << "Late days  : " << extra << endl;
        cout << "Late fee   : Rs. " << lateFee << endl;
        if (refund >= 0)
            cout << "Refund     : Rs. " << refund << "  (deposit " << r->deposit
                 << " - late fee " << lateFee << ")" << endl;
        else
            cout << "Refund     : Rs. 0.00  (customer owes Rs. " << -refund << " more)" << endl;
    }

    void searchByType() {
        string s;
        int type;
        if (!readLine("Type (1 City, 2 Geared, 3 Kids): ", s)) return;
        if (!toInt(s, type) || type < 1 || type > 3) {
            cout << "Type must be 1, 2 or 3." << endl;
            return;
        }
        cout << fixed << setprecision(2);
        cout << "\nItems of type " << type << ":" << endl;
        for (int i = 0; i < ITEM_COUNT; i++) {
            if (items[i]->typeNo() != type) continue;
            cout << "Item " << items[i]->getCode() << " " << items[i]->getName()
                 << "  rate Rs. " << items[i]->getRate() << " per day  "
                 << (items[i]->isAvailable() ? "available" : "not available") << endl;
        }
    }

    void report() {
        double totalCharges = 0, totalLate = 0;
        int out = 0;
        cout << fixed << setprecision(2);
        cout << "\n" << left << setw(5) << "ID" << setw(14) << "Customer" << setw(8) << "Item"
             << setw(6) << "Days" << setw(12) << "Charge" << "Status" << endl;
        cout << string(55, '-') << endl;
        for (size_t i = 0; i < rentals.size(); i++) {
            const Rental& r = rentals[i];
            cout << left << setw(5) << r.id << setw(14) << r.customer << setw(8) << r.itemCode
                 << setw(6) << r.days << setw(12) << r.charge
                 << (r.returned ? "returned" : "open") << endl;
            totalCharges += r.charge;
            totalLate += r.lateFee;
        }
        for (int i = 0; i < ITEM_COUNT; i++)
            if (!items[i]->isAvailable()) out++;
        cout << string(55, '-') << endl;
        cout << "Items out    : " << out << " of " << ITEM_COUNT << endl;
        cout << "Total charges: Rs. " << totalCharges << endl;
        cout << "Total late fees: Rs. " << totalLate << endl;
        cout << "Next rental ID: " << nextId << endl;
    }

public:
    RentalShop() : nextId(1) {
        if (!loadItems()) createDefaultItems();
        loadRentals();
    }

    ~RentalShop() {
        for (int i = 0; i < ITEM_COUNT; i++) delete items[i];
    }

    RentalShop(const RentalShop&) = delete;
    RentalShop& operator=(const RentalShop&) = delete;

    void run() {
        string s;
        int choice = 0;
        while (choice != 6) {
            cout << "\n=== PEDAL POINT ===" << endl;
            cout << "1 List items\n2 New rental\n3 Return item\n"
                 << "4 Search by type\n5 Rental report\n6 Save & Exit" << endl;
            if (!readLine("Choose (1-6): ", s)) {   // input closed: save and leave
                save();
                return;
            }
            if (!toInt(s, choice) || choice < 1 || choice > 6) {
                cout << "Invalid choice. Enter a number from 1 to 6." << endl;
                choice = 0;
                continue;
            }
            switch (choice) {
                case 1: listItems(); break;
                case 2: newRental(); break;
                case 3: returnItem(); break;
                case 4: searchByType(); break;
                case 5: report(); break;
                case 6: save(); cout << "Saved. Goodbye!" << endl; break;
            }
        }
    }
};

int main() {
    RentalShop shop;
    shop.run();
    return 0;
}
