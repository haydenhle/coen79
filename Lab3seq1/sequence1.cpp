// Name: HaydenLe
// Lab3
// Sequence Lab

#include "sequence1.h"
#include <assert.h>
#include <cmath>

using namespace coen79_lab3;

namespace coen79_lab3
{
	sequence::sequence()
	{
		this->used = 0;
		this-> current_i = 0;
	}

	void sequence::start()
	{
		current_i = 0;
	}

	void sequence::end()
	{
		current_i = used - 1;
	}

	void sequence::last()
	{
		current_i = CAPACITY - 1;
	}

	void sequence::advance()
	{
		if (is_item() && current_i != used)
		{
			current_i++;
		}
	}

	void sequence::retreat()
	{
		if (is_item() && current_i != 0)
		{
			current_i--;
		}
	}

	void sequence::insert(const value_type& entry)
	{
		if (size() < CAPACITY)
		{
			if (!is_item())
			{
				current_i = 0;
			}
			for (size_type i = used; i > current_i; i--)
			{
				data[i] = data[i-1];
			}
			data[current_i] = entry;
			used++;
		}
	}

	void sequence::attach(const value_type& entry)
	{
		if (size() < CAPACITY) 
		{
            		if (!is_item()) 
			{
                		data[used] = entry;
                		current_i = used;
                		used++;
            		}
            	else
		{
                	for(size_type i =used; i>current_i; i--) 
			{
                    		data[i] = data[i-1];
                	}
                	data[current_i + 1] = entry;
                	current_i++;
                	used++;
            	}
        	}
	}

	void sequence::remove_current()
	{
		if (is_item())
		{
			for (size_type i = current_i; i < used - 1; i++)
			{
				data[i] = data[i+1];
			}
			used--;
		}
	}

	void sequence::insert_front(const value_type& entry)
	{
		if (size() < CAPACITY)
		{
			for (size_type i = used; i > 0; i--)
			{
				data[i+1] = data[i];
			}
			data[0] = entry;
			used++;
		}
	}

	void sequence::attach_back(const value_type& entry)
	{
		if (size() < CAPACITY)
		{
			data[used] = entry;
			current_i = used;
			used++;
		}
	}

	void sequence::remove_front()
	{
		if (is_item())
		{
			for (size_type i = 0; i < used; i++)
			{
				data[i] = data[i+1];
			}
			data[used] = 0;
			used--;
		}
	}

	sequence::size_type sequence::size() const
	{
        	return used;
    	}

	bool sequence::is_item( ) const
	{
		if (current_i < used)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	sequence::value_type sequence::current() const
	{
        	assert(is_item());
        	return data[current_i];
    	}

	sequence::value_type sequence::operator[](int index) const
	{
		assert(index < used);
		return data[index];
	}

	double sequence::mean() const
	{
		double sum = 0.0;
		for (int i = 0; i < used; i++)
		{
			sum += data[i];
		}
		return sum / used;
	}

	double sequence::standardDeviation() const
	{
		double stddev = 0.0;
        	for(int i = 0; i < used; ++i) 
		{
            		stddev += pow(data[i] - mean(), 2);
        	}
        	return sqrt(stddev/used); 		
	}

	sequence operator+(const sequence& lhs, const sequence& rhs)
	{
        	assert((lhs.size() + rhs.size()) <= sequence::CAPACITY);
        	sequence(tmp);
        	tmp += lhs;
        	tmp += rhs;
        	return tmp;
    	}

	void sequence::operator +=(const sequence& rhs)
	{
		assert(size() + rhs.size() <CAPACITY);
		std::copy(rhs.data, rhs.data + rhs.used, data + used);
		used += rhs.used;
        	current_i = used-1;
	}

	sequence::value_type summation(const sequence& s) 
	{
        	double sum = 0.0;
        	for(int i = 0; i < s.size(); ++i) 
		{
            		sum += s[i];
        	}
        	return sum;
    	}   
	
}
