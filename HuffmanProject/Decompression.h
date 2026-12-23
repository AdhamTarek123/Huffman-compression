#pragma once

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