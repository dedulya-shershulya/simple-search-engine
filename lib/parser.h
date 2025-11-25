#pragma once
#include <filesystem>
#include <string>
#include <string_view>
#include <unordered_map>
#include <cstring>
#include <unordered_set>
#include <set>
#include "invertedindex.h"

namespace fs = std::filesystem;

struct IndexArgumentParser{
    fs::path derictory_path;
    std::string output;
    IndexArgumentParser(int argc, char** argv);
};

struct SearchArgumentParser{
    fs::path inverted_index_file;
    std::string request = "";
    SearchArgumentParser(int argc, char** argv);
};

void parse_derictory(const fs::path& derictory_path, std::unordered_map<std::string, int>& files, int& id);

std::string CleanWord(const std::string& word);

class RequestTree{
private:
    struct Node{
        Node* right = nullptr;
        Node* left = nullptr;
        char tag;
        std::string term;
        std::unordered_set<size_t> docs;
    };

    Node* BuildTree(std::string_view request, InvertedIndex& index);

    void postorder(Node* x);

    Node* root = nullptr;

public:

    std::unordered_map<std::string_view, std::unordered_set<size_t>> mini_posting_list;

    explicit RequestTree(std::string_view request, InvertedIndex& index);

    void CollectDocs();

    void inorder(Node* x);

    void clear(Node* x);

    std::unordered_set<size_t>& GetSet();

    ~RequestTree();
};

void BM25(std::unordered_set<size_t>& docs, InvertedIndex& index
    , std::vector<std::pair<double, size_t>>& res, std::vector<std::string>& terms);