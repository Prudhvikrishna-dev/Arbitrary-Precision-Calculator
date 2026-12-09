
#include "apc.h"

/* Perform multiplication using the partial-products method */
int multiplication(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2,Dlist **headR,Dlist **tailR)
{
    /* If either operand is zero, the result is zero */
    if((head1->data==0 && head1->next==NULL) || (head2->data==0 && head2->next==NULL))
        return insert_at_first(headR,tailR,0);

    Dlist *num1=tail1;
    Dlist *result_head=NULL,*result_tail=NULL;
    int shift=0;

    /* Traverse the first operand from least significant digit to most significant digit */
    while(num1!=NULL)
    {
        Dlist *partial_head=NULL,*partial_tail=NULL;
        Dlist *num2=tail2;
        int carry=0;

        /* Append zeros to shift the partial product according to the digit position */
        for(int i=0;i<shift;i++)
        {
            if(insert_at_last(&partial_head,&partial_tail,0)==FAILURE)
                return FAILURE;
        }

        /* Multiply the current digit with every digit of the second operand */
        while(num2!=NULL)
        {
            int product=(num1->data*num2->data)+carry;
            int digit=product%10;
            carry=product/10;

            /* Insert the calculated digit at the beginning of the partial product */
            if(insert_at_first(&partial_head,&partial_tail,digit)==FAILURE)
                return FAILURE;

            num2=num2->prev;
        }

        /* Insert any remaining carry */
        if(carry>0)
        {
            if(insert_at_first(&partial_head,&partial_tail,carry)==FAILURE)
                return FAILURE;
        }

        /* Store the first partial product as the initial result */
        if(result_head==NULL)
        {
            result_head=partial_head;
            result_tail=partial_tail;
        }
        else
        {
            Dlist *sum_head=NULL,*sum_tail=NULL;

            /* Add the current partial product to the accumulated result */
            if(addition(result_tail,partial_tail,&sum_head,&sum_tail)==FAILURE)
                return FAILURE;

            /* Free the previous result list */
            while(result_head!=NULL)
            {
                Dlist *temp=result_head;
                result_head=result_head->next;
                free(temp);
            }

            /* Free the current partial product list */
            while(partial_head!=NULL)
            {
                Dlist *temp=partial_head;
                partial_head=partial_head->next;
                free(temp);
            }

            /* Update the result with the newly calculated sum */
            result_head=sum_head;
            result_tail=sum_tail;
        }

        /* Move to the next digit and increase the shift position */
        num1=num1->prev;
        shift++;
    }

    /* Remove unnecessary leading zeros from the final result */
    while(result_head!=result_tail && result_head->data==0)
    {
        Dlist *temp=result_head;
        result_head=result_head->next;
        result_head->prev=NULL;
        free(temp);
    }

    /* Return the final product through the result pointers */
    *headR=result_head;
    *tailR=result_tail;

    return SUCCESS;
}
