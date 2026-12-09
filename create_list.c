
#include "apc.h"

/* Convert a numeric string into a doubly linked list */
int create_list(char *str, Dlist **head, Dlist **tail)
{
    int i=0;

    /* Skip the optional positive or negative sign */
    if(str[0]=='-' || str[0]=='+')
        i=1;

    /* Skip leading zeros while preserving at least one digit */
    while(str[i]=='0' && str[i+1]!='\0')
        i++;

    /* Convert each character into a digit and insert it at the end */
    while(str[i])
    {
        if(insert_at_last(head,tail,(str[i]-'0'))==FAILURE)
            return FAILURE;
        i++;
    }
    return SUCCESS;
}
