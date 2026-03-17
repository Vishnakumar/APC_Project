/* Header Files */
#include <stdio.h>
#include "apc.h"

/* Division */
/* division: long division. quotient Q and remainder R produced (both MSD->LSD).
   Algorithm: iterate dividend digits from head, build current, find how many times divisor fits (0..9),
   subtract that many times (<=9 subtractions per digit). */
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **Q_head, Dlist **Q_tail,
             Dlist **R_head, Dlist **R_tail)
{
    if (!head1 || !head2 || !Q_head || !Q_tail || !R_head || !R_tail) return FAILURE;
    *Q_head = *Q_tail = NULL;
    *R_head = *R_tail = NULL;

    /* divisor == 0 ? */
    if ((*head2)->data == 0 && (*head2)->next == NULL) {
        fprintf(stderr, "Error: division by zero\n");
        return FAILURE;
    }

    /* If dividend < divisor => quotient 0, remainder = dividend */
    if (compare_lists(*head1, *head2) < 0) {
        append_digit(Q_head, Q_tail, 0);
        /* remainder = copy of dividend */
        Dlist *t;
        for (t = *head1; t; t = t->next) append_digit(R_head, R_tail, t->data);
        return SUCCESS;
    }

    /* iterate over dividend digits building current partial dividend */
    Dlist *cur_div_h = NULL, *cur_div_t = NULL;
    Dlist *dptr = *head1;
    while (dptr) {
        /* bring down next digit: append to cur_div */
        if (append_digit(&cur_div_h, &cur_div_t, dptr->data) == FAILURE) return FAILURE;
        trim_leading_zeros(&cur_div_h, &cur_div_t);
        /* find quotient digit q (0..9) for this step */
        int qdigit = 0;
        /* while cur_div >= divisor, subtract and increment qdigit (max 9 times) */
        while (compare_lists(cur_div_h, *head2) >= 0) {
            /* cur_div = cur_div - divisor */
            Dlist *tmp_rh = NULL, *tmp_rt = NULL;
            /* subtraction expects biggest-first; since cur_div >= divisor, call subtraction accordingly */
            if (subtraction(&cur_div_h, &cur_div_t, head2, tail2, &tmp_rh, &tmp_rt) == FAILURE) return FAILURE;
            /* free old cur_div and replace */
            free_list(cur_div_h);
            cur_div_h = tmp_rh;
            cur_div_t = tmp_rt;
            trim_leading_zeros(&cur_div_h, &cur_div_t);
            qdigit++;
            if (qdigit == 10) break; /* safety */
        }
        /* append qdigit to quotient */
        if (append_digit(Q_head, Q_tail, qdigit) == FAILURE) return FAILURE;
        dptr = dptr->next;
    }

    /* remainder = cur_div */
    if (cur_div_h == NULL) {
        append_digit(R_head, R_tail, 0);
    } else {
        *R_head = cur_div_h;
        *R_tail = cur_div_t;
    }

    trim_leading_zeros(Q_head, Q_tail);
    trim_leading_zeros(R_head, R_tail);

    return SUCCESS;
}