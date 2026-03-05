#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "apc.h"

int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    new->data = data;
    new->next = NULL;
    new->prev = NULL;

    if (*head == NULL) {
        *head = *tail = new;
    } else {
        (*tail)->next = new;
        new->prev = *tail;
        *tail = new;
    }
    return 0;
}

int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;
    return 0;
}


void free_list(Dlist **head)
{
    Dlist *temp;
    while (*head) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

void build_number(Number *num, char *str)
{
    num->head = num->tail = NULL;

    if (str[0] == '-') 
    {
        num->sign = -1;
        str++;
    } else 
    {
        num->sign = 1;
        if (str[0] == '+')
            str++;
    }

    while (*str) 
    {
        if (*str >= '0' && *str <= '9') 
        {
           insert_last(&num->head, &num->tail, *str - '0');
        }
        str++;
    }
}

void print_number(Number *num)
{
    Dlist *temp = num->head;
    while (temp) 
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
}

void remove_leading_zeros(Number *n)
{
    while (n->head && n->head->data == 0 && n->head != n->tail) 
    {
        Dlist *temp = n->head;
        n->head = n->head->next;
        n->head->prev = NULL;
        free(temp);
    }
}

int compare_numbers(Number *n1, Number *n2)
{
    Dlist *p = n1->head;
    Dlist *q = n2->head;

    int c1 = 0, c2 = 0;
    while (p) 
    { 
        c1++; 
        p = p->next; 
    }
    while (q) 
    { 
        c2++; 
        q = q->next; 
    }

    if (c1 > c2) 
    return 1;

    if (c2 > c1) 
    return -1;

    p = n1->head;
    q = n2->head;

    while (p) 
    {
        if (p->data > q->data) 
        return 1;
        if (p->data < q->data) 
        return -1;
        p = p->next;
        q = q->next;
    }
    return 0;
}

