#include <iostream>
#include <string>
#include <map>
#include <vector>

#include "Frequency.h"
#include "HuffmanTree.h"
#include "Compression.h"
#include "Decompression.h"
#include "RecursiveCompression.h"
using namespace std;

int main()
{
    int choice;

cout << "\n===== Huffman System =====\n";
cout << "1. Normal Compression\n";
cout << "2. Recursive Compression\n";
cout << "3. Recursive Decompression\n";
cout << "Enter your choice: ";

cin >> choice;
cin.ignore(10000, '\n');

if (choice == 2 || choice == 3)
{
    string filename;

    cout << "Enter original filename: ";
    getline(cin, filename);

    if (choice == 2)
        return recursiveCompress(filename) ? 0 : 1;
    else
        return recursiveDecompress(filename) ? 0 : 1;
}

if (choice != 1)
{
    cout << "Invalid choice\n";
    return 1;
}
    string text;

    cout << "===== Huffman Compression =====\n";
    cout << "Enter your text: ";
    getline(cin, text);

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

    cout << "\nCompressed Text: "
        << compressed << endl;

    string decompressed = decompressTextFromCodes(compressed, codes);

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
if (writecompressedfile("hello.txt.com", packedData))
{
    cout << "Binary file saved successfully!\n";
    saveCodes(codes , compressed.size());
    decompressFile("hello.txt.com");
    vector<unsigned char> loadedData =
    readCompressedFile("hello.txt.com");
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