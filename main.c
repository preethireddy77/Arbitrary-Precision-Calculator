#include "apc.h"

int main(int argc, char *argv[])
{
    if(argc!=4)
    {
        fprintf(stderr, "Usage: ./APC.out num1 operator num2\n");
        return 1;
    }
    char *n1=argv[1];
    char *n2=argv[3];
    char op;
    if (strlen(argv[2])!=1)
    {
        fprintf(stderr, "Invalid operator\n");
        return 1;
    }
    op=argv[2][0];
    if(!is_number(n1))
    {
        fprintf(stderr, "Invalid first number\n");
        return 1;
    }
    if(!is_number(n2))
    {
        fprintf(stderr, "Invalid second number\n");
        return 1;
    }

    if (op != '+' && op != '-' && op != 'x' && op != '*' && op != '/')
    {
        fprintf(stderr, "Invalid operator\n");
        return 1;
    }

    int sign1=get_sign(&n1);
    int sign2=get_sign(&n2);
    int result_sign=1;
    Node *tail1=NULL, *tail2=NULL;
    Node *head1=create_list(n1,&tail1);
    Node *head2=create_list(n2,&tail2);
    Node *result=NULL;

    if (head1==NULL || head2==NULL)
    {
        fprintf(stderr, "Memory allocation failed\n");
        free_list(head1);
        free_list(head2);
        return 1;
    }

    if (op=='+' || op=='-')
    {
        int effective_sign2=sign2;
        if (op=='-')
            effective_sign2=-sign2;
        if (sign1==effective_sign2)
        {
            result=addition(head1, tail1, head2, tail2);
            result_sign=sign1;
        }
        else
        {
            int cmp=compare_numbers(head1,head2);
            if (cmp==0)
            {
                Node *zero_tail=NULL;
                result = create_list("0",&zero_tail);
                result_sign=1;
            }
            else if(cmp > 0)
            {
                result=subtraction(head1,tail1,head2,tail2);
                result_sign=sign1;
            }
            else
            {
                result=subtraction(head2,tail2,head1,tail1);
                result_sign=effective_sign2;
            }
        }
    }
    else if (op=='x' || op=='*')
    {
        result=multiplication(head1,tail1,head2,tail2);
        result_sign=sign1*sign2;
    }
    else
    {
        if (is_zero(head2))
        {
            fprintf(stderr,"Error: Division by zero\n");
            free_list(head1);
            free_list(head2);
            return 1;
        }

        result=division(head1,tail1,head2,tail2);
        result_sign=sign1 * sign2;
    }

    if (result==NULL)
    {
        fprintf(stderr, "Operation failed\n");
        free_list(head1);
        free_list(head2);
        return 1;
    }

    if(result_sign < 0 && !is_zero(result))
        printf("-");
    display_list(result);
    printf("\n");

    free_list(head1);
    free_list(head2);
    free_list(result);

    return 0;
}
