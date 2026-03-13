#include "huffman.h"
#include <iostream>

using namespace std;

HuffmanNode::HuffmanNode(char ch, int freq)
    : ch(ch), freq(freq), left(nullptr), right(nullptr) {}

bool Compare::operator()(HuffmanNode* a, HuffmanNode* b) {
    return a->freq > b->freq;
}

HuffmanNode* buildHuffmanTree(const unordered_map<char, int>& freqMap) {
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> pq;

    for (const auto& pair : freqMap) {
        pq.push(new HuffmanNode(pair.first, pair.second));
    }

    if (pq.size() == 1) {
        HuffmanNode* only = pq.top(); pq.pop();
        HuffmanNode* root = new HuffmanNode('\0', only->freq);
        root->left = only;
        return root;
    }

    while (pq.size() > 1) {
        HuffmanNode* left  = pq.top(); pq.pop();
        HuffmanNode* right = pq.top(); pq.pop();

        HuffmanNode* merged = new HuffmanNode('\0', left->freq + right->freq);
        merged->left  = left;
        merged->right = right;
        pq.push(merged);
    }

    return pq.top();
}

void generateCodes(HuffmanNode* root, const string& code,
                   unordered_map<char, string>& codes) {
    if (!root) return;

    if (!root->left && !root->right) {
        codes[root->ch] = code.empty() ? "0" : code;
        return;
    }

    generateCodes(root->left,  code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

void freeTree(HuffmanNode* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}
