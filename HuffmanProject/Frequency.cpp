#include "Frequency.h"

map<char, int> calculateFrequency(string text)
{
    map<char, int> frequency;

    for (char c : text)
    {
        frequency[c]++;
    }

    return frequency;
}

map<char, int> calculateFileFrequency(string fileName)
{
    map<char, int> frequency;

    ifstream file(fileName, ios::binary);

    if (!file.is_open())
    {
        throw runtime_error("Error opening file!");
    }

    char byte;

    while (file.get(byte))
    {
        frequency[byte]++;
    }

    file.close();

    return frequency;
}