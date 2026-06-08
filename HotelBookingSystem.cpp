
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

static int readInt(const string& prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) { clearInput(); return v; }
        cerr << "  [!] Invalid input. Please enter a number.\n";
        clearInput();
    }
}

class Room {
private:
    int    roomNumber;
    bool   isBooked;
    string roomType;      

public:
    Room(int number, const string& type)
        : roomNumber(number), isBooked(false), roomType(type) {}

    int    getRoomNumber() const { return roomNumber; }
    string getRoomType()   const { return roomType;   }
    bool   isAvailable()   const { return !isBooked;  }

    bool book() {
        if (isBooked) return false;
        isBooked = true;
        return true;
    }

    bool checkout() {
        if (!isBooked) return false;
        isBooked = false;
        return true;
    }

    string toString() const {
        ostringstream oss;
        oss << "Room " << setw(3) << roomNumber
            << " | Type: " << setw(8) << left << roomType
            << " | Status: " << (isBooked ? "BOOKED   " : "AVAILABLE");
        return oss.str();
    }
};

class Person {
protected:
    string name;
    string id;

public:
    Person(const string& name, const string& id)
        : name(name), id(id) {}

    virtual ~Person() = default;

    string getName() const { return name; }
    string getId()   const { return id;   }
    void   setName(const string& n) { name = n; }
    void   setId(const string& i)   { id   = i; }

    virtual void display() const = 0;
};

class Customer : public Person {
private:
    string cnic;
    string location;
    string paymentMethod;
    int    roomNumber;

public:
    Customer(const string& name, const string& id,
             const string& cnic, const string& location,
             const string& paymentMethod)
        : Person(name, id),
          cnic(cnic), location(location),
          paymentMethod(paymentMethod), roomNumber(-1) {}

    string getCnic()          const { return cnic;          }
    string getLocation()      const { return location;      }
    string getPaymentMethod() const { return paymentMethod; }
    int    getRoomNumber()    const { return roomNumber;     }

    void setCnic(const string& c)          { cnic          = c; }
    void setLocation(const string& l)      { location      = l; }
    void setPaymentMethod(const string& p) { paymentMethod = p; }
    void setRoomNumber(int r)              { roomNumber    = r; }

    void display() const override {
        cout << "  ┌─ CUSTOMER ──────────────────────────────\n"
             << "  │ Name    : " << name          << "\n"
             << "  │ ID      : " << id            << "\n"
             << "  │ CNIC    : " << cnic          << "\n"
             << "  │ Location: " << location      << "\n"
             << "  │ Payment : " << paymentMethod << "\n"
             << "  │ Room    : " << (roomNumber == -1 ? "None" : to_string(roomNumber)) << "\n"
             << "  └─────────────────────────────────────────\n";
    }
};

class Staff : public Person {
private:
    string position;
    string employeeId;

public:
    Staff(const string& name, const string& id,
          const string& position, const string& employeeId)
        : Person(name, id),
          position(position), employeeId(employeeId) {}

    string getPosition()   const { return position;   }
    string getEmployeeId() const { return employeeId; }
    void   setPosition(const string& p)   { position   = p; }
    void   setEmployeeId(const string& e) { employeeId = e; }

    void display() const override {
        cout << "  ┌─ STAFF ─────────────────────────────────\n"
             << "  │ Name       : " << name       << "\n"
             << "  │ ID         : " << id         << "\n"
             << "  │ Position   : " << position   << "\n"
             << "  │ Employee ID: " << employeeId << "\n"
             << "  └─────────────────────────────────────────\n";
    }
};

class Hotel {
private:
    vector<Room>     rooms;
    vector<Customer> customers;
    vector<Staff>    staffList;
    int              customersToday;
    string           dataFile;

    void saveToFile() const {
        ofstream out(dataFile);
        if (!out) { cerr << "[!] Could not open file for saving.\n"; return; }

        out << "ROOMS\n";
        for (const auto& r : rooms)
            out << r.getRoomNumber() << ","
                << r.getRoomType()   << ","
                << (r.isAvailable() ? "0" : "1") << "\n";

        out << "CUSTOMERS\n";
        for (const auto& c : customers)
            out << c.getName()          << ","
                << c.getId()            << ","
                << c.getCnic()          << ","
                << c.getLocation()      << ","
                << c.getPaymentMethod() << ","
                << c.getRoomNumber()    << "\n";

        out << "STAFF\n";
        for (const auto& s : staffList)
            out << s.getName()       << ","
                << s.getId()         << ","
                << s.getPosition()   << ","
                << s.getEmployeeId() << "\n";

        out << "CUSTOMERS_TODAY\n" << customersToday << "\n";
        out.close();
    }

    void loadFromFile() {
        ifstream in(dataFile);
        if (!in) return;

        string line, section;
        while (getline(in, line)) {
            if (line == "ROOMS" || line == "CUSTOMERS" ||
                line == "STAFF" || line == "CUSTOMERS_TODAY") {
                section = line; continue;
            }
            if (section == "ROOMS") {
                istringstream ss(line);
                string num, type, booked;
                if (getline(ss,num,',') && getline(ss,type,',') && getline(ss,booked,',')) {
                    Room r(stoi(num), type);
                    if (booked == "1") r.book();
                    rooms.push_back(r);
                }
            } else if (section == "CUSTOMERS") {
                istringstream ss(line);
                string n,i,c,l,p,rm;
                if (getline(ss,n,',') && getline(ss,i,',') && getline(ss,c,',') &&
                    getline(ss,l,',') && getline(ss,p,',') && getline(ss,rm,',')) {
                    Customer cu(n,i,c,l,p);
                    cu.setRoomNumber(stoi(rm));
                    customers.push_back(cu);
                }
            } else if (section == "STAFF") {
                istringstream ss(line);
                string n,i,pos,eid;
                if (getline(ss,n,',') && getline(ss,i,',') &&
                    getline(ss,pos,',') && getline(ss,eid,',')) {
                    staffList.emplace_back(n,i,pos,eid);
                }
            } else if (section == "CUSTOMERS_TODAY") {
                customersToday = stoi(line);
            }
        }
    }

    Room* findRoom(int number) {
        for (auto& r : rooms)
            if (r.getRoomNumber() == number) return &r;
        return nullptr;
    }

    Customer* findCustomerByName(const string& name) {
        for (auto& c : customers)
            if (c.getName() == name) return &c;
        return nullptr;
    }

    Customer* findCustomerByRoom(int roomNum) {
        for (auto& c : customers)
            if (c.getRoomNumber() == roomNum) return &c;
        return nullptr;
    }

public:
    Hotel(const string& file = "hotel_data.txt") : customersToday(0), dataFile(file) {
        loadFromFile();
        if (rooms.empty()) {
            for (int i = 101; i <= 105; ++i) rooms.emplace_back(i, "Single");
            for (int i = 201; i <= 203; ++i) rooms.emplace_back(i, "Double");
            for (int i = 301; i <= 302; ++i) rooms.emplace_back(i, "Suite");
        }
    }

    string bookRoom(const string& customerName, const string& customerId,
                    const string& cnic, const string& location,
                    const string& payment, int roomNumber) {
        Room* r = findRoom(roomNumber);
        if (!r)              return "[!] Room " + to_string(roomNumber) + " does not exist.";
        if (!r->isAvailable()) return "[!] Room " + to_string(roomNumber) + " is already booked.";

        r->book();
        Customer c(customerName, customerId, cnic, location, payment);
        c.setRoomNumber(roomNumber);
        customers.push_back(c);
        ++customersToday;
        saveToFile();
        return "[✓] Room " + to_string(roomNumber) + " booked for " + customerName + ".";
    }

    string checkoutCustomer(const string& customerName) {
        Customer* c = findCustomerByName(customerName);
        if (!c) return "[!] Customer '" + customerName + "' not found.";

        int rn = c->getRoomNumber();
        Room* r = findRoom(rn);
        if (r) r->checkout();

        customers.erase(
            remove_if(customers.begin(), customers.end(),
                [&](const Customer& cu){ return cu.getName() == customerName; }),
            customers.end());

        saveToFile();
        return "[✓] " + customerName + " checked out from room " + to_string(rn) + ".";
    }

    void showAllRooms() const {
        cout << "\n  === ROOM STATUS ===========================\n";
        for (const auto& r : rooms)
            cout << "  " << r.toString() << "\n";
        cout << "  ===========================================\n";
    }

    void showAvailableRooms() const {
        cout << "\n  === AVAILABLE ROOMS ========================\n";
        bool any = false;
        for (const auto& r : rooms)
            if (r.isAvailable()) { cout << "  " << r.toString() << "\n"; any = true; }
        if (!any) cout << "  No rooms available at the moment.\n";
        cout << "  ============================================\n";
    }

    void showAllCustomers() const {
        if (customers.empty()) { cout << "  No guests currently checked in.\n"; return; }
        for (const auto& c : customers) c.display();
    }

    void showAllStaff() const {
        if (staffList.empty()) { cout << "  No staff records found.\n"; return; }
        for (const auto& s : staffList) s.display();
    }

    void addStaff(const string& name, const string& id,
                  const string& position, const string& employeeId) {
        staffList.emplace_back(name, id, position, employeeId);
        saveToFile();
        cout << "[✓] Staff member '" << name << "' added.\n";
    }

    void generateReport() const {
        int total     = rooms.size();
        int booked    = count_if(rooms.begin(), rooms.end(),
                                 [](const Room& r){ return !r.isAvailable(); });
        int available = total - booked;

        cout << "\n  ╔══════════════════════════════════════╗\n"
             << "  ║        DAILY HOTEL REPORT            ║\n"
             << "  ╠══════════════════════════════════════╣\n"
             << "  ║ Total Rooms     : " << setw(5) << total     << "              ║\n"
             << "  ║ Booked Rooms    : " << setw(5) << booked    << "              ║\n"
             << "  ║ Available Rooms : " << setw(5) << available << "              ║\n"
             << "  ║ Customers Today : " << setw(5) << customersToday << "              ║\n"
             << "  ║ Staff on Record : " << setw(5) << staffList.size() << "              ║\n"
             << "  ╚══════════════════════════════════════╝\n";
    }

    void displayAllPersons() const {
        vector<const Person*> persons;
        for (const auto& c : customers)   persons.push_back(&c);
        for (const auto& s : staffList)   persons.push_back(&s);

        cout << "\n  === ALL PERSONS ===\n";
        for (const Person* p : persons) p->display();
        cout << "  ==========================================\n";
    }
};

void customerMenu(Hotel& hotel) {
    while (true) {
        cout << "\n  ╔══════════════════════════╗\n"
             << "  ║   CUSTOMER MENU          ║\n"
             << "  ╠══════════════════════════╣\n"
             << "  ║ 1. View Available Rooms  ║\n"
             << "  ║ 2. Book a Room           ║\n"
             << "  ║ 3. Checkout              ║\n"
             << "  ║ 0. Back                  ║\n"
             << "  ╚══════════════════════════╝\n";

        int choice = readInt("  Choice: ");
        if (choice == 0) break;

        if (choice == 1) {
            hotel.showAvailableRooms();

        } else if (choice == 2) {
            hotel.showAvailableRooms();
            string name    = readLine("  Full Name       : ");
            string custId  = readLine("  Customer ID     : ");
            string cnic    = readLine("  CNIC            : ");
            string loc     = readLine("  Location/City   : ");
            string payment = readLine("  Payment Method  : ");
            int    room    = readInt ("  Room Number     : ");
            cout << "  " << hotel.bookRoom(name, custId, cnic, loc, payment, room) << "\n";

        } else if (choice == 3) {
            string name = readLine("  Your Name: ");
            cout << "  " << hotel.checkoutCustomer(name) << "\n";
        }
    }
}

void staffMenu(Hotel& hotel) {
    while (true) {
        cout << "\n  ╔════════════════════════════════╗\n"
             << "  ║   STAFF MENU                   ║\n"
             << "  ╠════════════════════════════════╣\n"
             << "  ║ 1. View All Rooms               ║\n"
             << "  ║ 2. View All Customers           ║\n"
             << "  ║ 3. View All Staff               ║\n"
             << "  ║ 4. Add Staff Member             ║\n"
             << "  ║ 5. Generate Daily Report        ║\n"
             << "  ║ 6. View All Persons             ║\n"
             << "  ║ 0. Back                         ║\n"
             << "  ╚════════════════════════════════╝\n";

        int choice = readInt("  Choice: ");
        if (choice == 0) break;

        switch (choice) {
            case 1: hotel.showAllRooms();      break;
            case 2: hotel.showAllCustomers();  break;
            case 3: hotel.showAllStaff();      break;
            case 4: {
                string n   = readLine("  Name         : ");
                string i   = readLine("  Staff ID     : ");
                string pos = readLine("  Position     : ");
                string eid = readLine("  Employee ID  : ");
                hotel.addStaff(n, i, pos, eid);
                break;
            }
            case 5: hotel.generateReport();       break;
            case 6: hotel.displayAllPersons();    break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

int main() {
    cout << "  ╔══════════════════════════════════════════╗\n"
         << "  ║   PAK-AUSTRIA FACHHOCHSCHULE             ║\n"
         << "  ║   Hotel Booking & Management System      ║\n"
         << "  ╚══════════════════════════════════════════╝\n";

    Hotel hotel("hotel_data.txt");

    while (true) {
        cout << "\n  ╔══════════════════════╗\n"
             << "  ║   LOGIN              ║\n"
             << "  ╠══════════════════════╣\n"
             << "  ║ 1. Customer          ║\n"
             << "  ║ 2. Staff             ║\n"
             << "  ║ 0. Exit              ║\n"
             << "  ╚══════════════════════╝\n";

        int role = readInt("  Select Role: ");
        if (role == 0) { cout << "  Goodbye!\n"; break; }

        if (role == 1)      customerMenu(hotel);
        else if (role == 2) staffMenu(hotel);
        else                cout << "  [!] Invalid role.\n";
    }

    return 0;
}
