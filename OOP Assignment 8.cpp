#include <iostream>
using namespace std;


class Person {
public:
    string name;
    int age;


    void displayPerson() const {
        cout << "Name: " << name << "\nAge: " << age << endl;
    }
};


class Employee : public Person {
public:
    int employeeID;
    double salary;


    void displayEmployee() const {
        displayPerson(); // Reuse base class display
        cout << "Employee ID: " << employeeID << "\nSalary: $" << salary << endl;
    }
};


class Manager : public Employee {
public:
    string department;
    int teamSize;


    void displayManager() const {
        displayEmployee(); // Reuse intermediate class display
        cout << "Department: " << department << "\nTeam Size: " << teamSize << endl;
    }
};

int main() {
    cout << "--- Manager Record ---" << endl;
    Manager m1("Sarah Jenkins", 38, 1042, 95000.00, "Engineering", 12);
    m1.displayManager();

    cout << "\n--- Employee Record ---" << endl;
    Employee emp("David Chen", 27, 2089, 62000.00);
    emp.displayEmployee();

    return 0;
}