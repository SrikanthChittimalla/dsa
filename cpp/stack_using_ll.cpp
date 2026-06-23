#include <iostream>
using namespace std;
struct LinkedList
{
    int data;
    LinkedList *next;
    LinkedList(int value = 0)
    {
        this->data = value;
        this->next = nullptr;
    }
};
static LinkedList *fabonacci = nullptr;
static int listLength = 0;
void SLLInsertion(LinkedList **head, int value)
{
    LinkedList *temp = *head;
    LinkedList *newNode = new LinkedList(value);
    if (*head == nullptr)
    {
        *head = newNode;
        listLength++;
        return;
    }
    while (temp->next != nullptr)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    listLength++;
    return;
}
LinkedList *SLLDeletion(LinkedList **head)
{
    if (*head == nullptr)
    {
        cout << "List empty!" << endl;
        return nullptr;
    }
    LinkedList *temp = *head;
    if (temp->next == nullptr)
    {
        *head = nullptr;
        cout << "temp->data: " << temp->data << endl;
        return temp;
    }
    LinkedList *prev, *curr = *head;
    while (curr->next != nullptr)
    {
        prev = curr;
        curr = curr->next;
    }
    prev->next = nullptr;
    listLength--;
    return curr;
}
void SLLTraverse(LinkedList *head)
{
    int i = 0;
    while (head != nullptr)
    {

        cout << "node-" << i + 1 << ": " << head->data << endl;
        head = head->next;
        i++;
    }
    return;
}
void push_fabo(int value)
{
    SLLInsertion(&fabonacci, value);
    return;
}
int pop_fabo()
{
    LinkedList *popped = SLLDeletion(&fabonacci);
    if (popped)
    {
        return popped->data;
    }
    return 0;
}

int main()
{
    int a = 1, b = 1, c, items = 10;
    push_fabo(a);
    push_fabo(b);
    int i = listLength;
    cout << listLength << endl;
    while (i < items)
    {
        c = b + a;
        a = b;
        b = c;
        push_fabo(c);
        i++;
    }
    cout << "After pushing " << items << " nodes" << endl;
    SLLTraverse(fabonacci);
    pop_fabo();
    cout << "After removing a node" << endl;
    SLLTraverse(fabonacci);
    return 0;
}