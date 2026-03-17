#include "apc.h"
#include <stdio.h>
#include <stdlib.h>


/* create node */
Dlist *create_node(int digit) {
    Dlist *n = malloc(sizeof(Dlist));
    if (!n) return NULL;
    n->data = digit;
    n->prev = n->next = NULL;
    return n;
}

/* append at tail (LSD side). head/tail may be NULL initially */
int append_digit(Dlist **head, Dlist **tail, int digit) {
    Dlist *n = create_node(digit);
    if (!n) return FAILURE;
    if (*head == NULL) {
        *head = *tail = n;
    } else {
        n->prev = *tail;
        (*tail)->next = n;
        *tail = n;
    }
    return SUCCESS;
}

/* remove leading zeros (MSD side) - keep single zero if value is 0 */
void trim_leading_zeros(Dlist **head, Dlist **tail) {
    if (!head || !*head) return;
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL) {
        Dlist *tmp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(tmp);
    }
    if (*head == NULL) *tail = NULL;
    else {
        Dlist *t = *head;
        while (t->next) t = t->next;
        *tail = t;
    }
}

/* compare lists as numbers: return 1 if h1>h2, 0 if equal, -1 if h1<h2 */
int compare_lists(Dlist *h1, Dlist *h2) {
    if (!h1 && !h2) return 0;
    /* compute lengths */
    int len1 = 0, len2 = 0;
    Dlist *t;
    for (t = h1; t; t = t->next) len1++;
    for (t = h2; t; t = t->next) len2++;
    if (len1 > len2) return 1;
    if (len1 < len2) return -1;
    /* same length: compare digit-by-digit from head */
    while (h1 && h2) {
        if (h1->data > h2->data) return 1;
        if (h1->data < h2->data) return -1;
        h1 = h1->next;
        h2 = h2->next;
    }
    return 0;
}

/* convert numeric string (digits only) to list; head->MSD ... tail->LSD */
int digit_to_list(const char *num, Dlist **head, Dlist **tail) {
    if (!num) return FAILURE;
    *head = *tail = NULL;
    while (*num) {
        if (*num < '0' || *num > '9') return FAILURE;
        if (append_digit(head, tail, *num - '0') == FAILURE) return FAILURE;
        num++;
    }
    if (*head == NULL) { /* empty string => zero */
        if (append_digit(head, tail, 0) == FAILURE) return FAILURE;
    }
    return SUCCESS;
}


/* print from head (MSD -> LSD) */
void print_list(Dlist *head) {
    if (!head) { printf("0"); return; }
    Dlist *t = head;
    while (t) {
        printf("%d", t->data);
        t = t->next;
    }
}



/* free entire list given head */
void free_list(Dlist *head) {
    while (head) {
        Dlist *tmp = head;
        head = head->next;
        free(tmp);
    }
}