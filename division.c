
#include "apc.h"

/* Perform division and modulus operations using repeated subtraction */
int division(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2,
             Dlist **headQ,Dlist **tailQ,Dlist **headR,Dlist **tailR)
{
    /* Check whether the divisor is zero */
    if(head2->data==0 && head2->next==NULL)
    {
        printf("Error: Division by 0 is not possible\n");
        return FAILURE;
    }

    /* Compare the dividend and divisor magnitudes */
    int cmp=compare_list(head1,head2);

    /* Handle cases where the dividend is smaller than or equal to the divisor */
    if(cmp==-1 || cmp==0)
    {
        if(cmp==-1)
        {
            /* Quotient is zero and remainder is the dividend */
            *headR=head1;
            *tailR=tail1;

            if(insert_at_last(headQ,tailQ,0)==FAILURE)
                return FAILURE;
        }
        else if(cmp==0)
        {
            /* Quotient is one and remainder is zero */
            if(insert_at_last(headQ,tailQ,1)==FAILURE)
                return FAILURE;

            if(insert_at_last(headR,tailR,0)==FAILURE)
                return FAILURE;
        }
    }
    else
    {
        Dlist *temp_head=head1,*temp_tail=tail1;
        Dlist *res_head=NULL,*res_tail=NULL;
        Dlist *one_head=NULL,*one_tail=NULL;
        Dlist *add_head=NULL,*add_tail=NULL;
        int result_sign=1;
        int first=1;

        /* Initialize the quotient to zero */
        if(insert_at_last(headQ,tailQ,0)==FAILURE)
            return FAILURE;

        /* Create a list containing one to increment the quotient */
        if(insert_at_last(&one_head,&one_tail,1)==FAILURE)
            return FAILURE;

        /* Repeatedly subtract the divisor until the remaining value is smaller */
        while((cmp=compare_list(temp_head,head2))>=0)
        {
            if(subtraction(temp_head,temp_tail,head2,tail2,
                           &res_head,&res_tail,&result_sign)==FAILURE)
                return FAILURE;

            /* Increment the quotient by one */
            if(addition(*tailQ,one_tail,&add_head,&add_tail)==FAILURE)
            {
                /* Free the newly created remainder list if incrementing fails */
                while(res_head!=NULL)
                {
                    Dlist *next=res_head->next;
                    free(res_head);
                    res_head=next;
                }
                return FAILURE;
            }

            /* Free the previous temporary remainder after the first iteration */
            if(first==0)
            {
                while(temp_head!=NULL)
                {
                    Dlist *next=temp_head->next;
                    free(temp_head);
                    temp_head=next;
                }
            }

            /* Store the newly calculated remainder for the next iteration */
            temp_head=res_head;
            temp_tail=res_tail;
            res_head=NULL;
            res_tail=NULL;
            first=0;

            /* Replace the old quotient with the incremented quotient */
            Dlist *curr=*headQ;
            while(curr!=NULL)
            {
                Dlist *next=curr->next;
                free(curr);
                curr=next;
            }

            *headQ=add_head;
            *tailQ=add_tail;

            add_head=NULL;
            add_tail=NULL;
        }

        /* Store the final remainder */
        *headR=temp_head;
        *tailR=temp_tail;

        /* Free the temporary list containing one */
        while(one_head!=NULL)
        {
            Dlist *next=one_head->next;
            free(one_head);
            one_head=next;
        }
    }

    return SUCCESS;
}
