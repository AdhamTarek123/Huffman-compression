#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <fstream>
#include <iterator>
#include "Frequency.h"
#include "HuffmanTree.h"
#include "Compression.h"
#include "Decompression.h"

using namespace std;

int main(int argc, char* argv[])
{
    string text;
string outputFile ="hello.txt.com";
    if (argc == 3)
{
    string mode = argv[1];
    string filename = argv[2];
outputFile = filename + ".com";
    if (mode == "decompress")
    {
        return decompressFile(filename) ? 0 : 1;
    }

    ifstream file(filename, ios::binary);

    if (!file.is_open())
    {
        cout << "Error opening file\n";
        return 1;
    }

    text = string(istreambuf_iterator<char>(file),
                  istreambuf_iterator<char>());
}
else
{
    cout << "Enter your text: ";
    getline(cin, text);
}

if (text.empty())
{
    cout << "Empty input\n";
    return 1;
}
    map<char, int> frequency = calculateFrequency(text);

    cout << "\nFrequency Table:\n";
    for (auto item : frequency)
    {
        cout << item.first << " : "
            << item.second << endl;
    }

    Node* root = buildHuffmanTree(frequency);

    map<char, string> codes;
    generateCodes(root, "", codes);

    cout << "\nHuffman Codes:\n";
    for (auto item : codes)
    {
        cout << item.first << " : "
            << item.second << endl;
    }

    string compressed = compressText(text, codes);
saveCodes(codes, compressed.size(), outputFile + ".cod");
    cout << "\nCompressed Text: "
        << compressed << endl;

   map<char, string> loadedCodes = loadCodes(outputFile + ".cod");

    string decompressed = decompressTextFromCodes(compressed, loadedCodes);

    cout << "\nDecompressed Text: "
        << decompressed << endl;

    cout << "\nOriginal Size: "
        << text.size() * 8 << " bits";

    cout << "\nEncoded Size: "
        << compressed.size() << " bits\n";

    vector<unsigned char> packedData = packbits(compressed);

cout << "\nPacked Size: "
     << packedData.size() << " bytes\n";
if (packedData.size() > text.size())
{
    cout << "error: compressed file is larger than original file\n";
    return 1;
}
if (writecompressedfile(outputFile, packedData))
{
    cout << "Binary file saved successfully!\n";
   saveCodes(codes, compressed.size(), outputFile + ".cod");
    decompressFile(outputFile);
    vector<unsigned char> loadedData =
    readCompressedFile(outputFile);
    string unpacked = unpackBits(loadedData, compressed.size());
    string restoredText = decompressText(unpacked, root);
    cout << "\nDecompressed From File: " << restoredText << "\n";
}
else
{
    cout << "Error saving binary file!\n";
}
    return 0;
}