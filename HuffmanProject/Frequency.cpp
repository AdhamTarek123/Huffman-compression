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