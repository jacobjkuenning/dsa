#include "merge_sort.h"
#include "stdio.h"

void merge_sort(llist* list, int (*cmp) (llist_n* a, llist_n* b)){
    list->head = merge_sort_rec(list->head, list->size, cmp);
    llist_n* ptr = list->head;

    // walk list to find tail
    while (ptr && ptr->next){
        ptr = ptr->next;
    }
    list->tail = ptr;
}
    
llist_n* merge_sort_rec(llist_n* node, int size, int (*cmp) (llist_n* a, llist_n* b)){
    if (size == 1) { // base case
        node->next = NULL;
        node->prev = NULL;
        return node; 
    }
     
    // if at least 2 nodes
    llist_n* left = node;
    int left_size = size / 2; // size of left sublist
    int right_size = size - left_size; // size of right sublist
    for (int i = 0; i < left_size - 1; i++) { // traverse to last node of left sublist
        node = node->next;
    }
    llist_n* right = node->next; // break up lists
    right->prev->next = NULL; // sever the two lists
    right->prev = NULL;
 
    left = merge_sort_rec(left, left_size, cmp);
    right = merge_sort_rec(right, right_size, cmp);

    llist_n dummy;
    dummy.next = NULL;
    dummy.prev = NULL;

    // put together sublists
    llist_n* ptr = &dummy;
    while (left && right){
        if (cmp(left, right) < 0){
            ptr->next = left;
            left->prev = ptr;
            left = left->next;
        } else {
            ptr->next = right;
            right->prev = ptr;
            right = right->next;
        }
        ptr = ptr->next;
    }

    // handle remainder
    llist_n* remainder = NULL;
    if (left) remainder = left;
    else if (right) remainder = right;

    if (remainder){
        remainder->prev = ptr;
        ptr->next = remainder;
    }

    ptr = dummy.next;
    ptr->prev = NULL;
    return ptr;
}
