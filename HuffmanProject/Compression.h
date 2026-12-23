#pragma once
#include <string>
#include <map>
using namespace std;
    string compressText(string text, map<char, string> codes);
    vector<unsigned char> packbits(string bits);
    bool writecompressedfile(string filename,const vector<unsigned char>& packeddata);