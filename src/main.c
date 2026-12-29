// main file
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *nextNode;
} Node;

typedef struct Queue
{
    Node *head, *tail;
    size_t size;
} Queue;

Node *createNode(int value)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->nextNode = NULL;
    return newNode;
}

Node *lastNode(Node *head)
{

    Node *iterator = head;
    if (iterator == NULL)
    {
        return head;
    }

    while (iterator->nextNode != NULL)
    {
        iterator = iterator->nextNode;
    }

    return iterator;
}

int pop(Node *head)
{
    if (head == NULL)
    {
        printf("No item to pop!\n");
        exit(1);
    }
    Node *temp = head;
    head = head->nextNode;
    int value = temp->data;
    free(temp);

    return value;
}

int isEmpty(Node *head)
{
    return head == NULL;
}

int *push(Node *head, int value)
{

    Node *newNode = createNode(value);
    if (!newNode)
        return 0;
    Node *endNode = lastNode(head);
    endNode->nextNode = newNode;

    return head;
}

int main(void)
{
    printf("Hello, C\n");

    return 0;
}