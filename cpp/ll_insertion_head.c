#include <stdio.h>

struct DLLNode
{
    int data;
    struct DLLNode *next; // C style structure declaration.
} dll_node;               // defining object of type DLLNode. Creates global variable. Old fashioned. No longer required in modern c++.

int main()
{
    struct DLLNode *temp;
    dll_node.data = 0;
    dll_node.next = NULL;

    // Allocate memory to insert newNode
    newNode = (struct DLLNode *)malloc(sizeof(struct DLLNode));
}
