#include "Decompression.h"
#include <fstream>
#include <stdexcept>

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

vector<unsigned char> readCompressedFile(string filename)
{
    ifstream file(filename, ios::binary);

    if (!file)
        throw runtime_error("Cannot open compressed file");

    vector<unsigned char> packedData;
    char byte;

    while (file.get(byte))
    {
        packedData.push_back(
            static_cast<unsigned char>(byte));
    }

    file.close();

    return packedData;
}

string unpackBits(const vector<unsigned char>& packedData,
                  int originalBitCount)
{
    string bits = "";

    if (originalBitCount < 0 ||
        static_cast<size_t>(originalBitCount) > packedData.size() * 8)
        throw runtime_error("Invalid bit count");

    for (unsigned char byte : packedData)
    {
        for (int i = 7; i >= 0; i--)
        {
            if ((byte >> i) & 1)
                bits += '1';
            else
                bits += '0';
        }
    }

    bits.resize(originalBitCount);

    return bits;
}