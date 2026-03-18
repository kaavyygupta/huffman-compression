#include "huffman.h"
#include <stdexcept>
#include <sstream>

void HuffmanTree::build(const std::unordered_map<char, int>& freq) {
    // Push all characters as leaf nodes into a min-heap
    std::priority_queue<
        std::shared_ptr<HuffmanNode>,
        std::vector<std::shared_ptr<HuffmanNode>>,
        NodeCompare
    > pq;

    for (auto& [ch, f] : freq) {
        pq.push(std::make_shared<HuffmanNode>(ch, f));
    }

    // Merge two lowest-frequency nodes until one tree remains
    while (pq.size() > 1) {
        auto left  = pq.top(); pq.pop();
        auto right = pq.top(); pq.pop();
        auto parent = std::make_shared<HuffmanNode>(left->freq + right->freq, left, right);
        pq.push(parent);
    }

    root_ = pq.empty() ? nullptr : pq.top();
    codes_.clear();
    if (root_) generateCodes(root_, "");
}

void HuffmanTree::generateCodes(const std::shared_ptr<HuffmanNode>& node,
                                 const std::string& prefix) {
    if (!node) return;
    if (node->isLeaf()) {
        // Single-character file edge case
        codes_[node->ch] = prefix.empty() ? "0" : prefix;
        return;
    }
    generateCodes(node->left,  prefix + "0");
    generateCodes(node->right, prefix + "1");
}

std::string HuffmanTree::encode(const std::string& input) const {
    std::string bits;
    bits.reserve(input.size() * 4);
    for (char c : input) {
        auto it = codes_.find(c);
        if (it == codes_.end()) throw std::runtime_error("Character not in tree");
        bits += it->second;
    }
    return bits;
}

std::string HuffmanTree::decode(const std::string& bits) const {
    if (!root_) return "";
    std::string output;
    auto node = root_;
    for (char bit : bits) {
        node = (bit == '0') ? node->left : node->right;
        if (!node) throw std::runtime_error("Invalid bit sequence");
        if (node->isLeaf()) {
            output += node->ch;
            node = root_;
        }
    }
    return output;
}

std::string HuffmanTree::serializeFreqTable(
    const std::unordered_map<char, int>& freq) const
{
    // Format: "char:freq,char:freq,..."
    std::ostringstream oss;
    bool first = true;
    for (auto& [ch, f] : freq) {
        if (!first) oss << ',';
        oss << static_cast<int>(ch) << ':' << f;
        first = false;
    }
    return oss.str();
}

std::unordered_map<char, int> HuffmanTree::deserializeFreqTable(
    const std::string& header) const
{
    std::unordered_map<char, int> freq;
    std::istringstream iss(header);
    std::string token;
    while (std::getline(iss, token, ',')) {
        auto colon = token.find(':');
        if (colon == std::string::npos) continue;
        char ch  = static_cast<char>(std::stoi(token.substr(0, colon)));
        int  f   = std::stoi(token.substr(colon + 1));
        freq[ch] = f;
    }
    return freq;
}
