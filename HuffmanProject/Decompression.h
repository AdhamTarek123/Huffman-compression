#pragma once
#include "HuffmanTree.h"
#include <string>
#include <vector>
using namespace std;
string decompressText(string compressed, Node* root);
vector<unsigned char> readCompressedFile(string filename);
string unpackBits(const vector<unsigned char>& packedData, int originalBitcount);
Node* loadCodes(string filename, int& originalBitCount);
bool decompressFile(string filename);