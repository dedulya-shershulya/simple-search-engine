#include "parser.h"
#include <sstream>
#include <string_view>
#include <cmath>

IndexArgumentParser::IndexArgumentParser(int argc, char** argv){
    for (int i = 1; i < argc; ++i){
        if (strcmp(argv[i], "--input") == 0){
            derictory_path = argv[i + 1];
            ++i;
        } else if(strcmp(argv[i], "--output") == 0){
            output = argv[i + 1];
            ++i;
        }
    }
}

SearchArgumentParser::SearchArgumentParser(int argc, char** argv){
    for (int i = 1; i < argc; ++i){
        if (!strcmp(argv[i], "--input")){
            inverted_index_file = argv[i + 1];
            ++i;
        } else if(!strcmp(argv[i], "--request")){
            for (int j = i + 1; j < argc; ++j){
                request += argv[j];
                if (j != argc - 1)
                    request += ' ';
            }
            break;
        }
    }
}

void parse_derictory(const fs::path& derictory_path, std::unordered_map<std::string, int>& files, int& id){
    for (const auto& entry : fs::recursive_directory_iterator(derictory_path)) {
        if (entry.is_regular_file()) {
            files[entry.path().string()] = id++;
        }
    }
}

std::string CleanWord(const std::string& word) {
    std::string cleaned;
    for (char ch : word) {
        if (std::isalnum(static_cast<unsigned char>(ch))) {
            cleaned += std::tolower(static_cast<unsigned char>(ch));
        }
    }
    return cleaned;
}

RequestTree::RequestTree(std::string_view request, InvertedIndex& index){
    root = BuildTree(request, index);
}

RequestTree::Node* RequestTree::BuildTree(std::string_view request, InvertedIndex& index){
    size_t last_OR = 0;
    size_t last_AND = 0;
    int count = 0;
    while (request[0] == '(' && request[request.size() - 1] == ')'){
        request = request.substr(1, request.size() - 2);
    }
    for (int i = request.size() - 1; i >= 0; --i){
        if (request[i] == ')'){
            ++count;
        } else if (request[i] == '('){
            --count;
        } else if(last_AND == 0 && i - 2 >= 0 && count == 0 && request.substr(i - 2, 3) == "AND"){
            last_AND = i - 2;
        } else if(last_OR == 0 && i - 1 >= 0 && count == 0 && request.substr(i - 1, 2) == "OR"){
            last_OR = i - 1;
        } else if(last_OR){
            break;
        }
    }
    Node* temp = new Node();
    if (last_OR){
        temp->tag = 'o';
        temp->left = BuildTree(request.substr(0, last_OR - 1), index); 
        temp->right = BuildTree(request.substr(last_OR + 3), index);
    } else if(last_AND){
        temp->tag = 'a';
        temp->left = BuildTree(request.substr(0, last_AND - 1), index);
        temp->right = BuildTree(request.substr(last_AND + 4), index);
    } else{
        temp->tag = 'n';
        temp->term = request;
        for (auto p : index.posting_list[temp->term]){
            temp->docs.insert(p.first);
        };
    }
    return temp;
}

void RequestTree::CollectDocs(){
    postorder(root);
}

void RequestTree::postorder(Node* x){
    if (x->left && x->right){
        postorder(x->left);
        postorder(x->right);
        // std::cout << x->tag;
        // if (x->tag == 'n'){
        //     std::cout << ' ' << x->term << ": ";
        //     for (auto d : x->docs){
        //         std::cout << d << ' ';
        //     }
        // }
        // std::cout << '\n';
        if (x->tag == 'o'){
            for (auto d : x->left->docs){
                x->docs.insert(d);
            }
            for (auto d : x->right->docs){
                x->docs.insert(d);
            }
        } else if (x->tag == 'a'){
            for (auto d : x->left->docs){
                if (x->right->docs.contains(d)){
                    x->docs.insert(d);
                }
            }
        }
        x->left->docs.clear();
        x->right->docs.clear();
    }
}

std::unordered_set<size_t>& RequestTree::GetSet(){
    return root->docs;
}

void RequestTree::clear(Node* x){
    if (x){
        clear(x->left);
        clear(x->right);
        delete x;
    }
}

RequestTree::~RequestTree(){
    clear(root);
}

void BM25(std::unordered_set<size_t>& docs, InvertedIndex& index
    , std::vector<std::pair<double, size_t>>& res, std::vector<std::string>& terms){
    const double k = 1.6;
    const double b = 0.75;
    const double total_docs = index.FilesMap.size();
    for (auto doc : docs){
        double bm25 = 0;
        double idf = 0;
        for (const auto& term : terms){
            if (index.posting_list[term].contains(doc)){
                size_t word_count = index.posting_list[term][doc].word_count;
                size_t doc_len = index.FilesMap[doc].len;
                idf = std::log2((total_docs - index.posting_list[term].size() + 0.5) / (index.posting_list[term].size() + 0.5) + 1);
                bm25 += idf * (word_count * (k + 1))/(word_count + (1 - b + b * (doc_len / index.avgdl)));
            }
        }
        res.emplace_back(bm25, doc);
    }
}