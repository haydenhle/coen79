/*
 * CSEN 79 Lab Sample Code
 */
#include <string>
#include <iostream>
#include <stdexcept>
#include "roster.h"

namespace csen79 {
	// default constructor
	Student::Student(): n(0), fn(""), ln("") {}

	// constructor if given items
	Student::Student(ID_t n, std::string fn, std::string ln)
		: n(n), fn(fn), ln(ln) {}

	std::ostream& operator<<(std::ostream& os, const Student &t) {
		os << "ID: " << t.n << " Name: " << t.fn << " " << t.ln;
		return os;
	}

	// default constructor
	Roster::Roster() : size(0), index(0) {}

	// state your pre-/post-conditions
	// insert into roster
	bool Roster::insert(T &rec) {
		// if full
		if (size >= CAPACITY)
		{
			return false;
		}

		// if 2 with same id
		for (int i=0; i<size; ++i)
		{
			if (students[i].getID() == rec.getID())
			{
				return false;
			}
		}

		students[size++] = rec;
		
		return true;
	}

	// state your pre-/post-conditions
	void Roster::erase(Student::ID_t id) {
		if (size == 0)
		{
			std::cout << "Roster is empty." << std::endl;
			return;
		}
		else
		{
			for (int i=0; i<size; ++i)
			{
				// find matching id
				if (students[i].getID() == id)
				{
					// make next current and keep going down the array
					for (int j=i; j<size-1; ++j)
					{
						students[j] = students[j+1];
					}
					--size;
					std::cout << "Student with ID: " << id << "has been erased." << std::endl;
					return;
				}
			}
			std::cout << "Student with ID: " << id << " not found" << std::endl;
		}
	}

	// rudimentary iterator
	// return pointer to first
	Roster::T* Roster::begin(void) {
		index = 0;
		return students;
	}

	// return pointer to end
	Roster::T* Roster::end(void) {
		return students + size;
	}
	
	// The next element for interation
	Roster::T* Roster::next(void) {
		return students + ++index;
	}
}
