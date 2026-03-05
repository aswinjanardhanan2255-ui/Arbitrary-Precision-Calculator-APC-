#include <stdio.h>
#include <stdlib.h>
#include "apc.h"

void deep_copy(Number *src, Number *dest)
{
    dest->head = dest->tail = NULL;
    dest->sign = src->sign;

    Dlist *t = src->head;
    while (t)
    {
        insert_last(&dest->head, &dest->tail, t->data);
        t = t->next;
    }
}

void int_to_Number(int num, Number *r)
{
    r->head = r->tail = NULL;

    if (num == 0) 
    {
        insert_last(&r->head, &r->tail, 0);
        return;
    }

    int digit[20];
    int i = 0;

    while (num > 0)
    {
        digit[i++] = num % 10;
        num /= 10;
    }

    while (--i >= 0)
        insert_last(&r->head, &r->tail, digit[i]);
}

void division(Number *n1, Number *n2, Number *r)
{
    r->head = r->tail = NULL;

    if (n2->head == NULL || (n2->head->data == 0 && n2->head == n2->tail))
    {
        printf("Error: Division by zero\n");
        return;
    }

    r->sign = n1->sign * n2->sign;

    Number dividend, divisor;
    deep_copy(n1, &dividend);
    deep_copy(n2, &divisor);

    dividend.sign = 1;
    divisor.sign = 1;

    int count = 0;

    while (compare_numbers(&dividend, &divisor) >= 0)
    {
        Number temp;
        subtraction(&dividend, &divisor, &temp);

        free_list(&dividend.head);
        dividend = temp;  // SAFE shallow copy (temp has its own DLL)

        count++;
    }

    int_to_Number(count, r);

    remove_leading_zeros(r);
}
