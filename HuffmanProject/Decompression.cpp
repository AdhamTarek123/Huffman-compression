#include "Decompression.h"

string decompressText(string compressed, Node* root)
{
    string text = "";

    if (root == nullptr)
        return text;

    if (root->left == nullptr && root->right == nullptr)
    {
        for (char bit : compressed)
            text += root->ch;

        return text;
    }

    Node* current = root;

    for (char bit : compressed)
    {
        if (bit == '0')
            current = current->left;
        else
            current = current->right;

        if (current->left == nullptr &&
            current->right == nullptr)
        {
            text += current->ch;
            current = root;
        }
    }

    return text;
}