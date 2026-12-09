
/*
 * Author      : Damaraju Prudhvikrishna
 * Project     : Arbitrary Precision Calculator (APC)
 *
 * Description :
 * This project performs arithmetic operations on large integers
 * that exceed the limits of standard C data types.
 * It uses a doubly linked list to store and process each digit.
 *
 * Supported Operations :
 * Addition (+), Subtraction (-), Multiplication (*, x),
 * Division (/) and Modulus (%).
 */

#include "apc.h"

int main(int argc,char *str[])
{
    /* Validate the number of command-line arguments */
    if(argc!=4)
    {
        printf("Argument count for the apc should be 4\n");
        return 0;
    }

    /* Validate the first operand */
    char *s=str[1];
    int i=0;

    /* Skip the optional sign */
    if(s[0]=='-' || s[0]=='+')
        i=1;

    /* Check whether the operand contains at least one digit */
    if(s[i]=='\0')
    {
        printf("Input is not valid\n");
        return 0;
    }

    /* Ensure that the operand contains only digits */
    while(s[i])
    {
        if(!isdigit((unsigned char)s[i]))
        {
            printf("Input is not valid\n");
            return 0;
        }
        i++;
    }

    /* Validate the arithmetic operator */
    if(!((strcmp(str[2],"+")==0) || (strcmp(str[2],"-")==0) ||
         (strcmp(str[2],"*")==0) || (strcmp(str[2],"x")==0) ||
         (strcmp(str[2],"/")==0) || (strcmp(str[2],"%")==0)))
    {
        printf("Input is not valid\n");
        return 0;
    }

    /* Validate the second operand */
    s=str[3];
    i=0;

    if(s[0]=='-' || s[0]=='+')
        i=1;

    if(s[i]=='\0')
    {
        printf("Input is not valid\n");
        return 0;
    }

    while(s[i])
    {
        if(!isdigit((unsigned char)s[i]))
        {
            printf("Input is not valid\n");
            return 0;
        }
        i++;
    }

    /* Initialize the doubly linked lists for both operands */
    Dlist *head1=NULL,*tail1=NULL;
    Dlist *head2=NULL,*tail2=NULL;
    int sign1=1,sign2=1;

    /* Store the signs of the operands */
    if(str[1][0]=='-')
        sign1=-1;

    if(str[3][0]=='-')
        sign2=-1;

    /* Convert both operands into doubly linked lists */
    if(create_list(str[1],&head1,&tail1)==FAILURE)
    {
        printf("Failed in the creation of node\n");
        return 0;
    }

    if(create_list(str[3],&head2,&tail2)==FAILURE)
    {
        printf("Failed in the creation of node\n");
        return 0;
    }

    /* Treat zero as a positive value */
    if(head1==tail1 && head1->data==0)
        sign1=1;

    if(head2==tail2 && head2->data==0)
        sign2=1;

    Dlist *headr=NULL,*tailr=NULL;

    /* Perform addition */
    if(strcmp(str[2],"+")==0)
    {
        if(sign1==sign2)
        {
            /* Add magnitudes when both operands have the same sign */
            if(addition(tail1,tail2,&headr,&tailr)==FAILURE)
            {
                printf("Failed in the creation of node\n");
                return 0;
            }

            if(sign1==-1 && !(headr->data==0 && headr==tailr))
                printf("-");

            print_list(headr);
            printf("\n");
        }
        else
        {
            /* Subtract magnitudes when operand signs are different */
            int sign=0;

            if(subtraction(head1,tail1,head2,tail2,&headr,&tailr,&sign)==FAILURE)
            {
                printf("Failed in the creation of node\n");
                return 0;
            }

            sign=sign*sign1;

            if(sign==-1 && !(headr->data==0 && headr==tailr))
                printf("-");

            print_list(headr);
            printf("\n");
        }
    }
    /* Perform subtraction */
    else if(strcmp(str[2],"-")==0)
    {
        /* Subtraction is handled by changing the sign of the second operand */
        sign2=sign2*(-1);

        if(sign1==sign2)
        {
            /* Add magnitudes when the effective signs are the same */
            if(addition(tail1,tail2,&headr,&tailr)==FAILURE)
            {
                printf("Failed in the creation of node\n");
                return 0;
            }

            if(sign1==-1 && !(headr->data==0 && headr==tailr))
                printf("-");

            print_list(headr);
            printf("\n");
        }
        else
        {
            /* Subtract magnitudes when the effective signs are different */
            int sign=0;

            if(subtraction(head1,tail1,head2,tail2,&headr,&tailr,&sign)==FAILURE)
            {
                printf("Failed in the creation of node\n");
                return 0;
            }

            sign=sign*sign1;

            if(sign==-1 && !(headr->data==0 && headr==tailr))
                printf("-");

            print_list(headr);
            printf("\n");
        }
    }
    /* Perform multiplication */
    else if(strcmp(str[2],"*")==0 || strcmp(str[2],"x")==0)
    {
        if(multiplication(head1,tail1,head2,tail2,&headr,&tailr)==FAILURE)
        {
            printf("Failed in multiplication\n");
            return 0;
        }

        /* Product is negative when operand signs are different */
        if(sign1!=sign2 && !(headr->data==0 && headr==tailr))
            printf("-");

        print_list(headr);
        printf("\n");
    }
    /* Perform division or modulus */
    else if(strcmp(str[2],"/")==0 || strcmp(str[2],"%")==0)
    {
        Dlist *headQ=NULL,*tailQ=NULL;
        Dlist *headR=NULL,*tailR=NULL;

        /* Calculate both quotient and remainder */
        if(division(head1,tail1,head2,tail2,
                    &headQ,&tailQ,&headR,&tailR)==FAILURE)
            return 0;

        if(strcmp(str[2],"/")==0)
        {
            /* Quotient is negative when operand signs are different */
            if(sign1!=sign2 && !(headQ->data==0 && headQ==tailQ))
                printf("-");

            print_list(headQ);
        }
        else
        {
            /* Remainder follows the sign of the dividend */
            if(sign1==-1 && !(headR->data==0 && headR==tailR))
                printf("-");

            print_list(headR);
        }

        printf("\n");
    }

    return 0;
}
