#include "apc.h"
#include <stdio.h>
/* subtraction: result = op1 - op2. If op1 < op2, the result will be negative: returns SUCCESS and sets sign by
   printing negative sign later in main. We'll return SUCCESS always unless memory fails. */
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
                Dlist **R_head, Dlist **R_tail)
{
    if (!head1 || !head2 || !R_head || !R_tail) return FAILURE;

    /* determine sign: we want larger - smaller */
    int cmp = compare_lists(*head1, *head2);
    int negative = 0;
    Dlist *a_h = NULL, *a_t = NULL, *b_h = NULL, *b_t = NULL;
    if (cmp == 0) {
        /* equal => zero */
        *R_head = *R_tail = NULL;
        if (append_digit(R_head, R_tail, 0) == FAILURE) return FAILURE;
        return SUCCESS;
    } else if (cmp > 0) {
        /* op1 > op2: a = op1, b = op2 */
        a_h = *head1; a_t = *tail1;
        b_h = *head2; b_t = *tail2;
        negative = 0;
    } else {
        /* op1 < op2: result negative: compute op2 - op1 */
        a_h = *head2; a_t = *tail2;
        b_h = *head1; b_t = *tail1;
        negative = 1;
    }

    *R_head = *R_tail = NULL;
    int borrow = 0;
    Dlist *t1 = a_t;
    Dlist *t2 = b_t;
    while (t1 != NULL || t2 != NULL) {
        int d1 = 0, d2 = 0;
        if (t1) { d1 = t1->data; t1 = t1->prev; }
        if (t2) { d2 = t2->data; t2 = t2->prev; }
        d1 -= borrow;
        if (d1 < d2) {
            d1 += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        int diff = d1 - d2;
        if (append_digit(R_head, R_tail, diff) == FAILURE) return FAILURE;
    }

    /* result currently reversed (LSD-first). Reverse to get MSD-first */
    Dlist *cur = *R_head, *tmp = NULL;
    while (cur) {
        tmp = cur->prev;
        cur->prev = cur->next;
        cur->next = tmp;
        cur = cur->prev;
    }
    tmp = *R_head;
    *R_head = *R_tail;
    *R_tail = tmp;

    /* trim leading zeros */
    trim_leading_zeros(R_head, R_tail);

    /* If negative, we can signal by keeping a special node? We'll let caller print '-' if op1 < op2.
       For now, return SUCCESS and user can detect sign by comparing inputs before calling subtraction. */
    return SUCCESS;
}