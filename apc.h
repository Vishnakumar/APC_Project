#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE 1

typedef struct Dlist {
    int data;               /* single digit 0..9 */
    struct Dlist *prev;     /* previous (towards MSD) */
    struct Dlist *next;     /* next (towards LSD) */
} Dlist;

/* utilities */
Dlist *create_node(int digit);
int append_digit(Dlist **head, Dlist **tail, int digit); /* append at tail (LSD) */
void trim_leading_zeros(Dlist **head, Dlist **tail);
int compare_lists(Dlist *h1, Dlist *h2); /* 1 if h1>h2, 0 if equal, -1 if h1<h2 */

/* conversions */
int digit_to_list(const char *num, Dlist **head, Dlist **tail);

/* core ops */
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **R_head, Dlist **R_tail);

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **R_head, Dlist **R_tail); /* result = head1 - head2 (may be negative) */

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **R_head, Dlist **R_tail);

int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **Q_head, Dlist **Q_tail,    /* quotient */
             Dlist **R_head, Dlist **R_tail);   /* remainder (optional) */

/* helper multiplication / subtraction used internally */
int multiply_by_digit(Dlist *h, Dlist **res_h, Dlist **res_t, int digit);
int add_lists_to(Dlist **dest_h, Dlist **dest_t, Dlist *add_h, Dlist *add_t);

/* printing / freeing */
void print_list(Dlist *head);
void free_list(Dlist *head);

#endif /* APC_H */
