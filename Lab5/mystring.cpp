// Name: Hayden Le
// Date: 2/6/25
// Lab5 - Mystring

#include <iostream>
#include <cassert>
#include "mystring.h"
#include <cstring>

using namespace std;

namespace coen79_lab5
{
	// create string with seq of chars from str
	string::string(const char str[ ])
	{
		// get length
		curr_len = strlen(str);
		alloc = curr_len + 1;
		chars = new char[alloc];
		strncpy(chars, str, alloc);
	}

	// create string with c and then null char
	string::string(char c)
	{
		curr_len = 1;
		alloc = curr_len + 1;
		chars = new char[alloc];
		chars[0] = c;
		chars[1] = '\0';
	}

	// create copy of str source
	string::string(const string& source)
	{
		curr_len = source.curr_len;
		alloc = source.alloc;
		chars = new char[source.curr_len];
		strncpy(chars, source.chars, source.curr_len);
	}

	// destructor string
	string::~string()
	{
		curr_len = 0;
		alloc = 0;
		delete[] chars;
	}

	// addend string to end of str
	void string::operator+=(const string& addend)
	{
		curr_len += addend.length();
		reserve(curr_len);
		strncat(chars, addend.chars, addend.length());
	}

	// addend char to end of str
	void string::operator+=(const char addend[])
	{
		curr_len += strlen(addend);
		reserve(curr_len);
		strncat(chars, addend, strlen(addend));
	}

	// addend single char to end of str
	void string::operator+=(char addend)
	{
		curr_len++;
		reserve(curr_len);
		chars[curr_len-1] = addend;
	}

	void string::reserve(size_t n)
	{
		char* temp = new char[n];
		if (chars != NULL)
		{
			strncpy(temp, chars, alloc);
			delete[] chars;
		}
		chars = temp;
	}

	// assign source to string
	string& string::operator=(const string& source)
	{
		this->dlt(0, curr_len);
		if (curr_len != source.curr_len)
		{
			alloc = source.alloc;
			reserve(alloc);
		}
		strncpy(chars, source.chars, source.curr_len);
		curr_len = source.curr_len;
		return *this;
	}

	// insert source str into string at given index
	void string::insert(const string& source, unsigned int position)
	{
		assert(position <= length());
		size_t total_len = curr_len + source.curr_len;
		if (alloc < total_len)
		{
			reserve(total_len);
		}
		for (int i = length(); i > position; i--)
		{
			chars[i] = chars[i-1];
		}
		for (int i = 0; i < source.length(); i++)
		{
			chars[position] = source.chars[i];
		}
		curr_len = total_len;
	}

	// deletes certain num of chars starting at pos
	void string::dlt(unsigned int position, unsigned int num)
	{
		assert((position + num) <= length());
		for (int i = position; i < length(); i++)
		{
			chars[i] = chars[i+num];
		}
		curr_len = curr_len - num;
	}

	// char in str starting at index replaced by char c
	void string::replace(char c, unsigned int position)
	{
		assert(position < length());
		chars[position] = c;
	}

	// chars in str replaced by source str at pos
	void string::replace(const string& source, unsigned int position)
	{
		assert((position + source.length()) <= length());
		int i;
		int j;
		for (i = position, j = 0; i < (position + source.length()); i++)
		{
			chars[i] = source[j++];
		}
	}



	// return char at specified index
	char string::operator[](size_t position) const
	{
		assert(position < length());
		return chars[position];
	}

	// return index of first char c in string
	int string::search(char c) const
	{
		for (int i = 0; i < length(); i++)
		{
			if (chars[i] == c)
			{
				return i;
			}
		}
		// if not found cancel
		return -1;
	}

	// return index of first substring found in string
	int string::search(const string& substring) const
	{
		// find where substring starts
		char *temp = strstr(chars, substring.chars);
		if (temp != NULL)
		{
			return temp[0] - chars[0];
		}
		return -1;
	}

	// return count of char c in string
	unsigned int string::count(char c) const
	{
		size_t count = 0;
		for (int i = 0; i < length(); i++)
		{
			if (chars[i] == c)
			{
				count++;
			}
		}
		return count; 
	}

	// return string s1+s2
	string operator +(const string& s1, const string& s2)
	{
		string temp;
		// reserve combined size
		temp.reserve(s1.length() + s2.length() + 1);
		temp += s1;
		temp += s2;
		return temp;
	}

	string operator +(const string& s1, const char addend[])
	{
		string temp;
		temp.reserve(s1.length() + strlen(addend) + 1);
		temp += s1;
		temp += addend;
		return temp;
	}

	// read string from istream ins and return new istream w/o whitespace
	std::istream& operator >>(std::istream& ins, string& target)
	{
		// create buffer
		char* buff = new char[100];

		// loop ignore whitespace
		while(ins && isspace(ins.peek()))
		{
			ins.ignore();
		}

		// write into buffer
		ins >> buff;
		target = string(buff);
		return ins;
	}

	// return ostream with chars from source
	std::ostream& operator <<(ostream& outs, const string& source)
	{
		outs << source.chars;
		return outs;
	}

	bool operator ==(const string& s1, const string& s2)
	{
		return (strcmp(s1.chars, s2.chars) == 0);
	}

   	bool operator !=(const string& s1, const string& s2)
	{ 
		return (strcmp(s1.chars, s2.chars) != 0); 
	}

	bool operator > (const string& s1, const string& s2)                
	{ 
		return (strcmp(s1.chars, s2.chars) > 0); 
	}

	bool operator < (const string& s1, const string& s2)               
	{ 
		return (strcmp(s1.chars, s2.chars) < 0); 
	}

	bool operator >=(const string& s1, const string& s2)                
	{ 
		return ((s1 > s2) || (s1 == s2)); 
	}                   

	bool operator <=(const string& s1, const string& s2)                
	{ 
		return ((s1 < s2) || (s1 == s2)); 
	}
}

