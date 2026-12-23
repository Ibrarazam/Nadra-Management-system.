/*
 * NADRA Management System (academic simulation)
 *
 * A console program that registers citizens, issues sample CNIC numbers and
 * stores the records in a text file.
 *
 * This is a student project. It is NOT connected with NADRA, and every
 * record and CNIC number in it is fictional.
 */

#include <cctype>
#include <cstdio>    // remove, rename
#include <cstdlib>   // exit, atol
#include <ctime>     // today's date
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "citizens.txt";
const string TEMP_FILE = "citizens.tmp";
const string CNIC_PREFIX = "99999";      // made-up area code for this project
const long MAX_SERIAL = 9999999;         // a CNIC serial has 7 digits
const char SEPARATOR = '|';              // separates the fields in the file

// ============================================================
// Input : reads and validates everything the user types
// ============================================================
class Input {
public:
    // Removes spaces from the start and end of a string.
    static string trim(const string& text) {
        size_t first = text.find_first_not_of(" \t\r\n");
        if (first == string::npos) return "";
        size_t last = text.find_last_not_of(" \t\r\n");
        return text.substr(first, last - first + 1);
    }

    static string readLine(const string& prompt) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {       // input stream was closed
            cout << "\nInput closed. Exiting.\n";
            exit(0);                     // every change is already saved
        }
        return trim(line);
    }

    // A name has 3-40 characters: letters, spaces, dots, hyphens, apostrophes.
    static bool isValidName(const string& name) {
        if (name.length() < 3 || name.length() > 40) return false;
        if (!isalpha(static_cast<unsigned char>(name[0]))) return false;
        for (size_t i = 0; i < name.length(); i++) {
            unsigned char c = name[i];
            if (!isalpha(c) && c != ' ' && c != '.' && c != '-' && c != '\'')
                return false;
        }
        return true;
    }

    static bool isValidAddress(const string& address) {
        return address.length() >= 5 && address.length() <= 100 &&
               address.find(SEPARATOR) == string::npos;
    }

    // Expects DD-MM-YYYY, a real calendar date that is not in the future.
    static bool isValidDate(const string& date) {
        if (date.length() != 10 || date[2] != '-' || date[5] != '-') return false;
        for (int i = 0; i < 10; i++) {
            if (i == 2 || i == 5) continue;
            if (!isdigit(static_cast<unsigned char>(date[i]))) return false;
        }
        int day = atoi(date.substr(0, 2).c_str());
        int month = atoi(date.substr(3, 2).c_str());
        int year = atoi(date.substr(6, 4).c_str());

        if (year < 1900 || month < 1 || month > 12) return false;

        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        if (leapYear) daysInMonth[1] = 29;
        if (day < 1 || day > daysInMonth[month - 1]) return false;

        time_t now = time(0);
        tm* today = localtime(&now);
        long entered = year * 10000L + month * 100 + day;
        long current = (today->tm_year + 1900) * 10000L +
                       (today->tm_mon + 1) * 100 + today->tm_mday;
        return entered <= current;
    }

    // Accepts M, F, O or the full word. Returns "" if the input is invalid.
    static string toGender(string text) {
        for (size_t i = 0; i < text.length(); i++)
            text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
        if (text == "m" || text == "male") return "Male";
        if (text == "f" || text == "female") return "Female";
        if (text == "o" || text == "other") return "Other";
        return "";
    }

    // CNIC format: 12345-1234567-1
    static bool isValidCnic(const string& cnic) {
        if (cnic.length() != 15) return false;
        for (int i = 0; i < 15; i++) {
            if (i == 5 || i == 13) {
                if (cnic[i] != '-') return false;
            } else if (!isdigit(static_cast<unsigned char>(cnic[i]))) {
                return false;
            }
        }
        return true;
    }

    // The ask...() functions repeat the question until the answer is valid.
    // If allowEmpty is true, pressing Enter returns "" (keep the old value).
    static string askName(const string& prompt, bool allowEmpty = false) {
        while (true) {
            string value = readLine(prompt);
            if ((allowEmpty && value.empty()) || isValidName(value)) return value;
            cout << "  Invalid name. Use 3-40 letters and spaces.\n";
        }
    }

    static string askDate(const string& prompt, bool allowEmpty = false) {
        while (true) {
            string value = readLine(prompt);
            if ((allowEmpty && value.empty()) || isValidDate(value)) return value;
            cout << "  Invalid date. Use DD-MM-YYYY, not in the future.\n";
        }
    }

    static string askGender(const string& prompt, bool allowEmpty = false) {
        while (true) {
            string value = readLine(prompt);
            if (allowEmpty && value.empty()) return "";
            if (!toGender(value).empty()) return toGender(value);
            cout << "  Invalid gender. Enter M, F or O.\n";
        }
    }

    static string askAddress(const string& prompt, bool allowEmpty = false) {
        while (true) {
            string value = readLine(prompt);
            if ((allowEmpty && value.empty()) || isValidAddress(value)) return value;
            cout << "  Invalid address. Use 5-100 characters without '|'.\n";
        }
    }

    static string askCnic() {
        while (true) {
            string value = readLine("Enter CNIC (12345-1234567-1): ");
            if (isValidCnic(value)) return value;
            cout << "  Invalid CNIC format.\n";
        }
    }

    static bool askYesNo(const string& prompt) {
        while (true) {
            string value = readLine(prompt + " (y/n): ");
            if (value == "y" || value == "Y") return true;
            if (value == "n" || value == "N") return false;
            cout << "  Please enter y or n.\n";
        }
    }
};

// ============================================================
// Person : base class with the details every person has
// ============================================================
class Person {
private:
    string name;
    string fatherName;
    string dateOfBirth;
    string gender;
    string address;

public:
    Person() {}
    Person(const string& n, const string& father, const string& dob,
           const string& g, const string& addr)
        : name(n), fatherName(father), dateOfBirth(dob), gender(g), address(addr) {}

    virtual ~Person() {}

    // Getters
    string getName() const { return name; }
    string getFatherName() const { return fatherName; }
    string getDateOfBirth() const { return dateOfBirth; }
    string getGender() const { return gender; }
    string getAddress() const { return address; }

    // Setters
    void setName(const string& value) { name = value; }
    void setFatherName(const string& value) { fatherName = value; }
    void setDateOfBirth(const string& value) { dateOfBirth = value; }
    void setGender(const string& value) { gender = value; }
    void setAddress(const string& value) { address = value; }

    // Virtual: a derived class can replace or extend this function.
    virtual void display() const {
        cout << "  Full Name     : " << name << '\n'
             << "  Father Name   : " << fatherName << '\n'
             << "  Date of Birth : " << dateOfBirth << '\n'
             << "  Gender        : " << gender << '\n'
             << "  Address       : " << address << '\n';
    }
};

// ============================================================
// Citizen : a Person who has been issued a CNIC number
// ============================================================
class Citizen : public Person {
private:
    string cnic;

public:
    Citizen() {}
    Citizen(const string& number, const string& n, const string& father,
            const string& dob, const string& g, const string& addr)
        : Person(n, father, dob, g, addr), cnic(number) {}

    string getCnic() const { return cnic; }   // no setter: a CNIC never changes

    void display() const override {
        cout << "  CNIC Number   : " << cnic << '\n';
        Person::display();                    // reuse the base class output
    }

    // Converts the object into one line of the data file.
    string toFileLine() const {
        return cnic + SEPARATOR + getName() + SEPARATOR + getFatherName() +
               SEPARATOR + getDateOfBirth() + SEPARATOR + getGender() +
               SEPARATOR + getAddress();
    }

    // Fills the object from one line. Returns false if the line is damaged.
    static bool fromFileLine(const string& line, Citizen& result) {
        vector<string> fields;
        stringstream stream(line);
        string field;
        while (getline(stream, field, SEPARATOR)) fields.push_back(field);

        if (fields.size() != 6 || !Input::isValidCnic(fields[0]) ||
            !Input::isValidName(fields[1]) || !Input::isValidName(fields[2]) ||
            !Input::isValidDate(fields[3]) || Input::toGender(fields[4]).empty() ||
            !Input::isValidAddress(fields[5]))
            return false;

        result = Citizen(fields[0], fields[1], fields[2], fields[3],
                         Input::toGender(fields[4]), fields[5]);
        return true;
    }
};

// ============================================================
// CitizenRegistry : holds all records and handles the file
// ============================================================
class CitizenRegistry {
private:
    vector<Citizen> citizens;
    long nextSerial;          // saved in the file, so a CNIC is never reused

    // Writes to a temporary file first, then replaces the old file.
    bool save() const {
        ofstream file(TEMP_FILE.c_str());
        if (!file) return false;

        file << "NEXT" << SEPARATOR << nextSerial << '\n';
        for (size_t i = 0; i < citizens.size(); i++)
            file << citizens[i].toFileLine() << '\n';
        file.close();
        if (!file) return false;

        remove(DATA_FILE.c_str());
        return rename(TEMP_FILE.c_str(), DATA_FILE.c_str()) == 0;
    }

    // Format: 99999-SSSSSSS-G  (G is odd for male, even for female)
    string generateCnic(const string& gender) const {
        int lastDigit = static_cast<int>(nextSerial % 5) * 2;       // 0,2,4,6,8
        if (gender == "Male") lastDigit += 1;                       // 1,3,5,7,9
        else if (gender == "Other") lastDigit = nextSerial % 10;

        ostringstream cnic;
        cnic << CNIC_PREFIX << '-' << setw(7) << setfill('0') << nextSerial
             << '-' << lastDigit;
        return cnic.str();
    }

public:
    CitizenRegistry() : nextSerial(1) {}

    bool fileExists() const {
        ifstream file(DATA_FILE.c_str());
        return file.good();
    }

    // Returns false if the file has damaged data, so it is not overwritten.
    bool load() {
        ifstream file(DATA_FILE.c_str());
        if (!file) return true;               // first run: nothing to load

        string line;
        if (!getline(file, line)) return true;
        if (line.compare(0, 5, "NEXT|") != 0) return false;
        nextSerial = atol(line.substr(5).c_str());
        if (nextSerial < 1) return false;

        while (getline(file, line)) {
            if (Input::trim(line).empty()) continue;
            Citizen citizen;
            if (!Citizen::fromFileLine(Input::trim(line), citizen)) return false;
            citizens.push_back(citizen);
        }
        return true;
    }

    // Returns the position of a record, or -1 if it does not exist.
    int findIndex(const string& cnic) const {
        for (size_t i = 0; i < citizens.size(); i++)
            if (citizens[i].getCnic() == cnic) return static_cast<int>(i);
        return -1;
    }

    // Registers a citizen and returns the new CNIC ("" if it failed).
    string add(const string& name, const string& father, const string& dob,
               const string& gender, const string& address) {
        if (nextSerial > MAX_SERIAL) return "";

        string cnic = generateCnic(gender);
        citizens.push_back(Citizen(cnic, name, father, dob, gender, address));
        nextSerial++;

        if (!save()) {                        // undo if the file failed
            citizens.pop_back();
            nextSerial--;
            return "";
        }
        return cnic;
    }

    bool update(int index, const Citizen& changed) {
        Citizen old = citizens[index];
        citizens[index] = changed;
        if (save()) return true;
        citizens[index] = old;
        return false;
    }

    bool removeAt(int index) {
        Citizen old = citizens[index];
        citizens.erase(citizens.begin() + index);
        if (save()) return true;
        citizens.insert(citizens.begin() + index, old);
        return false;
    }

    const Citizen& get(int index) const { return citizens[index]; }
    int count() const { return static_cast<int>(citizens.size()); }
};

// ============================================================
// NadraSystem : the menu and the user interface
// ============================================================
class NadraSystem {
private:
    CitizenRegistry registry;     // composition: the system "has a" registry

    void printLine() const { cout << string(56, '-') << '\n'; }

    void printTitle(const string& title) const {
        cout << '\n';
        printLine();
        cout << "  " << title << '\n';
        printLine();
    }

    // Works with any Person. The object's own display() runs (polymorphism).
    void showProfile(const Person& person) const {
        person.display();
        printLine();
    }

    // Asks for a CNIC and returns the record position, or -1.
    int askForRecord() const {
        int index = registry.findIndex(Input::askCnic());
        if (index == -1) cout << "No record found for this CNIC.\n";
        return index;
    }

    void addSampleData() {
        registry.add("Ahmed Raza", "Muhammad Aslam", "14-03-2001", "Male",
                     "House 12, Street 4, G-9/1, Islamabad");
        registry.add("Ayesha Khan", "Imran Khan", "22-08-2003", "Female",
                     "Flat 7, Gulshan-e-Iqbal, Karachi");
        registry.add("Bilal Hussain", "Tariq Hussain", "05-11-1998", "Male",
                     "Mohalla Islamabad, Mingora, Swat");
        cout << registry.count() << " sample records added.\n";
    }

    void registerCitizen() {
        printTitle("REGISTER NEW CITIZEN");
        string name = Input::askName("Full Name                  : ");
        string father = Input::askName("Father Name                : ");
        string dob = Input::askDate("Date of Birth (DD-MM-YYYY) : ");
        string gender = Input::askGender("Gender (M/F/O)             : ");
        string address = Input::askAddress("Address                    : ");

        string cnic = registry.add(name, father, dob, gender, address);
        if (cnic.empty()) cout << "Registration failed: could not save.\n";
        else cout << "\nCitizen registered successfully. CNIC: " << cnic << '\n';
    }

    void searchCitizen() const {
        printTitle("SEARCH CITIZEN");
        int index = askForRecord();
        if (index == -1) return;
        printLine();
        showProfile(registry.get(index));
    }

    void viewAll() const {
        printTitle("ALL REGISTERED CITIZENS");
        if (registry.count() == 0) {
            cout << "No citizens are registered yet.\n";
            return;
        }
        for (int i = 0; i < registry.count(); i++) {
            cout << "  Record " << i + 1 << '\n';
            showProfile(registry.get(i));
        }
    }

    void updateCitizen() {
        printTitle("UPDATE CITIZEN RECORD");
        int index = askForRecord();
        if (index == -1) return;

        Citizen changed = registry.get(index);   // edit a copy
        printLine();
        showProfile(changed);
        cout << "Press Enter to keep the current value.\n";

        string value = Input::askName("New Full Name      : ", true);
        if (!value.empty()) changed.setName(value);
        value = Input::askName("New Father Name    : ", true);
        if (!value.empty()) changed.setFatherName(value);
        value = Input::askDate("New Date of Birth  : ", true);
        if (!value.empty()) changed.setDateOfBirth(value);
        value = Input::askGender("New Gender (M/F/O) : ", true);
        if (!value.empty()) changed.setGender(value);
        value = Input::askAddress("New Address        : ", true);
        if (!value.empty()) changed.setAddress(value);

        if (registry.update(index, changed)) cout << "Record updated successfully.\n";
        else cout << "Update failed: could not save.\n";
    }

    void deleteCitizen() {
        printTitle("DELETE CITIZEN RECORD");
        int index = askForRecord();
        if (index == -1) return;

        printLine();
        showProfile(registry.get(index));
        if (!Input::askYesNo("Delete this record permanently?")) {
            cout << "Deletion cancelled.\n";
            return;
        }
        if (registry.removeAt(index)) cout << "Record deleted.\n";
        else cout << "Deletion failed: could not save.\n";
    }

    // Verification checks that the CNIC belongs to the person described.
    void verifyCnic() const {
        printTitle("VERIFY CNIC");
        string cnic = Input::askCnic();
        string name = Input::askName("Holder's Full Name                  : ");
        string dob = Input::askDate("Holder's Date of Birth (DD-MM-YYYY) : ");

        int index = registry.findIndex(cnic);
        if (index != -1 && sameText(registry.get(index).getName(), name) &&
            registry.get(index).getDateOfBirth() == dob)
            cout << "\n[VERIFIED] The details match our records.\n";
        else
            cout << "\n[NOT VERIFIED] The details do not match any record.\n";
    }

    // Compares two strings without caring about capital letters.
    static bool sameText(const string& a, const string& b) {
        if (a.length() != b.length()) return false;
        for (size_t i = 0; i < a.length(); i++)
            if (tolower(static_cast<unsigned char>(a[i])) !=
                tolower(static_cast<unsigned char>(b[i])))
                return false;
        return true;
    }

    void showMenu() const {
        cout << '\n' << string(56, '=') << '\n'
             << "        NADRA MANAGEMENT SYSTEM (Simulation)\n"
             << string(56, '=') << '\n'
             << "  1. Register New Citizen\n"
             << "  2. Search Citizen\n"
             << "  3. View All Citizens\n"
             << "  4. Update Citizen Record\n"
             << "  5. Delete Citizen Record\n"
             << "  6. Verify CNIC\n"
             << "  7. Total Registered Citizens\n"
             << "  8. Exit\n";
        printLine();
    }

public:
    void run() {
        if (!registry.fileExists()) {
            if (Input::askYesNo("No data file found. Load sample records?"))
                addSampleData();
        } else if (!registry.load()) {
            cout << "Error: " << DATA_FILE << " is damaged. Fix or rename it, "
                 << "then run the program again.\n";
            return;
        }

        while (true) {
            showMenu();
            string choice = Input::readLine("Enter your choice (1-8): ");

            if (choice == "1") registerCitizen();
            else if (choice == "2") searchCitizen();
            else if (choice == "3") viewAll();
            else if (choice == "4") updateCitizen();
            else if (choice == "5") deleteCitizen();
            else if (choice == "6") verifyCnic();
            else if (choice == "7")
                cout << "\nTotal registered citizens: " << registry.count() << '\n';
            else if (choice == "8") {
                cout << "\nThank you. Goodbye!\n";
                break;
            } else {
                cout << "Invalid choice. Enter a number from 1 to 8.\n";
            }
        }
    }
};

int main() {
    NadraSystem system;   // creating this object also creates the registry
    system.run();
    return 0;
}
