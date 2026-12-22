#include "HuffmanTree.h"

Node* buildHuffmanTree(map<char, int> frequency)
{
    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (auto item : frequency)
    {
        Node* node = new Node;

        node->ch = item.first;
        node->freq = item.second;
        node->left = nullptr;
        node->right = nullptr;

        pq.push(node);
    }

    if (pq.empty())
        return nullptr;

    while (pq.size() > 1)
    {
        Node* left = pq.top();
        pq.pop();

        Node* right = pq.top();
        pq.pop();

        Node* parent = new Node;

        parent->ch = '\0';
        parent->freq = left->freq + right->freq;
        parent->left = left;
        parent->right = right;

        pq.push(parent);
    }

    return pq.top();
}

void generateCodes(Node* root, string code,
    map<char, string>& codes)
{
    if (root == nullptr)
        return;

    if (root->left == nullptr && root->right == nullptr)
    {
        codes[root->ch] = code.empty() ? "0" : code;
        return;
    }

    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}