#include "LinkedList.h"

Node* createNode(char ch, int freq)
{
    Node* node = new Node;

    node->ch = ch;
    node->freq = freq;
    node->left = nullptr;
    node->right = nullptr;

    return node;
}

void insertSorted(ListNode*& head, Node* node)
{
    ListNode* newNode = new ListNode;

    newNode->treeNode = node;
    newNode->next = nullptr;

    if (head == nullptr ||
        node->freq < head->treeNode->freq)
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    ListNode* current = head;

    while (current->next != nullptr &&
        current->next->treeNode->freq <= node->freq)
    {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

Node* removeMin(ListNode*& head)
{
    if (head == nullptr)
        return nullptr;

    ListNode* temp = head;
    Node* minimum = head->treeNode;

    head = head->next;

    delete temp;

    return minimum;
}

ListNode* createSortedList(map<char, int> frequency)
{
    ListNode* head = nullptr;

    for (auto item : frequency)
    {
        Node* node = createNode(item.first, item.second);

        insertSorted(head, node);
    }

    return head;
}

int listSize(ListNode* head)
{
    int count = 0;

    while (head != nullptr)
    {
        count++;
        head = head->next;
    }

    return count;
}