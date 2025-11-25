#pragma once
#include <iostream>
#include <set>

struct DocInfo{
    size_t word_count;
    std::set<size_t> line_numbers;

    void increment(size_t line_num);

    bool operator==(const DocInfo& other) const;
};

struct Doc{
    std::string path;
    size_t len;
};