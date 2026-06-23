#include <iostream>
#include <cmath>
using namespace std;
/*
An Unrolled Linked List, with n nodes, has √n blocks and with each block containing √n CLL nodes in it.
Time Complexity: O(√n)
Space Complexity: O(√n)

Advantage when compared with DLL:
Assuming 4byte pointers with 1000 items in the list:
DLL overhead = 8bytes*1000 + additional metadata of nodes stored in heap memory for tracking = 8KB to 16KB.
ULL overhead = ((4bytes*100 + 8bytes overhead) + 12bytes + 8bytes overhead) * 1000 = 4.2KB
*/
struct ULLNodeBlock
{
    int nodeCount;
    ULLNodeBlock *next;
    U_CLLNode *head;
    ULLNodeBlock()
    {
        this->head = nullptr;
        this->next = nullptr;
        this->nodeCount = 0;
    }
};
struct U_CLLNode
{
    int data;
    U_CLLNode *next;
    U_CLLNode(int data = 0)
    {
        this->data = data;
        this->next = this;
    }
};
// Number of nodes in a block.
int blockSize;
ULLNodeBlock *headBlock;
void ULLSearchElement(int k, ULLNodeBlock **fLinkedBlock, U_CLLNode **fListNode)
{
    // find the block;
    int b = (k + blockSize - 1) / blockSize;
    ULLNodeBlock *tempBlock = headBlock;
    while (--b)
    {
        tempBlock = tempBlock->next;
    }
    *fLinkedBlock = tempBlock;
    // find the position of node in the block
    k = k % blockSize;
    if (k == 0)
        k = blockSize;
    k = tempBlock->nodeCount + 1 - k;
    U_CLLNode *tempNode = tempBlock->head;
    while (k--)
    {
        tempNode = tempNode->next;
    }
    *fListNode = tempNode;
}
void ULLShift(ULLNodeBlock *A)
{
}
void ULLAddElement(int k, int value)
{
}
int main()
{
    return 0;
}