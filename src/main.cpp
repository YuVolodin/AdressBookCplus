#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>

using namespace std;

// Address class (for composition)
class Address {
private:
    string street;
    string city;
    string zipCode;
    
public:
    Address(const string& street, const string& city, const string& zip)
        : street(street), city(city), zipCode(zip) {}
    
    string toString() const {
        return street + ", " + city + ", " + zipCode;
    }
    
    string getStreet() const { return street; }
    string getCity() const { return city; }
    string getZipCode() const { return zipCode; }
};

// Abstract Person class
class Person {
protected:
    string firstName;
    string lastName;
    string phone;
    
public:
    Person(const string& first, const string& last, const string& phone)
        : firstName(first), lastName(last), phone(phone) {}
    
    virtual ~Person() = default;
    
    // Getters
    string getFirstName() const { return firstName; }
    string getLastName() const { return lastName; }
    string getPhone() const { return phone; }
    
    // Setters
    void setFirstName(const string& first) { firstName = first; }
    void setLastName(const string& last) { lastName = last; }
    void setPhone(const string& phone) { this->phone = phone; }
    
    // Abstract methods
    virtual string getOccupation() const = 0;
    virtual string getDetails() const = 0;
    virtual string toString() const = 0;
    
    // Common methods
    virtual void displayInfo() const {
        cout << "Name: " << firstName << " " << lastName << endl;
        cout << "Phone: " << phone << endl;
        cout << "Occupation: " << getOccupation() << endl;
        cout << "Details: " << getDetails() << endl;
    }
};

// Student class
class Student : public Person {
private:
    string university;
    string major;
    int year;
    Address address; // Composition
    
public:
    Student(const string& first, const string& last, const string& phone,
            const string& uni, const string& major, int year,
            const string& street, const string& city, const string& zip)
        : Person(first, last, phone), university(uni), major(major), year(year),
          address(street, city, zip) {}
    
    string getOccupation() const override {
        return "Student";
    }
    
    string getDetails() const override {
        return "University: " + university + ", Major: " + major + ", Year: " + to_string(year);
    }
    
    string toString() const override {
        return "Student|" + firstName + "|" + lastName + "|" + phone + "|" + 
               university + "|" + major + "|" + to_string(year) + "|" +
               address.getStreet() + "|" + address.getCity() + "|" + address.getZipCode();
    }
};

// Teacher class
class Teacher : public Person {
private:
    string school;
    string subject;
    double salary;
    Address address; // Composition
    
public:
    Teacher(const string& first, const string& last, const string& phone,
            const string& school, const string& subject, double salary,
            const string& street, const string& city, const string& zip)
        : Person(first, last, phone), school(school), subject(subject), salary(salary),
          address(street, city, zip) {}
    
    string getOccupation() const override {
        return "Teacher";
    }
    
    string getDetails() const override {
        return "School: " + school + ", Subject: " + subject + ", Salary: " + to_string(salary);
    }
    
    string toString() const override {
        return "Teacher|" + firstName + "|" + lastName + "|" + phone + "|" + 
               school + "|" + subject + "|" + to_string(salary) + "|" +
               address.getStreet() + "|" + address.getCity() + "|" + address.getZipCode();
    }
};

// Colleague class
class Colleague : public Person {
private:
    string company;
    string position;
    string department;
    Address address; // Composition
    
public:
    Colleague(const string& first, const string& last, const string& phone,
              const string& company, const string& position, const string& department,
              const string& street, const string& city, const string& zip)
        : Person(first, last, phone), company(company), position(position), department(department),
          address(street, city, zip) {}
    
    string getOccupation() const override {
        return "Colleague";
    }
    
    string getDetails() const override {
        return "Company: " + company + ", Position: " + position + ", Department: " + department;
    }
    
    string toString() const override {
        return "Colleague|" + firstName + "|" + lastName + "|" + phone + "|" + 
               company + "|" + position + "|" + department + "|" +
               address.getStreet() + "|" + address.getCity() + "|" + address.getZipCode();
    }
};

// Factory Method for creating Person objects
class PersonFactory {
public:
    static unique_ptr<Person> createStudent(const string& first, const string& last, 
                                           const string& phone, const string& uni,
                                           const string& major, int year,
                                           const string& street, const string& city, 
                                           const string& zip) {
        return make_unique<Student>(first, last, phone, uni, major, year, street, city, zip);
    }
    
    static unique_ptr<Person> createTeacher(const string& first, const string& last,
                                           const string& phone, const string& school,
                                           const string& subject, double salary,
                                           const string& street, const string& city,
                                           const string& zip) {
        return make_unique<Teacher>(first, last, phone, school, subject, salary, street, city, zip);
    }
    
    static unique_ptr<Person> createColleague(const string& first, const string& last,
                                             const string& phone, const string& company,
                                             const string& position, const string& department,
                                             const string& street, const string& city,
                                             const string& zip) {
        return make_unique<Colleague>(first, last, phone, company, position, department, street, city, zip);
    }
};

// Singleton for managing address book
class AddressBook {
private:
    static AddressBook* instance;
    vector<unique_ptr<Person>> contacts;
    
    AddressBook() = default;
    
public:
    static AddressBook* getInstance() {
        if (!instance) {
            instance = new AddressBook();
        }
        return instance;
    }
    
    // Prevent copying
    AddressBook(const AddressBook&) = delete;
    AddressBook& operator=(const AddressBook&) = delete;
    
    void addContact(unique_ptr<Person> person) {
        contacts.push_back(move(person));
    }
    
    void displayAllContacts() const {
        cout << "\n=== ALL CONTACTS ===" << endl;
        for (size_t i = 0; i < contacts.size(); ++i) {
            cout << "Contact #" << i + 1 << ":" << endl;
            contacts[i]->displayInfo();
            cout << "-------------------" << endl;
        }
    }
    
    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Error opening file for writing!" << endl;
            return;
        }
        
        for (const auto& contact : contacts) {
            file << contact->toString() << endl;
        }
        
        file.close();
        cout << "Contacts saved to file: " << filename << endl;
    }
    
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "File not found or error opening!" << endl;
            return;
        }
        
        contacts.clear();
        string line;
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            istringstream iss(line);
            string type;
            getline(iss, type, '|');
            
            vector<string> tokens;
            string token;
            while (getline(iss, token, '|')) {
                tokens.push_back(token);
            }
            
            if (type == "Student" && tokens.size() >= 9) {
                auto student = PersonFactory::createStudent(
                    tokens[0], tokens[1], tokens[2], tokens[3], tokens[4],
                    stoi(tokens[5]), tokens[6], tokens[7], tokens[8]
                );
                contacts.push_back(move(student));
            }
            else if (type == "Teacher" && tokens.size() >= 9) {
                auto teacher = PersonFactory::createTeacher(
                    tokens[0], tokens[1], tokens[2], tokens[3], tokens[4],
                    stod(tokens[5]), tokens[6], tokens[7], tokens[8]
                );
                contacts.push_back(move(teacher));
            }
            else if (type == "Colleague" && tokens.size() >= 9) {
                auto colleague = PersonFactory::createColleague(
                    tokens[0], tokens[1], tokens[2], tokens[3], tokens[4],
                    tokens[5], tokens[6], tokens[7], tokens[8]
                );
                contacts.push_back(move(colleague));
            }
        }
        
        file.close();
        cout << "Contacts loaded from file: " << filename << endl;
    }
    
    size_t getContactCount() const {
        return contacts.size();
    }
};

// Initialize static member
AddressBook* AddressBook::instance = nullptr;

// User interface class (Facade pattern)
class UserInterface {
private:
    AddressBook* addressBook;
    
public:
    UserInterface() {
        addressBook = AddressBook::getInstance();
    }
    
    void showMenu() {
        cout << "\n=== ADDRESS BOOK ===" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Add Teacher" << endl;
        cout << "3. Add Colleague" << endl;
        cout << "4. Show All Contacts" << endl;
        cout << "5. Save to File" << endl;
        cout << "6. Load from File" << endl;
        cout << "7. Exit" << endl;
        cout << "Choose action: ";
    }
    void addStudent() {
    string first, last, phone, uni, major, street, city, zip, yearStr;
    int year;
    
    cout << "\nAdding Student:" << endl;
    cout << "First Name: "; getline(cin, first);
    cout << "Last Name: "; getline(cin, last);
    cout << "Phone: "; getline(cin, phone);
    cout << "University: "; getline(cin, uni);
    cout << "Major: "; getline(cin, major);
    cout << "Year: "; getline(cin, yearStr);
    year = stoi(yearStr); // Convert string to int
    
    cout << "Street: "; getline(cin, street);
    cout << "City: "; getline(cin, city);
    cout << "ZIP: "; getline(cin, zip);
    
    auto student = PersonFactory::createStudent(first, last, phone, uni, major, year, street, city, zip);
    addressBook->addContact(move(student));
    cout << "Student added!" << endl;
}

void addTeacher() {
    string first, last, phone, school, subject, street, city, zip, salaryStr;
    double salary;
    
    cout << "\nAdding Teacher:" << endl;
    cout << "First Name: "; getline(cin, first);
    cout << "Last Name: "; getline(cin, last);
    cout << "Phone: "; getline(cin, phone);
    cout << "School: "; getline(cin, school);
    cout << "Subject: "; getline(cin, subject);
    cout << "Salary: "; getline(cin, salaryStr);
    salary = stod(salaryStr); // Convert string to double
    
    cout << "Street: "; getline(cin, street);
    cout << "City: "; getline(cin, city);
    cout << "ZIP: "; getline(cin, zip);
    
    auto teacher = PersonFactory::createTeacher(first, last, phone, school, subject, salary, street, city, zip);
    addressBook->addContact(move(teacher));
    cout << "Teacher added!" << endl;
}

void addColleague() {
    string first, last, phone, company, position, department, street, city, zip;
    
    cout << "\nAdding Colleague:" << endl;
    cout << "First Name: "; getline(cin, first);
    cout << "Last Name: "; getline(cin, last);
    cout << "Phone: "; getline(cin, phone);
    cout << "Company: "; getline(cin, company);
    cout << "Position: "; getline(cin, position);
    cout << "Department: "; getline(cin, department);
    cout << "Street: "; getline(cin, street);
    cout << "City: "; getline(cin, city);
    cout << "ZIP: "; getline(cin, zip);
    
    auto colleague = PersonFactory::createColleague(first, last, phone, company, position, department, street, city, zip);
    addressBook->addContact(move(colleague));
    cout << "Colleague added!" << endl;
}

void run() {
    string choiceStr;
    int choice;
    cout << "Press Enter to start..." << endl;
    cin.ignore(1000, '\n');  // Очистка буфера при запуске
    do {
        showMenu();
        getline(cin, choiceStr);
        choice = stoi(choiceStr); // Convert string to int
        
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                addTeacher();
                break;
            case 3:
                addColleague();
                break;
            case 4:
                addressBook->displayAllContacts();
                break;
            case 5:
                addressBook->saveToFile("address_book.txt");
                break;
            case 6:
                addressBook->loadFromFile("address_book.txt");
                break;
            case 7:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 7);
}
    

};

int main() {
    cout << "=== Address Book System ===" << endl;
    cout << "Press Enter to continue..." << endl;
    cin.ignore(1000, '\n');
    UserInterface ui;
    ui.run();
    return 0;
}