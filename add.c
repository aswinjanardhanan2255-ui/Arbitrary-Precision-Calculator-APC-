#include "apc.h"
#include <stdlib.h>

void addition(Number *n1, Number *n2, Number *r)
{
    /* clear old result */
    r->head = NULL;
    r->tail = NULL;

    /* -------- CASE 1: Same sign (normal addition) -------- */
    if (n1->sign == n2->sign)
    {
        r->sign = n1->sign;

        int carry = 0;
        Dlist *p = n1->tail;
        Dlist *q = n2->tail;

        while (p != NULL || q != NULL || carry != 0)
        {
            int a = 0, b = 0;

            if (p != NULL)
            {
                a = p->data;
                p = p->prev;
            }

            if (q != NULL)
            {
                b = q->data;
                q = q->prev;
            }

            int sum = a + b + carry;
            carry = sum / 10;

            insert_first(&r->head, &r->tail, sum % 10);
        }

        return;
    }

    /* -------- CASE 2: Signs differ → convert to subtraction -------- */
    /* 
       A + (-B) → A - B
       (-A) + B → B - A
    */

    /* compare ABSOLUTE values */
    Number a = *n1;
    Number b = *n2;
    a.sign = 1;
    b.sign = 1;

    int cmp = compare_numbers(&a, &b);

    Number *big, *small;

    if (cmp >= 0)
    {
        big = n1;
        small = n2;
        r->sign = n1->sign;
    }
    else
    {
        big = n2;
        small = n1;
        r->sign = n2->sign;
    }

    /* perform |big| - |small| */
    int borrow = 0;
    Dlist *p = big->tail;
    Dlist *q = small->tail;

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

    if (r->head == NULL)   // result is zero
    {
        insert_last(&r->head, &r->tail, 0);
        r->sign = 1;
    }
}


