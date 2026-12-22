#pragma once
#include "HuffmanTree.h"
#include <map>

struct ListNode
{
    Node* treeNode;
    ListNode* next;
};

Node* createNode(char ch, int freq);

void insertSorted(ListNode*& head, Node* node);

Node* removeMin(ListNode*& head);

ListNode* createSortedList(map<char, int> frequency);

int listSize(ListNode* head);
