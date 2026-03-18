#pragma once
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <memory>

struct HuffmanNode {
    char ch;
    int  freq;
    std::shared_ptr<HuffmanNode> left, right;

    HuffmanNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    HuffmanNode(int f, std::shared_ptr<HuffmanNode> l, std::shared_ptr<HuffmanNode> r)
        : ch('\0'), freq(f), left(l), right(r) {}

    bool isLeaf() const { return !left && !right; }
};

struct NodeCompare {
    bool operator()(const std::shared_ptr<HuffmanNode>& a,
                    const std::shared_ptr<HuffmanNode>& b) {
        return a->freq > b->freq; // min-heap
    }
};

class HuffmanTree {
public:
    // Build tree from frequency map
    void build(const std::unordered_map<char, int>& freq);

    // Encode input string → bit string (e.g. "01101...")
    std::string encode(const std::string& input) const;

    // Decode bit string → original string
    std::string decode(const std::string& bits) const;

    // Get the code table (char → bit string)
    const std::unordered_map<char, std::string>& getCodes() const { return codes_; }

    // Serialize / deserialize frequency table for file header
    std::string serializeFreqTable(const std::unordered_map<char, int>& freq) const;
    std::unordered_map<char, int> deserializeFreqTable(const std::string& header) const;

private:
    std::shared_ptr<HuffmanNode> root_;
    std::unordered_map<char, std::string> codes_;

    void generateCodes(const std::shared_ptr<HuffmanNode>& node, const std::string& prefix);
};
