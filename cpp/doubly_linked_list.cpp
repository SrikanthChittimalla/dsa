#include <iostream>
#include <cstdint>
using namespace std;
/* Conventional DLL: has both forward and backward pointers. */
struct DLLNode
{
    int data;
    DLLNode *prev;
    DLLNode *next;
    // Parameterized constructor
    DLLNode(int data)
    {
        this->data = data;
        this->prev = nullptr;
        this->next = nullptr;
    }
    // Default constructor (Delegates to the one above)
    DLLNode() : DLLNode(0) {}
};

// TIME COMPLEXITY: O(n)
// SPACE COMPLEXITY: O(1)
void DLLInsertion(DLLNode **head, int data, int position = 1)
{
    // 1. Temporary node
    DLLNode *temp;

    // This doesn't return nullptr on memory allocation failure, instead it throws exception i.e. from std::bad_alloc.
    DLLNode *newNode = new DLLNode();
    /*
    // Standandard memory allocations are handled via exceptions, not null pointers.
    // However, to return nullptr, use below.
    DLLNode *newNode = new (std::nothrow) DLLNode();
    if (!newNode)
    {
        cout << "memory error";
        return;
    }
    */
    newNode->data = data;
    // 2. Insert node at the beginning
    if (position == 1)
    {
        newNode->next = *head;
        newNode->prev = NULL;
        if (*head)
        {
            (*head)->prev = newNode;
        }
        *head = newNode;
        return;
    }
    // 3. Insert node at specific position and if not found, at last
    int k = 1;
    temp = *head;
    // Arrive at the position 1 less than the position to be inserted
    while ((k < position - 1) && temp->next != NULL)
    {
        temp = temp->next;
        k++;
    }
    if (k != position)
    {
        cout << "Desired position doesn't exist\n";
    }
    newNode->next = temp->next;
    newNode->prev = temp;
    if (temp->next)
    {
        temp->next->prev = newNode;
    }
    temp->next = newNode;
    return;
}

// TIME COMPLEXITY: O(n)
// SPACE COMPLEXITY: O(1)
void DLLDeletion(DLLNode **head, int position)
{
    DLLNode *temp = *head;
    if (*head == NULL)
    {
        cout << "List is empty\n";
        return;
    }
    if (position == 1)
    {
        (*head) = (*head)->next;
        if (*head != NULL)
        {
            (*head)->prev = NULL;
            free(temp);
        }
        return;
    }
    // Arrive at the position of the node to be deleted and make sure next node is not NULL.
    temp = *head;
    int k = 1;
    while (k < position && temp->next != NULL)
    {
        temp = temp->next;
        k++;
    }
    if (k != position - 1)
    {
        cout << "Desired position not exist\n";
    }
    DLLNode *temp2 = temp->prev;
    temp2->next = temp->next;
    if (temp->next)
    {
        temp->next->prev = temp2;
    }
    free(temp);
    return;
}
/*
Memory efficient DLL: only uses one pointer which is difference between pointer to next node and the pointer to previous node. The pointer difference is calculated using XOR operation.
Properties of XOR:
1. A XOR 0 = A
2. A XOR A = 0
3. symmetric property: A XOR B = B XOR A
4. transitive property: (A XOR B) XOR C = A XOR (B XOR C)
 */
struct DLLNodeMemEff
{
    int data;
    DLLNodeMemEff *next;
    DLLNodeMemEff(int data)
    {
        this->data = data;
        this->next = nullptr;
    }
};
// XOR operation of two addresses
DLLNodeMemEff *XOR(DLLNodeMemEff *a, DLLNodeMemEff *b)
{
    // uintptr_t: unsigned integer type guaranteed to be large enough to hold a pointer without data loss.
    // why not unsigned_int or unsigned_long? because they can cause data truncation and segmentation faults on 64-bit systems.
    // reinterpret_cast: tells compiler to treat raw bit pattern of the pointer as an integer.
    return reinterpret_cast<DLLNodeMemEff *>(reinterpret_cast<uintptr_t>(a) ^ reinterpret_cast<uintptr_t>(b));
}
void DLLMemoryEfficientInsertion(DLLNodeMemEff **head, int data, int position)
{
    // A:NULL+B, B:A+C, C:B+D, D:C+NULL --> A, A_1, B, C, D
    DLLNodeMemEff *newNode = new DLLNodeMemEff(data); // A_1
    DLLNodeMemEff *curr = *head;                      // A
    DLLNodeMemEff *prev = nullptr;                    // A
    if (curr == nullptr)
    {
        *head = newNode;
        return;
    }
    int k = 1;
    // reach before the position // 2
    while (k < position && curr->next != nullptr)
    {
        // tell previous node to stay on current node
        prev = curr;
        // traversal: current node = (previous node XOR next node) XOR previous node => next node
        curr = XOR(curr->next, prev);
    }
    // curr=B:A+C, prev=A:NULL+B
    // update the new node's pointer
    newNode->next = XOR(prev, curr); // A_1:A+B
    // update the current node's pointer
    curr->next = XOR(curr->next, XOR(newNode, prev)); // (A+C)+(A_1+A)
    // update the previous node's pointer
    prev->next = XOR(prev->next, XOR(newNode, curr)); // (NULL+B)+(A_1+B)
    // update the current node with new node
    curr = newNode;
    return;
}
void DLLTraverse(DLLNode *head)
{
    DLLNode *temp = head;
    int count = 0;
    while (temp != nullptr)
    {
        cout << "node-" << count + 1 << ":" << temp->data << endl;
        temp = temp->next;
        count++;
    };
    return;
}
int main()
{
    DLLNode *head = new DLLNode(100);
    DLLInsertion(&head, 200);
    DLLTraverse(head);
    return 0;
}