#pragma once

#include <iostream>
#include <string>
#include <map>
#include <vector>

using namespace std;

string compressText(string text, map<char, string> codes);

vector<unsigned char> packbits(string bits);

bool writecompressedfile(
    string filename,
    const vector<unsigned char>& packedData
);