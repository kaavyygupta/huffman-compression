# File Compression Tool (Huffman Coding)

A lossless text file compressor and decompressor implemented in C++ using Huffman coding — a greedy algorithm that assigns shorter bit sequences to more frequent characters.

## How It Works

Huffman coding builds a binary tree where:
- Frequent characters → short codes (e.g. `e` = `10`)
- Rare characters → longer codes (e.g. `z` = `110100`)

This reduces the total number of bits needed to represent the file.

```
Original:  "aabbbcccc" → 9 bytes (72 bits)
Compressed: ~18 bits (including the header)
```

## Build

```bash
make
```

Or manually:

```bash
g++ -std=c++17 -O2 -o compress src/main.cpp src/huffman.cpp
```

## Usage

```bash
# Compress a file
./compress encode input.txt output.huff

# Decompress
./compress decode output.huff restored.txt

# Show compression stats
./compress stats input.txt
```

## Example Output

```
$ ./compress encode test/sample.txt out.huff
Original size:    4,096 bytes
Compressed size:  2,318 bytes
Ratio:            56.6% — saved 1,778 bytes

Frequency table (top 5):
  ' ' (space) : 612 occurrences → code: 00
  'e'         : 387 occurrences → code: 010
  't'         : 291 occurrences → code: 011
  'a'         : 240 occurrences → code: 100
  'o'         : 198 occurrences → code: 1010
```

## Implementation Details

### Compression (`encode`)
1. Read file and count character frequencies
2. Build a min-heap (priority queue) of leaf nodes
3. Merge two lowest-frequency nodes until one tree remains
4. Generate prefix-free binary codes by traversing the tree
5. Write header (frequency table) + encoded bit stream to output

### Decompression (`decode`)
1. Read frequency table from header
2. Rebuild the Huffman tree
3. Read bits one by one, traverse tree to decode each character
4. Write decoded characters to output file

## Project Structure

```
huffman-compression/
├── src/
│   ├── main.cpp        # CLI: encode / decode / stats
│   ├── huffman.h       # HuffmanTree class + Node struct
│   └── huffman.cpp     # Tree construction, encoding, bit I/O
├── test/
│   └── sample.txt      # Test file
├── Makefile
└── README.md
```

## Complexity

| Step | Time | Space |
|------|------|-------|
| Frequency count | O(n) | O(1) — 256 chars max |
| Build tree | O(k log k) | O(k) — k unique chars |
| Encode | O(n) | O(k) |
| Decode | O(m) | O(k) — m = output size |
