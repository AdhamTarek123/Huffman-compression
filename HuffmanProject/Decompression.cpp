#include "Decompression.h"
#include <fstream>

using namespace std;

string decompressText(string compressed, Node* root)
{
    string text;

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
        else if (bit == '1')
            current = current->right;
        else
            return "";

        if (current == nullptr)
            return "";

        if (current->left == nullptr &&
            current->right == nullptr)
        {
            text += current->ch;
            current = root;
        }
    }

    return text;
}

map<char, string> loadCodes(string filename)
{
    map<char, string> codes;
    ifstream file(filename);

    if (!file)
        return codes;

    int ascii;
    string code;

    while (file >> ascii >> code)
    {
        if (ascii >= 0 && ascii <= 255)
            codes[static_cast<char>(ascii)] = code;
    }

    return codes;
}

string decompressTextFromCodes(
    string compressed,
    map<char, string> codes)
{
    string text;
    string currentCode;

    map<string, char> reverseCodes;

    for (auto item : codes)
        reverseCodes[item.second] = item.first;

    for (char bit : compressed)
    {
        if (bit != '0' && bit != '1')
            return "";

        currentCode += bit;

        auto it = reverseCodes.find(currentCode);

        if (it != reverseCodes.end())
        {
            text += it->second;
            currentCode.clear();
        }
    }

    if (!currentCode.empty())
        return "";

    return text;
}