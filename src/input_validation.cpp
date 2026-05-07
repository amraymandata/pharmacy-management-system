#include "../../include/input_validation.h"
#include <iostream>
#include <limits>

using namespace std;

int getValidInt(string message)
{
    int value;
    while (true)
    {
        if (!message.empty())
            cout << message;

        if (cin >> value)
        {
            return value;
        }

        // FIXED: replaced unsafe cin with validated input
        cout << "Invalid input, please enter again" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float getValidFloat(string message)
{
    float value;
    while (true)
    {
        if (!message.empty())
            cout << message;

        if (cin >> value)
        {
            return value;
        }

        // FIXED: replaced unsafe cin with validated input
        cout << "Invalid input, please enter again" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getValidString(string message)
{
    string s;
    while (true)
    {
        if (!message.empty())
            cout << message;

        // Read whole line; caller should call cin.ignore() when appropriate
        getline(cin, s);

        if (!s.empty())
            return s;

        cout << "Invalid input, please enter again" << endl;
    }
}
