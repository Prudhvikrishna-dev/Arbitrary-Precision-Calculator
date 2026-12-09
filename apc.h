
#ifndef APC_H
#define APC_H

/* Standard header files */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Function return status */
#define SUCCESS 0
#define FAILURE -1

/* Doubly linked list node used to store each digit of a number */
typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dlist;

/* Linked list creation and insertion functions */
int insert_at_last(Dlist **head, Dlist **tail, int data);
int create_list(char *str, Dlist **head, Dlist **tail);
int insert_at_first(Dlist **head, Dlist **tail, int data);

/* Arithmetic operation functions */
int addition(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int subtraction(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2, Dlist **headR, Dlist **tailR, int *result_sign);
int multiplication(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2,Dlist **headR,Dlist **tailR);
int division(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2,Dlist **headQ,Dlist **tailQ,Dlist **headR,Dlist **tailR);

/* Utility functions */
int print_list(Dlist *head);
int compare_list(Dlist *head1,Dlist *head2);

#endif
