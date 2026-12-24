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
#include "RecursiveCompression.h"

using namespace std;

int main(int argc, char* argv[])
{
    string text;
    string outputFile = "hello.txt.com";

    // GUI / Command Line Mode
    if (argc == 3)
    {
        string mode = argv[1];
        string filename = argv[2];

        if (mode == "decompress")
        {
            return decompressFile(filename) ? 0 : 1;
        }

        if (mode == "recursive-compress")
        {
            return recursiveCompress(filename) ? 0 : 1;
        }

        if (mode == "recursive-decompress")
        {
            return recursiveDecompress(filename) ? 0 : 1;
        }

        if (mode != "compress")
        {
            cout << "Invalid mode\n";
            return 1;
        }

        outputFile = filename + ".com";

        ifstream file(filename, ios::binary);

        if (!file.is_open())
        {
            cout << "Error opening file\n";
            return 1;
        }

        text = string(
            istreambuf_iterator<char>(file),
            istreambuf_iterator<char>()
        );
    }

    // Console Mode
    else if (argc == 1)
    {
        int choice;

        cout << "\n===== Huffman System =====\n";
        cout << "1. Normal Compression\n";
        cout << "2. Recursive Compression\n";
        cout << "3. Recursive Decompression\n";
        cout << "4. Normal Decompression\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid choice\n";
            return 1;
        }

        cin.ignore(10000, '\n');

        if (choice == 2 || choice == 3 || choice == 4)
        {
            string filename;

            cout << "Enter filename: ";
            getline(cin, filename);

            if (choice == 2)
                return recursiveCompress(filename) ? 0 : 1;

            if (choice == 3)
                return recursiveDecompress(filename) ? 0 : 1;

            return decompressFile(filename) ? 0 : 1;
        }

        if (choice != 1)
        {
            cout << "Invalid choice\n";
            return 1;
        }

        cout << "Enter your text: ";
        getline(cin, text);
    }
    else
    {
        cout << "Invalid arguments\n";
        return 1;
    }

    // Error Handling
    if (text.empty())
    {
        cout << "Empty input\n";
        return 1;
    }

    // Frequency Table
    map<char, int> frequency = calculateFrequency(text);

    cout << "\nFrequency Table:\n";

    for (auto item : frequency)
    {
        cout << item.first << " : "
            << item.second << endl;
    }

    // Huffman Tree
    Node* root = buildHuffmanTree(frequency);

    // Generate Huffman Codes
    map<char, string> codes;
    generateCodes(root, "", codes);

    cout << "\nHuffman Codes:\n";

    for (auto item : codes)
    {
        cout << item.first << " : "
            << item.second << endl;
    }

    // Compression
    string compressed = compressText(text, codes);

    cout << "\nCompressed Text: "
        << compressed << endl;

    // Decompression
    string decompressed =
        decompressTextFromCodes(compressed, codes);

    cout << "\nDecompressed Text: "
        << decompressed << endl;

    // Compression Statistics
    cout << "\nOriginal Size: "
        << text.size() * 8 << " bits";

    cout << "\nEncoded Size: "
        << compressed.size() << " bits\n";

    // Bit Packing
    vector<unsigned char> packedData = packbits(compressed);

    cout << "\nPacked Size: "
        << packedData.size() << " bytes\n";

    if (packedData.size() > text.size())
    {
        cout << "Error: compressed file is larger than original file\n";
        return 1;
    }

    // Save Compressed File
    if (writecompressedfile(outputFile, packedData))
    {
        cout << "Binary file saved successfully!\n";

        saveCodes(
            codes,
            compressed.size(),
            outputFile + ".cod"
        );

        if (!decompressFile(outputFile))
        {
            cout << "Error decompressing file!\n";
            return 1;
        }

        vector<unsigned char> loadedData =
            readCompressedFile(outputFile);

        string unpacked =
            unpackBits(loadedData, compressed.size());

        string restoredText =
            decompressText(unpacked, root);

        cout << "\nDecompressed From File: "
            << restoredText << "\n";

        if (restoredText != text)
        {
            cout << "Verification failed!\n";
            return 1;
        }
    }
    else
    {
        cout << "Error saving binary file!\n";
        return 1;
    }

    return 0;
}