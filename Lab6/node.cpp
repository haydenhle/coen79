// Name: Hayden Le
// Date: 2/13/25
// Lab 6: node.cpp

#include "node.h"
#include <cassert>    // Provides assert
#include <cstdlib>    // Provides NULL and size_t
#include <iostream>

using namespace std;

namespace coen79_lab6
{
    size_t list_length(const node* head_ptr)
    // Library facilities used: cstdlib
    {
	const node *cursor;
	size_t answer;

	answer = 0;
	for (cursor = head_ptr; cursor != NULL; cursor = cursor->link( ))
	    ++answer;

	return answer;
    }

    void list_head_insert(node*& head_ptr, const node::value_type& entry)
    {
    	head_ptr = new node(entry, head_ptr);
    }

    void list_insert(node* previous_ptr, const node::value_type& entry)
    {
    	node *insert_ptr;

    	insert_ptr = new node(entry, previous_ptr->link( ));
    	previous_ptr->set_link(insert_ptr);
    }

    node* list_search(node* head_ptr, const node::value_type& target)
    // Library facilities used: cstdlib
    {
    	node *cursor;

    	for (cursor = head_ptr; cursor != NULL; cursor = cursor->link( ))
    	    if (target == cursor->data( ))
        		return cursor;

    	return NULL;
    }

    const node* list_search(const node* head_ptr, const node::value_type& target)
    // Library facilities used: cstdlib
    {
    	const node *cursor;

    	for (cursor = head_ptr; cursor != NULL; cursor = cursor->link( ))
    	    if (target == cursor->data( ))
        		return cursor;

    	return NULL;
    }

    node* list_locate(node* head_ptr, size_t position)
    // Library facilities used: cassert, cstdlib
    {
    	node *cursor;
    	size_t i;

    	assert (0 < position);
    	cursor = head_ptr;
    	for (i = 1; (i < position) && (cursor != NULL); i++)
    	    cursor = cursor->link( );

    	return cursor;
    }

    const node* list_locate(const node* head_ptr, size_t position)
    // Library facilities used: cassert, cstdlib
    {
    	const node *cursor;
    	size_t i;

    	assert (0 < position);
    	cursor = head_ptr;
    	for (i = 1; (i < position) && (cursor != NULL); i++)
    	    cursor = cursor->link( );

    	return cursor;
    }

    void list_head_remove(node*& head_ptr)
    {
    	node *remove_ptr;

    	remove_ptr = head_ptr;
    	head_ptr = head_ptr->link( );
    	delete remove_ptr;
    }

    void list_remove(node* previous_ptr)
    {
    	node *remove_ptr;

    	remove_ptr = previous_ptr->link( );
    	previous_ptr->set_link( remove_ptr->link( ) );
    	delete remove_ptr;
    }

    void list_clear(node*& head_ptr)
    // Library facilities used: cstdlib
    {
    	while (head_ptr != NULL)
    	    list_head_remove(head_ptr);
    }

    void list_copy(const node* source_ptr, node*& head_ptr, node*& tail_ptr)
    // Library facilities used: cstdlib
    {
    	head_ptr = NULL;
    	tail_ptr = NULL;

    	// Handle the case of the empty list.
    	if (source_ptr == NULL)
    	    return;

    	// Make the head node for the newly created list, and put data in it.
    	list_head_insert(head_ptr, source_ptr->data( ));
    	tail_ptr = head_ptr;

    	// Copy the rest of the nodes one at a time, adding at the tail of new list.
    	source_ptr = source_ptr->link( );
    	while (source_ptr != NULL)
    	{
    	    list_insert(tail_ptr, source_ptr->data( ));
    	    tail_ptr = tail_ptr->link( );
    	    source_ptr = source_ptr->link( );
    	}
    }

	// 	create list from given head and tail 
    void list_piece(node* start_ptr, node* end_ptr, node*& head_ptr, node*& tail_ptr)
	{
		head_ptr = NULL;
		tail_ptr = NULL;

		// if nothing in between
		if (start_ptr == end_ptr || start_ptr == NULL)
		{
			return;
		}
		
		list_head_insert(head_ptr, start_ptr->data());
		tail_ptr = head_ptr;

		// iterate in between
		while (start_ptr->link() != end_ptr)
		{
			start_ptr = start_ptr->link();
			list_insert(tail_ptr, start_ptr->data());
			tail_ptr = tail_ptr->link();
		}
	}

	// return amount of times target appears in list
	size_t list_occurrences(node* head_ptr, const node::value_type& target)
	{
		node* temp = head_ptr;

		// if empty
		if(head_ptr == NULL) 
		{
			return 0;
		}

		// locate and increment count
		size_t count = 0;
		while(temp != NULL)
		{
			if(temp->data() == target) 
			{
				count++;
			}
			temp = temp->link();
		}
		return count;
	}

	// insert entry at position
	void list_insert_at(node*& head_ptr, const node::value_type& entry, size_t position)
	{
		assert(position > 0 && position <= list_length(head_ptr)+1);
		
		// if position is head
		if(position == 1)
		{
			list_head_insert(head_ptr,entry);
		}
		// locate position and add
		else 
		{
			list_insert(list_locate(head_ptr, position-1),entry);
		}
	}

	// remove node at position
	node::value_type list_remove_at(node*& head_ptr, size_t position)
	{
		node::value_type result;
		// if removing head
		if(position == 1)
		{
			result = head_ptr->data();
			list_head_remove(head_ptr);
			return result;
		}
		// locate and remove
		else 
		{
			result = list_locate(head_ptr,position-1)->data();
			list_remove(list_locate(head_ptr,position-1));
			return result;
		}
	}

	// return head pointer of copied list
	node* list_copy_segment(node* head_ptr, size_t start, size_t finish)
	{
		assert(1 <= start && start <= finish && finish <= list_length(head_ptr));

        node* newHead = NULL;
        node* newTail = NULL;

        // list piece from start to finish and return piece to newHead
        list_piece(list_locate(head_ptr, start), list_locate(head_ptr, finish+1), newHead, newTail);
        return newHead;
	}
    
	// print list
	void list_print (const node* head_ptr)
	{
        // iterate through
        while(head_ptr != NULL)
		{
            cout << head_ptr->data();
            // Add comma and space unless this is last value
            if(head_ptr->link() != NULL) 
			{
				cout << ", ";
			}
            head_ptr = head_ptr->link();
        }
        cout << endl;
    }

	// remove dupes
	void list_remove_dups(node* head_ptr)
	{
        node* pointer = head_ptr;
        node* duplicate = pointer;

        // iterate through
        while(pointer != NULL){
            duplicate = pointer;
            // iterate through duplicate
            while(duplicate->link() != NULL)
			{
                // remove duplicate if found
                if (pointer->data() == duplicate->link()->data())
				{ 
					list_remove(duplicate);
				}
				// keep iterating
                else 
				{
					duplicate = duplicate->link();
				}
            }
            pointer = pointer->link();
        }
    }

	// detect loop using floyd loop detection algorithm
	node* list_detect_loop (node* head_ptr)
	{
        node* slow = head_ptr;
        node* fast = head_ptr;

        // iterate by 1 if slow and 2 if fast until each loop found or reach end
        while(fast != NULL && fast->link() != NULL)
		{
            slow = slow->link();
            fast = fast->link()->link();
            if(slow == fast) break;
        }
        // if end without finding
        if (fast == NULL || fast->link() == NULL) 
		{
			return NULL;
		}
        slow = head_ptr;
        // iterate through until start of loop found
        while(slow != fast)
		{
            slow = slow->link();
            fast = fast->link();
        }
        return slow;
    }

}
