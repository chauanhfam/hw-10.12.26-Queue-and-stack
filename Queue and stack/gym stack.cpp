#include <iostream>
#include <stack>
#include <string>
using namespace std;
struct Visit
{
    string Name;
    int Day;

    Visit(string name, int day) : Name(name), Day(day) {}
};
struct Client
{
    string Name;
    stack<Visit> visits;
};
int main()
{
    Client clients[100];
	int clientCount = 0;
	int choice;
	do
	{
		cout << "\n GYM MEMBERSHIP" << endl;
		cout << "1. Add new visit" << endl;
		cout << "2. Show list of a client" << endl;
		cout << "3. Cancel last visit" << endl;
		cout << "4. Show visit for a period" << endl;

		cout << "Choose: ";
		cin >> choice;
        switch (choice)
        {
        case 1:
        {
            string name;
            int day;

            cout << "Enter client name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter day of visit: ";
            cin >> day;

            int index = 0;
            while (index < clientCount && clients[index].Name != name)
            {
                index++;
            }
            if (index == clientCount)
            {
                if (clientCount == 100)
                {
                    cout << "Client limit reached." << endl;
                    break;
                }
                clients[index].Name = name;
                clientCount++;
            }
            clients[index].visits.emplace(name, day);
            cout << "Visit added." << endl;
            break;
        }
        case 2:
        {
            string name;
            int count;

            cout << "Enter client name: ";
            cin.ignore();
            getline(cin, name);

            int index = 0;
            while (index < clientCount && clients[index].Name != name)
            {
                index++;
            }
            if (index == clientCount)
            {
                cout << "Client not found." << endl;
                break;
            }

            cout << "How many visits to show? ";
            cin >> count;
            stack<Visit> temp = clients[index].visits;
            for (int i = 0; i < count && !temp.empty(); i++)
            {
                cout << "Client: " << temp.top().Name << endl;
                cout << "Day: " << temp.top().Day << endl;

                temp.pop();
            }
            break;
        }
        case 3:
        {
            string name;

            cout << "Enter client name: ";
            cin.ignore();
            getline(cin, name);

            int index = 0;
            while (index < clientCount && clients[index].Name != name)
            {
                index++;
            }
            if (index == clientCount || clients[index].visits.empty())
            {
                cout << "No visits found." << endl;
            }
            else
            {
                clients[index].visits.pop();

                cout << "Last visit cancelled." << endl;
            }
            break;
        }
        case 4:
        {
            int currentDay;
            int period;

            cout << "Enter current day: ";
            cin >> currentDay;

            cout << "Enter period in days: ";
            cin >> period;

            bool found = false;
            for (int i = 0; i < clientCount; i++)
            {
                stack<Visit> temp = clients[i].visits;
                while (!temp.empty())
                {
                    Visit current = temp.top();

                    if (current.Day <= currentDay && current.Day >= currentDay - period)
                    {
                        cout << "Client: " << current.Name << endl;
                        cout << "Day: " << current.Day << endl;

                        found = true;
                    }
                    temp.pop();
                }
            }
            if (!found)
            {
                cout << "No visits found." << endl;
            }

            break;
        }
        case 0:
        {
            cout << "Program finished." << endl;
            break;
        }

        default:
        {
            cout << "Wrong choice." << endl;
        }
        }

    }while (choice != 0);

    return 0;
}