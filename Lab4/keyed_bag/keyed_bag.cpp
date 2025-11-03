// Name: Hayden Le
// Lab4 - keyed_bag.cpp
// 1/30/25

#include <iostream>
#include <cassert>
#include <cstdlib>      
#include <cmath>

#include "keyed_bag.h"

using namespace std;

namespace coen79_lab4
{
	// constructor
	keyed_bag::keyed_bag() 
	{
		for (int i = 0; i < CAPACITY; i++)
		{
			keys[i] = '\0';
			data[i] = 0;
		}
		used = 0;
	}

	// empties all bags
	void keyed_bag::erase()
	{
		for (int i = 0; i < used; i++)
		{
			keys[i] = '\0';
			data[i] = 0;
		}
		used = 0;
	}
	
	//empties certain bag @ key
	bool keyed_bag::erase(const key_type& key)
	{
		assert(used > 0);
		for (int i = 0; i < used; i++)
		{
			if (keys[i] == key)
			{
				for (int j = i; j < used-1; j++)
				{
					keys[j] = keys[j+1];
					data[j] = data[j+1];
				}
				used--;
				return true;
			}
		}
		return false;
	}

	// insert data @ key
	void keyed_bag::insert(const value_type& entry, const key_type& key)
	{
		assert((size() < CAPACITY) && (has_key(key) == false));     
		keys[used] = key;                           
		data[used] = entry;                         
		used++;
	}

	// add to bag
	void keyed_bag::operator+=(const keyed_bag& addend) 
	{
        	assert(size() + addend.size() <= CAPACITY);                 
		for(int i = 0; i < addend.used; i++) 
		{
            		if( !has_key(addend.keys[i]) ) 
			{
                		keys[used] = addend.keys[i];
                		data[used] = addend.data[i];
                		used++;
            		}
        	}
    	}

	// return true if key exists
	bool keyed_bag::has_key(const key_type& key) const 
	{
        	for(int i = 0; i < used; i++) 
		{
            		if(keys[i] == key) 
			{
                		return true;       
	    		}
        	}
        	return false;                             
    	}

	// return data of key
	keyed_bag::value_type keyed_bag::get(const key_type& key) const
	{
		assert(has_key(key));
		for(int i = 0; i < used; i++)
		{
			if (keys[i] == key)
			{
				return data[i];
			}
		}
		return -1;
	}

	// return # of items in bag
	keyed_bag::size_type keyed_bag::size() const 
	{
        	return used;
    	}

	// return count of target item 
	keyed_bag::size_type keyed_bag::count(const value_type& target) const 
	{
        	size_type count = 0;
        	for(int i = 0; i < used; i++) 
		{
            		if(data[i] == target) 
			{
                		count++;
            		}
        	}
        	return count;
    	}

	// check if dupe key in other bag
	bool keyed_bag::hasDuplicateKey(const keyed_bag& otherBag) const 
	{
        	for(int i = 0; i < otherBag.used; ++i) 
		{   
			if( has_key(otherBag.keys[i]) ) 
			{    
                		return true; 
	    		}
        	}
       		return false;
    	}

	// return bag union b1 and b2
	keyed_bag operator+(const keyed_bag& b1, const keyed_bag& b2) 
	{
        	assert((b1.size()+b2.size()) <= keyed_bag::CAPACITY); 
		keyed_bag temp;
		temp += b1;                            
		temp += b2;                                
		return temp;                             
    	}
}
