#pragma once
#include <unordered_map>
#include <vector>
#include <set>
#include <fstream>
#include <cstddef>
#include <sstream>
#include <string>
#include <iostream>

#include "document.h"

class InvertedIndex{
public:
    float avgdl = 0;
    std::unordered_map<size_t, Doc> FilesMap;
    std::unordered_map<std::string, std::unordered_map<size_t, DocInfo>> posting_list;

    void WriteInvertedIndex(std::ofstream& stream);

    void ReadInvertedIndex(std::ifstream& stream);

    void PrintInvertedIndex();
};