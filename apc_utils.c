
#include "apc.h"

/* Insert a new digit at the end of the doubly linked list */
int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    if(new==NULL)
        return FAILURE;

    new->data=data;
    new->next=NULL;

    /* Initialize head and tail when the list is empty */
    if(*head==NULL && *tail==NULL)
    {
        *head=new;
        *tail=new;
        new->prev=NULL;
    }
    else
    {
        /* Link the new node after the current tail */
        (*tail)->next=new;
        new->prev=*tail;
        *tail=new;
    }
    return SUCCESS;
}

/* Insert a new digit at the beginning of the doubly linked list */
int insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    if(new==NULL)
        return FAILURE;

    new->data=data;

    /* Initialize head and tail when the list is empty */
    if(*head==NULL && *tail==NULL)
    {
        *head=new;
        *tail=new;
        new->prev=NULL;
        new->next=NULL;
    }
    else
    {
        /* Link the new node before the current head */
        (*head)->prev=new;
        new->prev=NULL;
        new->next=*head;
        *head=new;
    }
    return SUCCESS;
}

/* Display the digits stored in the list from head to tail */
int print_list(Dlist *head)
{
    while(head!=NULL)
    {
        printf("%d",head->data);
        head=head->next;
    }
    return SUCCESS;
}

/* Compare two numbers based on their magnitude */
int compare_list(Dlist *head1,Dlist *head2)
{
    int len1=0,len2=0;
    Dlist *t=head1,*t1=head2;

    /* Count the number of digits in both lists */
    while(t!=NULL)
    {
        t=t->next;
        len1++;
    }

    while(t1!=NULL)
    {
        t1=t1->next;
        len2++;
    }

    /* The number with more digits has the greater magnitude */
    if(len1>len2) return 1;
    if(len1<len2) return -1;

    /* If lengths are equal, compare digits from most significant to least significant */
    t=head1;
    t1=head2;

    while(t!=NULL)
    {
        if(t->data>t1->data)
            return 1;
        else if(t->data<t1->data)
            return -1;

        t=t->next;
        t1=t1->next;
    }

    /* Both numbers have equal magnitude */
    return 0;
}
