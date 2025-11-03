/*
 * CSEN 79 Lab Sample Code
 */
#ifndef ROSTER_H
#define ROSTER_H

// Class declaration for roster
namespace csen79 {
	// base data for the roster
	class Student {
	public:
		using ID_t = unsigned int;	// really should be a 7-digit unsigned int

		Student();
		Student(ID_t n, std::string fn, std::string ln);

		// getter for student ID
		ID_t getID() const {
			return n;
		}

		friend std::ostream& operator<<(std::ostream& os, const Student &st);

	private:
		ID_t n;
		std::string fn;
		std::string ln;
	};

	class Roster {
	public:
		Roster();

		using T = Student;
		static const int CAPACITY=30;

		bool insert(T &);
		void erase(Student::ID_t);

		T* begin(void);
		T* end(void);
		T* next(void);
		
	private:
		T students[CAPACITY];
		int size;
		int index;
	};
}
#endif // ROSTER_H
