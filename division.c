#include "apc.h"

Node *division(Node *head1, Node *tail1,
               Node *head2, Node *tail2)
{
    (void)tail1;
    (void)tail2;
    if (is_zero(head2))
        return NULL;
    Node *quotient=NULL,*quotient_tail=NULL;
    Node *remainder=create_list("0",&tail1);

    if(remainder==NULL)
        return NULL;
    for(Node *p=head1;p!=NULL;p=p->next)
    {
        Node *rt=get_tail(remainder);
        if (!insert_last(&remainder,&rt,p->data))
        {
            free_list(remainder);
            free_list(quotient);
            return NULL;
        }

        trim_zeros(&remainder);
        int digit = 0;
        while (compare_numbers(remainder, head2)>=0)
        {
            Node *rtail=get_tail(remainder);
            Node *new_rem=subtraction(
                remainder,rtail,head2,get_tail(head2));

            if (new_rem==NULL)
            {
                free_list(remainder);
                free_list(quotient);
                return NULL;
            }

            free_list(remainder);
            remainder=new_rem;
            digit++;
        }

        if(!insert_last(&quotient,&quotient_tail,digit))
        {
            free_list(remainder);
            free_list(quotient);
            return NULL;
        }
    }
    free_list(remainder);
    trim_zeros(&quotient);
    return quotient;
}
