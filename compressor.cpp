#include "huffman.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

bool compressFile(const string& inputFile, const string& outputFile) {
    
    ifstream fin(inputFile, ios::binary);
    if (!fin.is_open()) {
        cerr << "Error: cannot open input file '" << inputFile << "'\n";
        return false;
    }

    ostringstream ss;
    ss << fin.rdbuf();
    string text = ss.str();
    fin.close();

    if (text.empty()) {
        cerr << "Error: input file is empty.\n";
        return false;
    }

    unordered_map<char, int> freqMap;
    for (char c : text) {
        freqMap[c]++;
    }

    HuffmanNode* root = buildHuffmanTree(freqMap);
    unordered_map<char, string> codes;
    generateCodes(root, "", codes);

    ofstream fout(outputFile, ios::binary);
    if (!fout.is_open()) {
        cerr << "Error: cannot open output file '" << outputFile << "'\n";
        freeTree(root);
        return false;
    }

    uint32_t uniqueCount = static_cast<uint32_t>(codes.size());
    fout.write(reinterpret_cast<const char*>(&uniqueCount), sizeof(uniqueCount));

    for (const auto& pair : codes) {
        char ch = pair.first;
        const string& code = pair.second;
        uint8_t codeLen = static_cast<uint8_t>(code.size());

        fout.write(&ch, sizeof(ch));
        fout.write(reinterpret_cast<const char*>(&codeLen), sizeof(codeLen));
        fout.write(code.data(), codeLen);
    }

    uint32_t totalChars = static_cast<uint32_t>(text.size());
    fout.write(reinterpret_cast<const char*>(&totalChars), sizeof(totalChars));

    string bitStream;
    bitStream.reserve(text.size() * 4); 
    for (char c : text) {
        bitStream += codes[c];
    }

    unsigned char currentByte = 0;
    int bitCount = 0;
    for (char bit : bitStream) {
        currentByte = (currentByte << 1) | (bit - '0');
        bitCount++;
        if (bitCount == 8) {
            fout.write(reinterpret_cast<const char*>(&currentByte), 1);
            currentByte = 0;
            bitCount = 0;
        }
    }
   
    if (bitCount > 0) {
        currentByte <<= (8 - bitCount);
        fout.write(reinterpret_cast<const char*>(&currentByte), 1);
    }

    fout.close();

    ifstream checkOut(outputFile, ios::binary | ios::ate);
    streamsize compressedSize = checkOut.tellg();
    checkOut.close();

    streamsize originalSize = static_cast<streamsize>(text.size());
    double ratio = 100.0 * (1.0 - static_cast<double>(compressedSize) / originalSize);

    cout << "Compression complete!\n";
    cout << "  Original size  : " << originalSize   << " bytes\n";
    cout << "  Compressed size: " << compressedSize  << " bytes\n";
    cout << "  Compression    : " << ratio           << " %\n";

    freeTree(root);
    return true;
}
