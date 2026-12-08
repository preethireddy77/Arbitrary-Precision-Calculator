#include "apc.h"

Node *create_node(int digit)
{
    Node *node=malloc(sizeof(Node));

    if (node==NULL)
        return NULL;

    node->data=digit;
    node->prev=NULL;
    node->next=NULL;

    return node;
}

int insert_last(Node **head, Node **tail, int digit)
{
    Node *node=create_node(digit);

    if (node==NULL)
        return 0;

    if (*head==NULL)
        *head=*tail=node;
    else
    {
        node->prev=*tail;
        (*tail)->next=node;
        *tail=node;
    }
    return 1;
}

int insert_first(Node **head, Node **tail, int digit)
{
    Node *node=create_node(digit);

    if (node==NULL)
        return 0;

    if (*head==NULL)
        *head=*tail=node;
    else
    {
        node->next=*head;
        (*head)->prev=node;
        *head=node;
    }
    return 1;
}

Node *get_tail(Node *head)
{
    if (head==NULL)
        return NULL;
    while (head->next!=NULL)
        head=head->next;
    return head;
}

void trim_zeros(Node **head)
{
    if (*head==NULL)
        return;
    while ((*head)->data==0 && (*head)->next!=NULL)
    {
        Node *temp=*head;
        *head=temp->next;
        (*head)->prev=NULL;
        free(temp);
    }
}

Node *create_list(const char *str, Node **tail)
{
    Node *head=NULL;
    *tail=NULL;
    while (*str=='0' && str[1]!='\0')
        str++;
    while (*str!='\0')
    {
        if(!insert_last(&head,tail,*str-'0'))
        {
            free_list(head);
            *tail=NULL;
            return NULL;
        }
        str++;
    }
    return head;
}

void free_list(Node *head)
{
    while (head!=NULL)
    {
        Node *temp=head;
        head=head->next;
        free(temp);
    }
}
void display_list(Node *head)
{
    while (head!=NULL)
    {
        printf("%d",head->data);
        head=head->next;
    }
}
int is_zero(Node *head)
{
    if (head==NULL)
        return 1;
    while (head!=NULL)
    {
        if(head->data!=0)
            return 0;
        head=head->next;
    }
    return 1;
}

int is_number(const char *str)
{
    if(*str=='+' || *str=='-')
        str++;

    if(*str=='\0')
        return 0;

    while(*str!='\0')
    {
        if(*str<'0' || *str>'9')
            return 0;
        str++;
    }
    return 1;
}

int get_sign(char **str)
{
    int sign=1;

    if (**str=='-')
    {
        sign=-1;
        (*str)++;
    }
    else if (**str=='+')
    {
        (*str)++;
    }
    return sign;
}

int compare_numbers(Node *head1, Node *head2)
{
    Node *a=head1;
    Node *b=head2;
    while (a->data==0 && a->next!=NULL)
        a=a->next;
    while(b->data==0 && b->next!=NULL)
        b=b->next;
    int len1=0, len2=0;
    for (Node *p=a;p!=NULL;p=p->next)
        len1++;
    for (Node *p=b;p!=NULL;p=p->next)
        len2++;
    if (len1 > len2)
    return 1;
    if (len1 < len2) 
    return -1;
    while(a!=NULL && b!=NULL)
    {
        if (a->data > b->data) 
        return 1;
        if (a->data < b->data) 
        return -1;

        a=a->next;
        b=b->next;
    }
    return 0;
}
