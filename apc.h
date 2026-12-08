#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Node;

Node *create_node(int digit);
int insert_last(Node **head, Node **tail, int digit);
int insert_first(Node **head, Node **tail, int digit);
Node *create_list(const char *str, Node **tail);
Node *get_tail(Node *head);
void trim_zeros(Node **head);
void free_list(Node *head);
void display_list(Node *head);
int is_zero(Node *head);

int is_number(const char *str);
int get_sign(char **str);

int compare_numbers(Node *head1, Node *head2);
Node *addition(Node *head1, Node *tail1,
               Node *head2, Node *tail2);
Node *subtraction(Node *head1, Node *tail1,
                  Node *head2, Node *tail2);
Node *multiplication(Node *head1, Node *tail1,
                     Node *head2, Node *tail2);
Node *division(Node *head1, Node *tail1,
               Node *head2, Node *tail2);

#endif
