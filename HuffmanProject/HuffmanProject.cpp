#include <iostream>
#include <string>
#include <map>
#include <vector>

#include "Frequency.h"
#include "HuffmanTree.h"
#include "Compression.h"
#include "Decompression.h"

using namespace std;

int main()
{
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
    saveCodes(codes);

    cout << "\nHuffman Codes:\n";
    for (auto item : codes)
    {
        cout << item.first << " : "
            << item.second << endl;
    }

    string compressed = compressText(text, codes);

    cout << "\nCompressed Text: "
        << compressed << endl;

    map<char, string> loadedCodes = loadCodes("codes.cod");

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

    if (writecompressedfile("compressed.bin", packedData))
    {
        cout << "Binary file saved successfully!\n";
    }
    else
    {
        cout << "Error saving binary file!\n";
    }

    return 0;
}