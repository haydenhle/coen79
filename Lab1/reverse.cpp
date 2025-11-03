// Lab 1
// Hayden Le
// Reverse input of 10 digit num and display in 5 tilted rows with input and output
// ID: 07700009600

#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

int main(int argc, const char * argv[]) 
{
    // strings to output and alter
    string input = "";
    string reverseinput = "";

    // take user input
    cout << "Enter 10 digits (no whitespace):\n";

    // take inputs and reverse
    cin >> input;
    reverseinput = input;
    reverse(reverseinput.begin(), reverseinput.end());

    if (input.size() != 10)
    {
        cout << "Enter 10 digits next time\n";
	return 0;
    }

    // print tilted
    cout << input;
    cout << setw(20) << reverseinput << endl;

    cout << setw(12) << input;
    cout << setw(22) << reverseinput << endl;

    cout << setw(14) << input;
    cout << setw(24) << reverseinput << endl;

    cout << setw(16) << input;
    cout << setw(26) << reverseinput << endl;

    cout << setw(18) << input;
    cout << setw(28) << reverseinput << endl;

    return 0;
}
