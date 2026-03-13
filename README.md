# Huffman File Compression Tool

A command-line tool that compresses and decompresses text files using the **Huffman Coding** algorithm. Built in C++ with STL structures (`priority_queue`, `unordered_map`, `vector`).

---

## Project Structure

```
huffman-compressor/
├── main.cpp          — CLI entry point & argument parsing
├── huffman.h         — Huffman node struct, function declarations
├── huffman.cpp       — Tree construction, code generation, cleanup
├── compressor.cpp    — Compression pipeline (read → encode → write)
├── decompressor.cpp  — Decompression pipeline (read → decode → write)
└── README.md         — This file
```

## How It Works

### Compression

1. Read the input text file into memory.
2. Count the frequency of every character.
3. Build a **min-heap** (priority queue) of Huffman nodes; repeatedly merge the two lightest nodes until a single tree remains.
4. Walk the tree to generate **prefix-free binary codes** for each character.
5. Write a small header (frequency table + character count) to the output file so the decompressor can rebuild the tree.
6. Encode every character using its Huffman code, pack the bits into bytes, and write them to the output file.

### Decompression

1. Read the header from the compressed file and reconstruct the frequency map.
2. Rebuild the identical Huffman tree.
3. Read the encoded bytes bit-by-bit, walking the tree; emit a character each time a leaf is reached.
4. Stop after the original character count is reached and write the result.

---

## Compilation

Requires a C++ compiler with C++11 support or later.

```bash
cd huffman-compressor
g++ *.cpp -o compressor
```

On Windows with MinGW:

```cmd
cd huffman-compressor
g++ *.cpp -o compressor.exe
```

---

## Usage

```
compressor compress   <input_file>  <output_file>
compressor decompress <input_file>  <output_file>
```

### Examples

**Compress a file:**

```bash
./compressor compress input.txt compressed.bin
```

Output:

```
Compression complete!
  Original size  : 1234 bytes
  Compressed size: 678 bytes
  Compression    : 45.06 %
```

**Decompress a file:**

```bash
./compressor decompress compressed.bin output.txt
```

Output:

```
Decompression complete!
  Characters decoded: 1234
  Output file       : output.txt
```

---

## Compressed File Format

| Section          | Type       | Description                         |
| ---------------- | ---------- | ----------------------------------- |
| Unique count     | `uint32`   | Number of unique characters         |
| Frequency table  | `char + uint32` × N | Character–frequency pairs    |
| Total characters | `uint32`   | Original text length                |
| Encoded data     | bytes      | Huffman-coded bit stream            |

---

## Notes

- The compressed file stores the full frequency table in the header, so no separate codebook file is needed.
- Padding bits in the last byte are ignored during decompression because the decoder stops after emitting `totalChars` characters.
- Works correctly on files with a single unique character.
