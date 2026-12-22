#include "Compression.h"

string compressText(string text,
    map<char, string> codes)
{
    string compressed = "";

    for (char c : text)
    {
        compressed += codes.at(c);
    }

    return compressed;
}