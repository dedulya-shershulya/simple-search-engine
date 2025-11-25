#include <cstddef>
#include <ostream>
#include <unordered_map>
#include "lib/parser.h"
#include "lib/invertedindex.h"
#include <fstream>
#include <sstream>
#include <iostream>

/*

Inverted Index File Structure

Number of files in derictory
Dictionary "file: index":
{
    file_ID file_name
    ...
}

Posting-List:
{
    term number_of_docs_in_a_list
    doc_ID number_of_term_repetitions numbers_of_lines_with_term
    ...
    ...
}

*/

int main(int argc, char** argv){
    IndexArgumentParser parse(argc, argv);
    InvertedIndex index;
    int id = 0;
    std::unordered_map<std::string, int> files;
    parse_derictory(parse.derictory_path, files, id);
    std::ofstream out_file(parse.output);
    if (!out_file.is_open()){
        std::cerr << "File is not open";
        exit(0);
    }
    for (auto file : files){
        std::ifstream in_file(file.first);
        std::string line;
        size_t counter = 0;
        size_t line_counter = 0;
        while(std::getline(in_file, line)){
            ++line_counter;
            std::istringstream iss(line);
            std::string word;
            while(iss >> word){
                ++counter;
                word = CleanWord(word);
                index.posting_list[word][file.second].increment(line_counter);
            }
        }
        index.FilesMap[file.second].len = counter;
        in_file.close();
    }
    out_file << files.size() << '\n';
    for (auto i : files){
        out_file << i.second << ' ' << i.first << ' ' << index.FilesMap[i.second].len << '\n';
    }
    index.WriteInvertedIndex(out_file);
    out_file.close();
    return 0;
}