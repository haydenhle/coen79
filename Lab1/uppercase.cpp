// Lab 1
// Hayden Le
// Convert to uppercase on words with len>=10 and remove non-alphabetical
// Read filename from terminal
// ID: 07700009600

#include <iostream>
#include <fstream>
using namespace std;

int main(int argc, const char * argv[])
{
    // check for filename
    if(argc != 2)
    {
        cout << "Please enter a text file\n";
        return 1;
    }

    string temp;
    string w = "";
    string fname(argv[1]);

    // open file
    ifstream f;
    f.open(fname);

    // read til end of file
    while (f && f.peek() != EOF)
    {
        w = "";

        // take next word and put in temp
        f >> temp;
        // look through each char of temp
        for (int i = 0; i < temp.length(); i++)
        {
            // check if alphabet
            if (isalnum(temp[i]))
            {
                // set uppercase and add to word
                w += toupper(temp[i]);
            }
        }

        // if word length >= 10 then print
        if (w.length() >= 10)
        {
            cout << w << endl;
        }

    }
}
