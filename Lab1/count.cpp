// Lab 1
// Hayden Le
// Count alpha numeric and non-alphanumeric characters (skip space)
// ID: 07700009600

#include <iostream>
using namespace std;

int main(int argc, const char * argv[]) 
{
    // variables for strings
    int alphanum;
    int nonalphanum;
    string input = "";

    // take inputs from user and store
    cout << "Enter a sentence:\n";
    getline(cin, input);

    // loop to count
    for (int i = 0; i < input.length(); i++)
    {
        if (input[i] != ' ')
        {
            if (isalnum(input[i]))
            {
                alphanum++;
            }
            else
            {
                nonalphanum++;
            }
        }
    }

    cout << input << " has " << alphanum << " alphanumeric characters and " << nonalphanum << " non-alphanumeric characters.\n";

    return 0;
}
