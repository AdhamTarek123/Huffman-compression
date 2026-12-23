#include "RecursiveCompression.h"
#include "Compression.h"
#include "Decompression.h"
#include "Frequency.h"
#include "HuffmanTree.h"
#include <cstdio>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <iterator>
using namespace std;
static string readBinaryFile(string filename)
{
    ifstream file(filename, ios::binary);
    if (!file.is_open())
    return "";
   string data((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
 return data;
}
 static long long getFileSize(string filename)
{
    ifstream file(filename, ios::binary | ios::ate);
    if (!file.is_open())
    return -1;
    return static_cast<long long>(file.tellg());
}
static bool saveRoundCodes(string filename, map<char, string> codes, int bitCount)
{
    ofstream file(filename);
    if (!file.is_open())
    return false;
    file  << bitCount << endl;
    file << codes.size() << endl;
    for (auto item : codes)
    {
        file << (int)item.first << " " << item.second << endl;
    }
    file.close();
    return !file.fail();
}
bool recursiveCompress(string filename)
{
    string data = readBinaryFile(filename);

    if (data.empty())
    {
        cout << "Error: File is empty or not found\n";
        return false;
    }

    int rounds = 0;
    long long totalCodeSize = 0;

    for (int i = 1; i <= 5; i++)
    {
        map<char, int> frequency =
            calculateFrequency(data);

        Node* root = buildHuffmanTree(frequency);

        map<char, string> codes;

        generateCodes(root, "", codes);

        string bits = compressText(data, codes);

        vector<unsigned char> packedData =
            packbits(bits);

        string codeFilename = filename +
            ".round" + to_string(i) + ".cod";

        if (!saveRoundCodes(
                codeFilename, codes, bits.size()))
        {
            cout << "Error saving round codes\n";
            return false;
        }

        long long codeSize =
            getFileSize(codeFilename);

        if (codeSize < 0)
            return false;

        long long newSize =
            packedData.size() + codeSize;

        if (newSize + (rounds == 0 ? 1 : 0)
            >= static_cast<long long>(data.size()))
        {
            remove(codeFilename.c_str());

            cout << "No further compression possible\n";
            break;
        }

        cout << "Round " << i << endl;

        cout << "Before: "
             << data.size() << " bytes\n";

        cout << "After: "
             << newSize << " bytes\n";

        data = string(packedData.begin(),
                      packedData.end());

        totalCodeSize += codeSize;
        rounds++;
    }

    if (rounds == 0)
    {
        cout << "No useful compression achieved\n";
        return false;
    }

    vector<unsigned char> finalData(
        data.begin(), data.end());

    string outputFilename =
        filename + ".recursive.com";

    if (!writecompressedfile(
            outputFilename, finalData))
    {
        cout << "Error saving compressed file\n";
        return false;
    }

    ofstream info(filename + ".rounds");

    if (!info.is_open())
        return false;

    info << rounds;
    info.close();

    if (info.fail())
        return false;

    cout << "Total Rounds: " << rounds << endl;

    cout << "Final Compressed File: "
         << outputFilename << endl;

    cout << "Total Compressed Size: "
         << data.size() + totalCodeSize + 1
         << " bytes\n";

    return true;
}
bool recursiveDecompress(string filename)
{
    ifstream info(filename + ".rounds");

    int rounds = 0;

    if (!(info >> rounds) ||
        rounds < 1 || rounds > 5)
    {
        cout << "Error reading rounds\n";
        return false;
    }

    info.close();

    string data = readBinaryFile(
        filename + ".recursive.com");

    if (data.empty())
    {
        cout << "Error reading compressed file\n";
        return false;
    }

    for (int i = rounds; i >= 1; i--)
    {
        string codeFilename = filename +
            ".round" + to_string(i) + ".cod";

        int bitCount = 0;
Node* root = loadCodes(codeFilename, bitCount);

        if (root == nullptr)
        {
            cout << "Error loading codes\n";
            return false;
        }

        vector<unsigned char> packedData(
            data.begin(), data.end());

        if (bitCount <= 0 ||
            static_cast<size_t>(bitCount)
            > packedData.size() * 8)
        {
            cout << "Invalid bit count\n";
            return false;
        }

        string bits = unpackBits(
            packedData, bitCount);

        data = decompressText(bits, root);

        cout << "Decompressed Round "
             << i << endl;
    }

    ofstream output(
        filename + ".restored", ios::binary);

    if (!output.is_open())
        return false;

    output.write(data.data(), data.size());
    output.close();

    if (output.fail())
        return false;

    cout << "Recursive Decompression Successful\n";

    return true;
}