#include "HuffmanTree.h"
#include <fstream>
#include <list>

Node* buildHuffmanTree(map<char, int> frequency)
{
    list<Node*> nodes;

    for (auto item : frequency)
    {
        Node* node = new Node;
        node->ch = item.first;
        node->freq = item.second;
        node->left = nullptr;
        node->right = nullptr;

        nodes.push_back(node);
    }

    nodes.sort([](Node* a, Node* b)
        {
            return a->freq < b->freq;
        });

    while (nodes.size() > 1)
    {
        Node* left = nodes.front();
        nodes.pop_front();

        Node* right = nodes.front();
        nodes.pop_front();

        Node* parent = new Node;
        parent->ch = '\0';
        parent->freq = left->freq + right->freq;
        parent->left = left;
        parent->right = right;

        nodes.push_back(parent);

        nodes.sort([](Node* a, Node* b)
            {
                return a->freq < b->freq;
            });
    }

    if (nodes.empty())
        return nullptr;

    return nodes.front();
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
void saveCodes(map<char, string> codes, int originalBitCount, string filename)
{
    ofstream file(filename);
    file << originalBitCount << "\n";
    file << codes.size() << "\n";

    for (auto item : codes)
    {
        file << (int)item.first << " " << item.second << endl;
    }

    file.close();
}