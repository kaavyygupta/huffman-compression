#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include "huffman.h"

static std::string readFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("Cannot open: " + path);
    return { std::istreambuf_iterator<char>(f), {} };
}

static void writeFile(const std::string& path, const std::string& data) {
    std::ofstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("Cannot write: " + path);
    f << data;
}

static std::unordered_map<char, int> buildFreqMap(const std::string& text) {
    std::unordered_map<char, int> freq;
    for (char c : text) freq[c]++;
    return freq;
}

// Pack bit string into bytes for actual storage
static std::string packBits(const std::string& bits) {
    std::string packed;
    for (size_t i = 0; i < bits.size(); i += 8) {
        std::string byte = bits.substr(i, 8);
        while (byte.size() < 8) byte += '0'; // pad last byte
        packed += static_cast<char>(std::stoi(byte, nullptr, 2));
    }
    return packed;
}

static std::string unpackBits(const std::string& packed, size_t bitCount) {
    std::string bits;
    for (unsigned char byte : packed) {
        for (int i = 7; i >= 0; --i)
            bits += ((byte >> i) & 1) ? '1' : '0';
    }
    return bits.substr(0, bitCount);
}

void encode(const std::string& inputPath, const std::string& outputPath) {
    std::string text = readFile(inputPath);
    if (text.empty()) { std::cerr << "Input file is empty\n"; return; }

    auto freq = buildFreqMap(text);
    HuffmanTree tree;
    tree.build(freq);

    std::string bits = tree.encode(text);
    std::string packed = packBits(bits);

    // File format: [header]\n[bitCount]\n[packed bytes]
    std::string header = tree.serializeFreqTable(freq);
    std::string output = header + "\n" + std::to_string(bits.size()) + "\n" + packed;
    writeFile(outputPath, output);

    double ratio = 100.0 * packed.size() / text.size();
    std::cout << "Original size:    " << text.size()   << " bytes\n"
              << "Compressed size:  " << packed.size() << " bytes\n"
              << "Ratio:            " << ratio << "% of original\n";
}

void decode(const std::string& inputPath, const std::string& outputPath) {
    std::string raw = readFile(inputPath);

    auto nl1 = raw.find('\n');
    auto nl2 = raw.find('\n', nl1 + 1);
    std::string header  = raw.substr(0, nl1);
    size_t bitCount     = std::stoul(raw.substr(nl1 + 1, nl2 - nl1 - 1));
    std::string packed  = raw.substr(nl2 + 1);

    HuffmanTree tree;
    auto freq = tree.deserializeFreqTable(header);
    tree.build(freq);

    std::string bits   = unpackBits(packed, bitCount);
    std::string output = tree.decode(bits);
    writeFile(outputPath, output);

    std::cout << "Decompressed to: " << outputPath << " (" << output.size() << " bytes)\n";
}

void stats(const std::string& inputPath) {
    std::string text = readFile(inputPath);
    auto freq = buildFreqMap(text);

    HuffmanTree tree;
    tree.build(freq);
    auto& codes = tree.getCodes();

    std::cout << "\nFile: " << inputPath << " (" << text.size() << " bytes)\n\n";
    std::cout << "Char  | Freq  | Code\n";
    std::cout << "------|-------|-----\n";

    // Sort by frequency descending for display
    std::vector<std::pair<char,int>> sorted(freq.begin(), freq.end());
    std::sort(sorted.begin(), sorted.end(), [](auto& a, auto& b){ return a.second > b.second; });

    for (auto& [ch, f] : sorted) {
        std::string display = (ch == ' ') ? "SPC" : std::string(1, ch);
        std::printf("  %-3s | %5d | %s\n", display.c_str(), f, codes.at(ch).c_str());
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Usage:\n"
                  << "  compress encode <input> <output.huff>\n"
                  << "  compress decode <input.huff> <output>\n"
                  << "  compress stats  <input>\n";
        return 1;
    }

    std::string cmd = argv[1];
    try {
        if      (cmd == "encode" && argc == 4) encode(argv[2], argv[3]);
        else if (cmd == "decode" && argc == 4) decode(argv[2], argv[3]);
        else if (cmd == "stats"  && argc == 3) stats(argv[2]);
        else { std::cerr << "Invalid arguments\n"; return 1; }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
