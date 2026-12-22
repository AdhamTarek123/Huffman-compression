#pragma once
#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <stdexcept>

using namespace std;

map<char, int> calculateFrequency(string text);

map<char, int> calculateFileFrequency(string fileName);