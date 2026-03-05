#include "apc.h"
#include <stdlib.h>

void subtraction(Number *n1, Number *n2, Number *r)
{
    r->head = r->tail = NULL;

    /* Case 1: signs differ → convert to addition */
    if (n1->sign != n2->sign)
    {
        Number t;
        deep_copy(n2, &t);
        t.sign = -(t.sign);   // flip sign
        addition(n1, &t, r);
        free_list(&t.head);
        return;
    }

    /* Case 2: same sign → normal subtraction */

    int cmp = compare_numbers(n1, n2);

    if (cmp == 0)
    {
        insert_last(&r->head, &r->tail, 0);
        r->sign = 1;
        return;
    }

    Number big, small;
    deep_copy(n1, &big);
    deep_copy(n2, &small);

    /* Determine sign of result */
    if (cmp >= 0)
        r->sign = n1->sign;
    else
        r->sign = -(n1->sign);

    /* Ensure big = larger number */
    if (cmp < 0)
    {
        Number temp = big;
        big = small;
        small = temp;
    }

    int borrow = 0;
    Dlist *p = big.tail;
    Dlist *q = small.tail;

    while (p != NULL)
    {
        int x = p->data - borrow;
        int y = 0;

        if (q != NULL)
        {
            y = q->data;
            q = q->prev;
        }

        if (x < y)
        {
            x += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(&r->head, &r->tail, x - y);

        p = p->prev;
    }

    remove_leading_zeros(r);

    free_list(&big.head);
    free_list(&small.head);
}
