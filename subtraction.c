
#include "apc.h"

/* Perform subtraction of two numbers using their doubly linked lists */
int subtraction(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2, Dlist **headR, Dlist **tailR, int *result_sign)
{
    /* Compare operand magnitudes to determine the order of subtraction */
    int cmp=compare_list(head1,head2);
    int is_negative=0;
    Dlist *temp1=NULL,*temp2=NULL;

    /* If both magnitudes are equal, the result is zero */
    if(cmp==0)
    {
        Dlist *new=malloc(sizeof(Dlist));
        if(new==NULL)
            return FAILURE;

        new->data=0;
        *headR=new;
        *tailR=new;
        new->prev=NULL;
        new->next=NULL;
        *result_sign=1;
        return SUCCESS;
    }

    /* Select the larger magnitude as the minuend */
    if(cmp>0)
    {
        temp1=tail1;
        temp2=tail2;
        is_negative=0;
    }
    else
    {
        temp1=tail2;
        temp2=tail1;
        is_negative=1;
    }

    int borrow=0;

    /* Subtract digits from least significant to most significant */
    while(temp1!=NULL)
    {
        int val1=temp1->data;
        int val2=(temp2!=NULL)?temp2->data:0;

        /* Apply the borrow from the previous digit */
        val1=val1-borrow;

        if(val1<val2)
        {
            val1+=10;
            borrow=1;
        }
        else
            borrow=0;

        /* Calculate the difference and insert it at the beginning */
        int diff=val1-val2;

        if(insert_at_first(headR,tailR,diff)==FAILURE)
            return FAILURE;

        temp1=temp1->prev;

        if(temp2)
            temp2=temp2->prev;
    }

    /* Remove unnecessary leading zeros from the result */
    while(*headR!=*tailR && (*headR)->data==0)
    {
        Dlist *temp=*headR;
        *headR=(*headR)->next;
        (*headR)->prev=NULL;
        free(temp);
    }

    /* Set the result sign based on the original magnitude comparison */
    *result_sign=is_negative ? -1 : 1;

    return SUCCESS;
}
