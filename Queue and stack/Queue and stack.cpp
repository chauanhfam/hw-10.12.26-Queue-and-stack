#include <queue>
#include <string>
#include <iostream>
using namespace std;
struct Patient
{
    string Name;
    int Order;
    Patient(string name, int order) : Name(name), Order(order) {}

    bool operator<(const Patient& other) const
    {
        return Order > other.Order;
    }
};

int main()
{
    priority_queue<Patient> patients;
    int order = 1;
    int choice;
    do
    {
        cout << "\n POLYCLINIC" << endl << endl;
        cout << "1. Add patient to the queue" << endl;
        cout << "2. Admit a patient" << endl;
        cout << "3. Show the queue" << endl;
        cout << "0. Exit" << endl;

        cout << "Your choice:";
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            string name;
            cout << "Enter your name: ";
            cin.ignore();
            getline(cin, name);
            patients.emplace(name, order);
            order++;
            cout << "Patient added to the queue" << endl;
            break;
        }
        case 2:
        {
            if (patients.empty())
            {
                cout << "Queue is empty" << endl;
            }
            else
            {
                const Patient& current = patients.top();
                cout << "Doctor receives a patient: " << current.Name << endl;
                patients.pop();
            }
            break;
        }
        case 3:
        {
            if (patients.empty())
            {
                cout << "Queue is empty" << endl;
            }
            else
            {
                priority_queue<Patient> temp = patients;
                cout << "Patients in the queue" << endl;

                while (!temp.empty())
                {
                    cout << temp.top().Name << endl;
                    temp.pop();

                }
            }
            break;
        }
        case 0:
        {
            cout << "Program terminated" << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }
        }

    } while (choice != 0);
    return 0;
}
