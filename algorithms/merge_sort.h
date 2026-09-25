#pragma once
    
#include "../data-structures/llist.h"

// sort linked list using the merge sort algorithm. void
void merge_sort(llist* list, int (*cmp) (llist_n* a, llist_n* b));

// recursive helper function for merge sort
llist_n* merge_sort_rec(llist_n* node, int size, int (*cmp) (llist_n* a, llist_n* b));

// helper function for the merge_sort function, sort and return the two sublists starting at left and right
llist_n* merge_sublists(llist_n* left, llist_n* right);
