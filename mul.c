#include "apc.h"
#include <stdlib.h>

void multiplication(Number *n1, Number *n2, Number *res)
{
    res->head = res->tail = NULL;

    /* result starts at 0 */
    insert_first(&res->head, &res->tail, 0);

    Dlist *p2 = n2->tail;
    int shift = 0;

    while (p2 != NULL)
    {
        Number partial;
        partial.head = partial.tail = NULL;

        int carry = 0;
        Dlist *p1 = n1->tail;

        /* multiply digit of n2 with all digits of n1 */
        while (p1 != NULL)
        {
            int prod = p1->data * p2->data + carry;
            insert_first(&partial.head, &partial.tail, prod % 10);
            carry = prod / 10;
            p1 = p1->prev;
        }

        if (carry)
        {
            insert_first(&partial.head, &partial.tail, carry);
        }

        /* add zeros for place value */
        for (int i = 0; i < shift; i++)
        {
            insert_last(&partial.head, &partial.tail, 0);
        }

        /* add partial into result */
        Number temp;
        temp.head = temp.tail = NULL;

        addition(res, &partial, &temp);

        res->head = temp.head;
        res->tail = temp.tail;

        p2 = p2->prev;
        shift++;
    }

    remove_leading_zeros(res);

    /* FINAL SIGN FIX: prevent negative zero */
    if (res->head != NULL && res->head->data == 0)
    {
        res->sign = 1;        /* force positive */
    }
    else
    {
        res->sign = n1->sign * n2->sign;
    }
}
