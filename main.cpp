#include "huffman.h"
#include <iostream>
#include <string>

using namespace std;

void printUsage(const string& programName) {
    cout << "Huffman File Compression Tool\n\n"
         << "Usage:\n"
         << "  " << programName << " compress   <input_file>  <output_file>\n"
         << "  " << programName << " decompress <input_file>  <output_file>\n\n"
         << "Examples:\n"
         << "  " << programName << " compress   input.txt     compressed.bin\n"
         << "  " << programName << " decompress compressed.bin output.txt\n";
}

int main(int argc, char* argv[]) {
   
    if (argc != 4) {
        printUsage(argv[0]);
        return 1;
    }

    string command    = argv[1];
    string inputFile  = argv[2];
    string outputFile = argv[3];

    if (command == "compress") {
        if (!compressFile(inputFile, outputFile)) {
            cerr << "Compression failed.\n";
            return 1;
        }
    } else if (command == "decompress") {
        if (!decompressFile(inputFile, outputFile)) {
            cerr << "Decompression failed.\n";
            return 1;
        }
    } else {
        cerr << "Error: unknown command '" << command << "'\n\n";
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}
