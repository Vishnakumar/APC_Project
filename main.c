/* main.c - APC Project */
#include "apc.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Check if string contains only digits */
int is_all_digits(const char *s) {
    if (!s || *s == '\0') return 0;
    while (*s) {
        if (!isdigit((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <operand1> <operator> <operand2>\n", argv[0]);
        printf("Operator must be one of: + - x X /\n");
        return 1;
    }

    const char *op1s = argv[1];
    const char *ops  = argv[2];
    const char *op2s = argv[3];

    /* Validate operands */
    if (!is_all_digits(op1s) || !is_all_digits(op2s)) {
        printf("Operands must be digits only (no signs, no decimals)\n");
        return 1;
    }

    /* Validate operator length */
    if (!ops || strlen(ops) != 1) {
        printf("Operator must be one of: + - x X /\n");
        return 1;
    }

    char op = ops[0];
    if (op != '+' && op != '-' && op != '/' && op != 'x' && op != 'X') {
        printf("Invalid operator: use + - x X /\n");
        return 1;
    }

    /* Initialize lists */
    Dlist *h1 = NULL, *t1 = NULL, *h2 = NULL, *t2 = NULL;
    Dlist *Rh = NULL, *Rt = NULL;
    Dlist *Qh = NULL, *Qt = NULL;
    Dlist *Remh = NULL, *Remt = NULL;

    /* Convert operands to linked lists */
    if (digit_to_list(op1s, &h1, &t1) == FAILURE ||
        digit_to_list(op2s, &h2, &t2) == FAILURE) {
        printf("Failed to convert digits to lists\n");
        return 1;
    }

    int rc = FAILURE;

    /* Perform operation */
    switch (op) {
        case '+':
            rc = addition(&h1, &t1, &h2, &t2, &Rh, &Rt);
            if (rc == SUCCESS) { 
                printf("Result: "); 
                print_list(Rh); 
                printf("\n"); 
            }
            break;

        case '-': {
            int cmp = compare_lists(h1, h2);
            rc = subtraction(&h1, &t1, &h2, &t2, &Rh, &Rt);
            if (rc == SUCCESS) {
                if (cmp < 0) printf("Result: -");
                print_list(Rh);
                printf("\n");
            }
            break;
        }

        case 'x':
        case 'X':
            rc = multiplication(&h1, &t1, &h2, &t2, &Rh, &Rt);
            if (rc == SUCCESS) { 
                printf("Result: "); 
                print_list(Rh); 
                printf("\n"); 
            }
            break;

        case '/':
            rc = division(&h1, &t1, &h2, &t2, &Qh, &Qt, &Remh, &Remt);
            if (rc == SUCCESS) { 
                printf("Quotient: "); print_list(Qh); printf("\n");
                printf("Remainder: "); print_list(Remh); printf("\n");
            }
            break;

        default:
            printf("Invalid operator: use + - x X /\n");
    }

    /* Free all lists */
    free_list(h1);
    free_list(h2);
    free_list(Rh);
    free_list(Qh);
    free_list(Remh);

    return (rc == SUCCESS) ? 0 : 1;
}
