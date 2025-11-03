//FILE: sequence.cpp
//CLASS IMPLEMENTED: sequence (see sequence.h for documentation)
//
//
//  COEN 79
//  --- Behnam Dezfouli, COEN, SCU ---
//
//
//INVARIANT for the sequence class
//  1. The number of items in the sequence is stored in the member variable "many_nodes"
//
//  2. For an empty sequence, we do not care what is stored in any of data and head_ptr
//      and tail_ptr point to NULL; for a non-empty sequence, the items stored in the
//      sequence can be accessed using head_ptr and tail_ptr and we don't care what is
//      stored in the rest of the data.
//
//  3. If there is a current item, then it lies in *cursor; if there is no
//     current item, then cursor* equals NULL.
//
//  4. If there is a previous item, then it lies in precursor*.  If there is no previous
//       item, then precursor equals NULL.


#include <iostream>
#include <algorithm> //provides copy function
#include <cassert> //for assert function
#include "sequence.h" //header file for class
#include "node.h" // provides node class
#include "node.cpp"

using namespace std; //For copy function

namespace coen79_lab6
{
    // Default private member variable initialization function.
    void sequence::init()
    {
        //Initializing pointers to NULL
        head_ptr = NULL;
        tail_ptr = NULL;
        cursor = NULL;
        precursor = NULL;
        //Initializiing many_nodes (or our counter) to 0
        many_nodes = 0;
    }

    //CONSTRUCTOR IMPLEMENTATION for default constructor
    sequence::sequence()
    {
        init();
    }

    //Copy Constructor
    sequence :: sequence(const sequence& source)
    {
        init();
        *this = source;
    }

    // destructor
    sequence::~sequence()
    {
        list_clear(head_ptr);
        init();
    }

    // cursor is first element
    void sequence::start()
    {
        precursor = NULL;
        cursor = head_ptr;
    }
    
    // cursor is last element
    void sequence::end()
    {
        cursor = tail_ptr;

        // if only 1 element
        if (head_ptr == tail_ptr)
        {
            precursor = NULL;
        }
        else
        {
            precursor = list_locate(head_ptr, many_nodes-1);
        }
    }

    // current is next node
    void sequence::advance()
    {
        // check if next isn't last item
        assert(is_item());
        precursor = cursor;
        cursor = cursor->link();
    }

    // insert before curr
    void sequence::insert(const value_type& entry)
    {
        // if cursor and precursor are valid for list_insert()
        if(is_item() && precursor != NULL)
        {
            list_insert(precursor, entry);
            cursor = precursor->link();
        } 
        // if not pointing to anything valid
        else 
        {
            list_head_insert(head_ptr, entry);
            cursor = head_ptr;
            precursor = NULL;
            if(tail_ptr == NULL)
            {
                tail_ptr = head_ptr;
            }
        }
        many_nodes++;
    }

    // insert after curr
    void sequence::attach(const value_type& entry)
    {
        // if empty
        if(head_ptr == NULL) 
        {
            insert(entry);
        }
        // If cursor is invalid
        else if(!is_item())
        {
            // insert entry
            list_insert(tail_ptr, entry);

            // advance and increment
            precursor = tail_ptr;
            tail_ptr = cursor = tail_ptr->link();
            many_nodes++;
        }
        // attach after cursor
        else
        {
            // insert entry
            list_insert(cursor, entry);

            //advance and increment
            precursor = cursor;
            cursor = cursor->link();
            if(cursor->link() == NULL)
            {
                tail_ptr = cursor;
            }
            many_nodes++;
        }
    }

    void sequence::operator =(const sequence& source)
    {
        // copy source
        list_copy(source.head_ptr,head_ptr,tail_ptr);
        // go to beginning of what we copied
        start();

        node* temp = source.head_ptr;

        // fix cursors
        while(temp != source.cursor){            
            advance();
            temp = temp->link();
        }
        many_nodes = source.many_nodes;
    }

    // remove node at curr
    void sequence::remove_current()
    {
        assert(is_item());
        
        // if head
        if(cursor == head_ptr)
        {
            if(head_ptr == tail_ptr)
            {
                list_head_remove(head_ptr);
                init();
                return;
            }
            // remove head
            list_head_remove(head_ptr);
            cursor = head_ptr;
            precursor = NULL;
            many_nodes--;
            return;
        }

        // if tail
        if(cursor == tail_ptr)
        {
            list_remove(precursor);
            tail_ptr = precursor;
            cursor = NULL;
            many_nodes--;
            return;
        }
        cursor = cursor->link();
        list_remove(precursor);
        many_nodes--;
        return;
    }

    // return # items
    sequence::size_type sequence::size() const 
    {
        return many_nodes;
    }

    // return if cursor points to valid item
    bool sequence::is_item( ) const
    {
        return !(cursor == NULL);
    }

    // return value of node at cursor
    sequence::value_type sequence::current() const
    {
        assert(is_item());
        return cursor->data();
    }
}
