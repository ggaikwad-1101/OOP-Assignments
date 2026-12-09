#include <iostream>
#include <fstream>
using namespace std;

class Student
{
public:
    int roll;
    string name;
    float attendance;

    void addStudent()
    {
        ofstream file("student.txt", ios::app);

        cout << "Enter Roll Number: ";
        cin >> roll;

        cout << "Enter Name: ";
        cin >> name;

        cout << "Enter Attendance: ";
        cin >> attendance;

        file << roll << " " << name << " " << attendance << endl;

        file.close();

        cout << "Student record saved!";
    }

    void displayStudent()
    {
        ifstream file("student.txt");

        cout << "\nStudent Records:\n";

        while (file >> roll >> name >> attendance)
        {
            cout << roll << " " << name << " " << attendance << endl;
        }

        file.close();
    }
};

int main()
{
    Student s;

    s.addStudent();
    s.displayStudent();

    return 0;
}