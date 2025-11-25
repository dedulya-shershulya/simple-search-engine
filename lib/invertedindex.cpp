#include "invertedindex.h"
#include <cstdio>
#include <sstream>

void InvertedIndex::WriteInvertedIndex(std::ofstream& stream){
    for (auto node : posting_list){
        stream << node.first << ' ' << node.second.size() << '\n';
        for (auto p : node.second){
            stream << p.first << ' ' << p.second.word_count;
            for (auto i : p.second.line_numbers){
                stream << ' ' << i;
            }
            stream << '\n';
        }
    }
}

void InvertedIndex::ReadInvertedIndex(std::ifstream& stream){
    size_t documents_count;
    std::string str;
    std::getline(stream, str);
    documents_count = std::stoi(str);
    std::string line;
    size_t doc_ID;
    size_t doc_len;
    std::string doc_path;
    for (int i = 0; i < documents_count; ++i){
        std::getline(stream, line);
        std::istringstream iss(line);
        iss >> doc_ID >> doc_path >> doc_len;
        FilesMap[doc_ID].len = doc_len;
        FilesMap[doc_ID].path = doc_path;
        avgdl += doc_len;
    }
    avgdl /= documents_count;
    std::string term;
    size_t list_size;
    std::string line_2;
    size_t frequency;
    size_t line_number;
    while(std::getline(stream, line)){
        std::istringstream iss(line);
        iss >> term >> list_size;
        for (int i = 0; i < list_size; ++i){
            std::getline(stream, line_2);
            std::istringstream iss2(line_2);
            iss2 >> doc_ID >> frequency;
            posting_list[term][doc_ID].word_count = frequency;
            while(iss2 >> line_number){
                posting_list[term][doc_ID].line_numbers.emplace(line_number);
            }
        }
    }
}

void InvertedIndex::PrintInvertedIndex(){
    std::cout << FilesMap.size() << '\n';
    for (auto p : FilesMap){
        std::cout << p.first << ' ' << p.second.path << ' ' << p.second.len << '\n';
    }
    for (auto node : posting_list){
        std::cout << node.first << ' ' << node.second.size() << '\n';
        for (auto p : node.second){
            std::cout << p.first << ' ' << p.second.word_count << ": ";
            for (auto i : p.second.line_numbers){
                std::cout << i << ' ';
            }
            std::cout << '\n';
        }
    }
}