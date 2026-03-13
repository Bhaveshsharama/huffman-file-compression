
#include "huffman.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

static HuffmanNode* buildTreeFromCodes(
        const unordered_map<char, string>& codeTable) {

    HuffmanNode* root = new HuffmanNode('\0', 0);

    for (const auto& pair : codeTable) {
        char ch = pair.first;
        const string& code = pair.second;

        HuffmanNode* current = root;
        for (char bit : code) {
            if (bit == '0') {
                if (!current->left)
                    current->left = new HuffmanNode('\0', 0);
                current = current->left;
            } else {
                if (!current->right)
                    current->right = new HuffmanNode('\0', 0);
                current = current->right;
            }
        }
        current->ch = ch;
    }

    return root;
}

bool decompressFile(const string& inputFile, const string& outputFile) {

    ifstream fin(inputFile, ios::binary);
    if (!fin.is_open()) {
        cerr << "Error: cannot open compressed file '" << inputFile << "'\n";
        return false;
    }

    
    uint32_t uniqueCount = 0;
    fin.read(reinterpret_cast<char*>(&uniqueCount), sizeof(uniqueCount));

    unordered_map<char, string> codeTable;
    for (uint32_t i = 0; i < uniqueCount; i++) {
        char ch;
        uint8_t codeLen;
        fin.read(&ch, sizeof(ch));
        fin.read(reinterpret_cast<char*>(&codeLen), sizeof(codeLen));

        string code(codeLen, ' ');
        fin.read(&code[0], codeLen);
        codeTable[ch] = code;
    }

    
    uint32_t totalChars = 0;
    fin.read(reinterpret_cast<char*>(&totalChars), sizeof(totalChars));

    if (codeTable.empty() || totalChars == 0) {
        cerr << "Error: compressed file header is invalid.\n";
        fin.close();
        return false;
    }

  
    HuffmanNode* root = buildTreeFromCodes(codeTable);

    vector<unsigned char> encodedBytes(
        (istreambuf_iterator<char>(fin)),
        istreambuf_iterator<char>());
    fin.close();

    string decoded;
    decoded.reserve(totalChars);

    HuffmanNode* current = root;
    uint32_t charsDecoded = 0;

    for (unsigned char byte : encodedBytes) {
       
        for (int bit = 7; bit >= 0 && charsDecoded < totalChars; bit--) {
            bool isOne = (byte >> bit) & 1;
            current = isOne ? current->right : current->left;

            if (!current->left && !current->right) {
                decoded += current->ch;
                charsDecoded++;
                current = root;
            }
        }
        if (charsDecoded >= totalChars) break;
    }

    ofstream fout(outputFile, ios::binary);
    if (!fout.is_open()) {
        cerr << "Error: cannot open output file '" << outputFile << "'\n";
        freeTree(root);
        return false;
    }

    fout.write(decoded.data(), decoded.size());
    fout.close();

    cout << "Decompression complete!\n";
    cout << "  Characters decoded: " << charsDecoded << "\n";
    cout << "  Output file       : " << outputFile   << "\n";

    freeTree(root);
    return true;
}
