#include "document.h"

bool DocInfo::operator==(const DocInfo& other) const{
    return word_count == other.word_count && line_numbers == other.line_numbers;
}

void DocInfo::increment(size_t line_num){
    ++word_count;
    line_numbers.emplace(line_num);
}