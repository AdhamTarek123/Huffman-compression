#include "Decompression.h"
#include <fstream>
#include <exception>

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
Node*loadCodes(string filename, int& originalBitCount)
{
    ifstream file(filename);
    if (!file.is_open())
    return nullptr;
    int count;
    if(!(file >> originalBitCount >> count))
    return nullptr;
    Node* root =new Node{'\0',0,nullptr,nullptr};
    for(int i=0;i< count;i++)
    {
        int character;
        string code;
        if(!(file >> character >> code))
        return nullptr;
        Node* current = root;
        for(char bit : code)
        {
            if(bit=='0')
            {
                if (current->left==nullptr)
                current->left=new Node{'\0',0,nullptr,nullptr};
                current = current->left;
                
            }
            else if (bit =='1')
            {
                 if (current->right==nullptr)
                current->right=new Node{'\0',0,nullptr,nullptr};
                current = current->right;

            }
            else
            return nullptr;
        }
        current->ch = static_cast<char>(character);
    }
file.close();
return root;


}
bool decompressFile(string filename)
{
   int originalBitcount = 0;
Node* root = loadCodes(filename + ".cod", originalBitcount);
    if (root == nullptr)
    {
        cout << "Error loading codes\n";
        return false;
    }
   vector<unsigned char> packedData;

try
{
    packedData = readCompressedFile(filename);
}
catch (const std::exception& e)
{
    cout << "Error: " << e.what() << endl;
    return false;
}
     string bits;

try
{
    bits = unpackBits(packedData, originalBitcount);
}
catch (const std::exception& e)
{
    cout << "Error: " << e.what() << endl;
    return false;
}
     string text = decompressText(bits, root);
     ofstream file("restored.txt", ios::binary);
     if(!file.is_open())
     return false;
file << text;
file.close();
cout << "File decompressedbsucessfully!\n";
return true;

}