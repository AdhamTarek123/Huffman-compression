#include "Compression.h"
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>

using namespace std;

string compressText(string text, map<char, string> codes)
{
    string compressed;

    for (char c : text)
    {
        auto it = codes.find(c);

        if (it == codes.end())
        {
            cerr << "Error: Character code not found!\n";
            return "";
        }

        compressed += it->second;
    }

    return compressed;
}

vector<unsigned char> packbits(string bits)
{
    vector<unsigned char> packedData;
    unsigned char byte = 0;
    int count = 0;

    for (char bit : bits)
    {
        if (bit != '0' && bit != '1')
            continue;

        byte = (byte << 1) | (bit - '0');
        count++;

        if (count == 8)
        {
            packedData.push_back(byte);
            byte = 0;
            count = 0;
        }
    }

    if (count > 0)
    {
        byte = byte << (8 - count);
        packedData.push_back(byte);
    }

    return packedData;
}

bool writecompressedfile(
    string filename,
    const vector<unsigned char>& packedData)
{
    ofstream file(filename, ios::binary);

    if (!file)
        return false;

    for (unsigned char byte : packedData)
        file.put(static_cast<char>(byte));

    return file.good();
}