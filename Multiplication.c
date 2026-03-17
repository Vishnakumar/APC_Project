#include "apc.h"
#include <stdio.h>
#include <stdlib.h>

/* multiply list h by single digit (0..9) -> res (fresh list). res will be MSD->LSD */
int multiply_by_digit(Dlist *h, Dlist **res_h, Dlist **res_t, int digit) {
    if (!res_h || !res_t) return FAILURE;
    *res_h = *res_t = NULL;
    if (digit == 0) {
        if (append_digit(res_h, res_t, 0) == FAILURE) return FAILURE;
        return SUCCESS;
    }
    int carry = 0;
    
    /* multiply from tail (LSD) */
    Dlist *t = h;
    
    while (t && t->next) t = t->next;
    /* we'll append digits computed (LSD first), then reverse as earlier */
    
    while (t) {
        int prod = t->data * digit + carry;
        carry = prod / 10;
        int d = prod % 10;
        if (append_digit(res_h, res_t, d) == FAILURE) return FAILURE;
        t = t->prev;
    }
    while (carry) {
        if (append_digit(res_h, res_t, carry % 10) == FAILURE) return FAILURE;
        carry /= 10;
    }
    /* reverse res to MSD-first */
    Dlist *cur = *res_h, *tmp = NULL;
    while (cur) {
        tmp = cur->prev;
        cur->prev = cur->next;
        cur->next = tmp;
        cur = cur->prev;
    }
    tmp = *res_h;
    *res_h = *res_t;
    *res_t = tmp;
    return SUCCESS;
}

/* add lists add_h to dest (dest += add). dest and add are MSD->LSD */
int add_lists_to(Dlist **dest_h, Dlist **dest_t, Dlist *add_h, Dlist *add_t) {
    /* perform dest = dest + add; produce new list into temp and swap */
    Dlist *temp_res_h = NULL, *temp_res_t = NULL;
    if (addition(dest_h, dest_t, &add_h, &add_t, &temp_res_h, &temp_res_t) == FAILURE) return FAILURE;
    /* free old dest */
    free_list(*dest_h);
    *dest_h = temp_res_h;
    *dest_t = temp_res_t;
    return SUCCESS;
}

/* multiplication: grade-school method */
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **R_head, Dlist **R_tail){
    if (!head1 || !head2 || !R_head || !R_tail) return FAILURE;
    *R_head = *R_tail = NULL;
    /* if any operand is zero -> result zero */
    if ((*head1)->data == 0 && (*head1)->next == NULL) { append_digit(R_head, R_tail, 0); return SUCCESS; }
    if ((*head2)->data == 0 && (*head2)->next == NULL) { append_digit(R_head, R_tail, 0); return SUCCESS; }

    /* iterate second operand from tail (LSD) and generate partials */
    Dlist *t2 = *tail2;
    int zeros = 0; /* number of zeros to append (shift) at tail of partial */
    while (t2) {
        Dlist *partial_h = NULL, *partial_t = NULL;
        if (multiply_by_digit(*head1, &partial_h, &partial_t, t2->data) == FAILURE) return FAILURE;
        /* append zeros at end (LSD side) for place value: easiest is to append digits '0' to tail */
        for (int i = 0; i < zeros; ++i) {
            if (append_digit(&partial_h, &partial_t, 0) == FAILURE) return FAILURE;
        }
        /* add partial to R (R += partial) */
        if (*R_head == NULL) {
            /* first partial becomes result */
            *R_head = partial_h;
            *R_tail = partial_t;
        } else {
            if (add_lists_to(R_head, R_tail, partial_h, partial_t) == FAILURE) return FAILURE;
            free_list(partial_h); /* add_lists_to created a new result and freed old dest; partial freed separately */
        }
        /* move to next digit */
        zeros++;
        t2 = t2->prev;
    }
    trim_leading_zeros(R_head, R_tail);
    return SUCCESS;
}