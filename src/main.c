// main file
#include <stdio.h>

typedef struct Node {
    int data;
    struct Node* nextNode;
} Node; 

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->nextNode = NULL;
    return newNode;
}


int main(void) {
    printf("Hello, C\n");

    return 0;
}