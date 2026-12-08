#include "apc.h"

Node *addition(Node *head1, Node *tail1,
               Node *head2, Node *tail2)
{
    Node *result = NULL;
    Node *result_tail = NULL;
    int carry = 0;

    (void)head1;
    (void)head2;

    while(tail1!=NULL||tail2!=NULL||carry!=0)
    {
        int sum=carry;
        if (tail1!=NULL)
        {
            sum+=tail1->data;
            tail1=tail1->prev;
        }
        if (tail2!=NULL)
        {
            sum+=tail2->data;
            tail2=tail2->prev;
        }

        if(!insert_first(&result,&result_tail,sum%10))
        {
            free_list(result);
            return NULL;
        }

        carry=sum/10;
    }

    if(result==NULL)
        insert_last(&result,&result_tail,0);
    return result;
}
