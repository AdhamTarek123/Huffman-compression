#pragma once
#include <vector>
#include "HuffmanTree.h"
#include <string>
#include <map>

using namespace std;

string decompressText(string compressed, Node* root);

map<char, string> loadCodes(string filename);

string decompressTextFromCodes(
    string compressed,
    map<char, string> codes
);


vector<unsigned char> readCompressedFile(string filename);

string unpackBits(
    const vector<unsigned char>& packedData,
    int originalBitCount
);

Node* loadCodes(string filename, int& originalBitCount);

bool decompressFile(string filename);
