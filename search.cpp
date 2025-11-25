#include "lib/invertedindex.h"
#include "lib/parser.h"
#include <cstddef>
#include <functional>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <queue>
#include <vector>

const size_t top_K_max_size = 3;

int main(int argc, char** argv){
    SearchArgumentParser parse(argc, argv);
    InvertedIndex index;
    std::ifstream index_file(parse.inverted_index_file);
    if (!index_file.is_open()){
        std::cerr << "ERROR: Index File is not open";
        exit(0);
    }
    index.ReadInvertedIndex(index_file);

    RequestTree rt(parse.request, index);
    rt.CollectDocs();
    std::vector<std::pair<double, size_t>> counted_bm25;    

    std::vector<std::string> terms;
    std::string temp = "";
    for (char c : parse.request){
        if (c == ' ' || c == '(' || c == ')'){
            if (temp != "OR" && temp != "AND" && temp != " " && temp != ""){
                terms.emplace_back(temp);
            }
            temp = ""; 
        } else{
            temp += c;
        }
    }
    if (temp != "") terms.emplace_back(temp);

    BM25(rt.GetSet(), index, counted_bm25, terms);

    std::priority_queue<std::pair<double, size_t>, std::vector<std::pair<double, size_t>>,
            std::greater<std::pair<double, size_t>>> top_K;

    for (auto p : counted_bm25){
        if (top_K.size() < top_K_max_size){
            top_K.push(p);
        } else{
            if (p.first > top_K.top().first){
                top_K.pop();
                top_K.push(p);
            }
        }
    }

    if (top_K.size() == 0){
        std::cout << "Sorry, no files was found :(";
    } else if (top_K.size() < top_K_max_size){
        std::cout << "Some files was found, but not " << top_K_max_size << '\n';
        std::cout << "===============\n";
    } else{
        std::cout << "Found successfully\n";
        std::cout << "===============\n";
    }
    for (; !top_K.empty(); top_K.pop()){
        size_t doc = top_K.top().second;
        std::cout << "Document: " << index.FilesMap[doc].path << '\n';
        std::unordered_set<size_t> lines;
        for (const std::string& str : terms){
            if (index.posting_list[str].contains(doc)){
                for (auto n : index.posting_list[str][doc].line_numbers)
                    lines.insert(n);
            }
        }
        std::cout << "Lines: ";
        for (auto i : lines){
            std::cout << i << ' ';
        }
        std::cout << "\n===============\n";

    }
    index_file.close();
    return 0;
}