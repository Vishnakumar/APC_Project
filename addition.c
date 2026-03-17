#include "apc.h"
#include <stdio.h>
#include <stdlib.h>

/* addition: R = op1 + op2 */
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **R_head, Dlist **R_tail) {
    
    if (!head1 || !head2 || !R_head || !R_tail) return FAILURE;
    
    Dlist *t1 = *tail1;
    Dlist *t2 = *tail2;
    *R_head = *R_tail = NULL;
    
    int carry = 0;
    while (t1 != NULL || t2 != NULL || carry) {
        int sum = carry;
        if (t1) { sum += t1->data; t1 = t1->prev; }
        if (t2) { sum += t2->data; t2 = t2->prev; }
        carry = sum / 10;
        sum %= 10;
        /* we build result from tail (LSD) to head by appending at tail */
        if (append_digit(R_head, R_tail, sum) == FAILURE) return FAILURE;
    }
    /* result currently LSD-first at tail; but append_digit kept msd->head order correct:
       since we appended digits from LSD to tail, the list currently is LSD-as-MSD? Wait:
       Explanation: We append digits in the order we compute them (LSD first). That means
       the list built has head = LSD ... tail = MSD, i.e. reversed. To keep consistent representation
       (head -> MSD), we must reverse the result list now.
    */
    /* Reverse result list so head->MSD */
    /* Reverse in-place */
    Dlist *cur = *R_head, *tmp = NULL;
    while (cur) {
        tmp = cur->prev;
        cur->prev = cur->next;
        cur->next = tmp;
        cur = cur->prev;
    }
    /* swap head and tail */
    tmp = *R_head;
    *R_head = *R_tail;
    *R_tail = tmp;
    return SUCCESS;
}