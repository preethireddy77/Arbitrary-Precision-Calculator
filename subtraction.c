#include "apc.h"

Node *subtraction(Node *head1, Node *tail1,Node *head2, Node *tail2)
{
    Node *result=NULL, *result_tail = NULL;
    int borrow=0;

    (void)head1;
    (void)head2;

    while(tail1!=NULL)
    {
        int d1=tail1->data;
        int d2=0;

        if (tail2!=NULL)
        {
            d2=tail2->data;
            tail2=tail2->prev;
        }
        int diff=d1-borrow-d2;
        if(diff<0)
        {
            diff+=10;
            borrow=1;
        }
        else
            borrow=0;

        if(!insert_first(&result,&result_tail,diff))
        {
            free_list(result);
            return NULL;
        }

        tail1=tail1->prev;
    }
    trim_zeros(&result);
    return result;
}
