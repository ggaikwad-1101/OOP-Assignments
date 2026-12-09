#include <iostream>
#include <fstream>
using namespace std;

class employee
{
public:
    int identity;
    string name;
    float salary;

    void addemployee()
    {
        ofstream file("employee.txt", ios::app);

        cout << "Enter Employee IDTENTITY: ";
        cin >> identity;

        cout << "Enter Name: ";
        cin >> name;

        cout << "Enter Salary: ";
        cin >> salary;

        file << identity << " " << name << " " << salary << endl;

        file.close();

        cout << "Employee record saved!";
    }

    void displayEmployee()
    {
        ifstream file("employee.txt");

        cout << "\nEmployee Records:\n";

        while (file >> identity >> name >> salary)
        {
            cout << identity << " " << name << " " << salary << endl;
        }

        file.close();
    }
};

int main()
{
    employee e;

    e.addemployee();
    e.displayEmployee();

    return 0;
}