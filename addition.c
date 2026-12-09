
#include "apc.h"

/* Perform addition of two numbers using their doubly linked lists */
int addition(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    Dlist *t=tail1;
    Dlist *t1=tail2;
    int carry=0,data,sum;

    /* Traverse both lists from least significant digit to most significant digit */
    while(t!=NULL || t1!=NULL || carry)
    {
        data=carry;

        /* Add corresponding digits from both operands */
        if(t&&t1)
            data+=t->data+t1->data;
        else if(t)
            data+=t->data;
        else if(t1)
            data+=t1->data;

        /* Calculate the result digit and carry */
        sum=data%10;
        carry=data/10;

        /* Insert each result digit at the beginning to maintain digit order */
        if(insert_at_first(headR,tailR,sum)==FAILURE)
            return FAILURE;

        /* Move towards the more significant digits */
        if(t)
            t=t->prev;

        if(t1)
            t1=t1->prev;
    }
    return SUCCESS;
}
