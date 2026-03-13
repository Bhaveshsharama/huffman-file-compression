#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include <unordered_map>
#include <queue>
#include <vector>

using namespace std;

struct HuffmanNode {
    char ch;              
    int freq;         
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char ch, int freq);
};

struct Compare {
    bool operator()(HuffmanNode* a, HuffmanNode* b);
};


HuffmanNode* buildHuffmanTree(const unordered_map<char, int>& freqMap);

void generateCodes(HuffmanNode* root, const string& code,
                   unordered_map<char, string>& codes);

void freeTree(HuffmanNode* root);

bool compressFile(const string& inputFile, const string& outputFile);

bool decompressFile(const string& inputFile, const string& outputFile);

#endif 
