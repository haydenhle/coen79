/*
 * CSEN 79 Lab Sample Code
 */
#include <cstddef>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "roster.h"

using namespace std;
using namespace csen79;

// Test code for class roster
// Input file: <CMD> [ID] [FIRST LAST]
// CMD : A | X | L
// ID: 7-digit unsigned integer
// FIRST, LAST: string
int main() {
	Roster r;
	Student::ID_t id;
	string cmd, first, last;

	// Read cmd first, then branch accordingly
	while (cin >> cmd) {
		if (cmd == "A") {
			cin >> id >> first >> last;
			Student newStudent(id, first, last);
			if (r.insert(newStudent))
			{
				cout << "Student added: " << newStudent << endl;
			}
			else
			{
				cout << "Roster is full" << endl;
			}

		} else if (cmd == "X") {
			cin >> id;
			r.erase(id);
			//cout << "student with ID: " << id << " has been erased." << endl;
		} else if (cmd == "L") {
			// this should just work, if you did your begin/end/next correctly
			int i = 1;
			for (auto st = r.begin(); st != r.end(); st = r.next(), i++)
				cout << i << ": " << *st << endl;
		} 
	}
	return EXIT_SUCCESS;
}

