
#include "apc.h"

Node *multiplication(Node *head1, Node *tail1,Node *head2, Node *tail2)
{
    (void)head1;
    (void)head2;

    int n=0,m=0;
    for(Node *p=tail1;p!=NULL;p=p->prev)
        n++;
    for(Node *p=tail2;p!=NULL;p=p->prev)
        m++;

    if(n==0||m==0)
        return NULL;

    int *a=calloc(n,sizeof(int));
    int *b=calloc(m,sizeof(int));
    int *r=calloc(n+m,sizeof(int));
    if (a==NULL || b==NULL || r==NULL)
    {
        free(a);
        free(b);
        free(r);
        return NULL;
    }

    int i=0;
    for (Node *p=tail1;p!=NULL;p=p->prev)
        a[i++]=p->data;

    i=0;
    for (Node *p=tail2;p!=NULL;p=p->prev)
        b[i++]=p->data;

    for (i=0; i< n;i++)
    {
        int carry=0;

        for (int j=0;j<m;j++)
        {
            int sum=r[i + j] +a[i] * b[j] + carry;
            r[i + j]=sum % 10;
            carry=sum / 10;
        }

        int k=i + m;

        while(carry != 0 && k < n + m)
        {
            int sum = r[k] + carry;
            r[k] = sum % 10;
            carry = sum / 10;
            k++;
        }
    }

    Node *result=NULL;
    Node *result_tail=NULL;

    i=n+m-1;

    while(i>0 && r[i]==0)
        i--;

    for (;i>=0;i--)
    {
        if(!insert_last(&result, &result_tail, r[i]))
        {
            free_list(result);
            result = NULL;
            break;
        }
    }

    free(a);
    free(b);
    free(r);

    return result;
}
