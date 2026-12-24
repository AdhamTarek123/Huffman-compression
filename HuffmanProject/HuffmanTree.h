#pragma once
#include <iostream>
#include <string>
#include <map>
#include <queue>
using namespace std;

struct Node
{
    char ch;
    int freq;
    Node* left;
    Node* right;
};

struct Compare
{
    bool operator()(Node* a, Node* b)
    {
        return a->freq > b->freq;
    }
};

Node* buildHuffmanTree(map<char, int> frequency);

void generateCodes(Node* root, string code,
    map<char, string>& codes);
void saveCodes(map<char, string> codes, int originalBitCount, string filename = "codes.cod");