#ifndef APC_H
#define APC_H

typedef struct node {
    struct node *prev;
    int data;
    struct node *next;
} Dlist;

typedef struct {
    Dlist *head;
    Dlist *tail;
    int sign; 
} Number;

/* DLL helpers */
int insert_last(Dlist **head, Dlist **tail, int data);
int insert_first(Dlist **head, Dlist **tail, int data);
void free_list(Dlist **head);
void deep_copy(Number *src, Number *dest);


/* Building number */
void build_number(Number *num, char *str);
void print_number(Number *num);
int compare_numbers(Number *n1, Number *n2);
void remove_leading_zeros(Number *n);

/* Operations */
void addition(Number *n1, Number *n2, Number *res);
void subtraction(Number *n1, Number *n2, Number *res);
void multiplication(Number *n1, Number *n2, Number *res);
void division(Number *n1, Number *n2, Number *res); // quotient only

#endif
