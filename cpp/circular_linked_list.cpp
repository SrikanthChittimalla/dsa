#include <istream>
using namespace std;

// Why Circular linked lists?
// 1. To ensure for e.g. processess using the same computer resource don't access before all other processes do(round robin algorithm).
// 2. For implementing stacks and queues.
struct CLLNode
{
    int data;
    CLLNode *next;
    // Merging both default and parameterized constructor
    CLLNode(int data = 0)
    {
        this->data = data;
        this->next = this;
    }
}

int
CLLCounting(CLLNode *head)
{
    int count = 0;
    CLLNode *curr = head;
    if (head == NULL)
    {
        return count;
    }
    do
    {
        cout << "%d" << curr->data;
        curr = curr->next;
        count++;
    } while (curr != head);
    return count;
}

void CLLInsertAtEnd(CLLNode **head, int data)
{
    CLLNode *temp, *newNode = new CLLNode();
    newNode->data = data;
    temp = *head;
    while (temp->next != *head)
    {
        temp = temp->next;
    }
    if (*head == NULL)
    {
        *head = newNode;
    }
    else
    {
        newNode->next = *head;
        temp->next = newNode;
    }
}
void CLLInsertAtFront(CLLNode **head, int data)
{
    CLLNode *temp, *newNode = new CLLNode();
    if (*head == NULL)
    {
        *head = newNode;
    }
    else
    {
        while (temp->next != *head)
        {
            temp = temp->next;
        }
        newNode->next = *head;
        temp->next = newNode;
        *head = newNode;
    }
    return;
}
void CLLDeleteLast(CLLNode **head)
{
    CLLNode *temp = *head, *curr = *head;
    while (curr->next != *head)
    {
        temp = curr;
        curr = curr->next;
    }
    temp->next = curr->next;
    free(current);
    return;
}
void CLLDeleteFirst(CLLNode **head)
{
    // 1. create temp node that points to head for freeing up space after removal
    // 2. create curr node for traversal
    CLLNode *curr = *head, *temp = *head;
    // 3. use curr to Loop untill tail node
    // A TAIL node is a node that points back to head node in a CLL.
    while (curr->next != *head)
    {
        curr = curr->next;
    }
    // 4. update last/tail nodes next pointer to point to next node of head.
    curr->next = *head->next;
    // 5. move the head pointer to next node
    *head = *head->next;
    // 6. free up unlinked node.
    free(temp);
    return;
}
void main()
{

    return 0;
}