#include "project/HuffmanTrie.hpp"

#include <queue>
#include <stdexcept>
#include <utility>

HuffmanNode::HuffmanNode(char ch, std::size_t freq)
    : character(ch), frequency(freq) {
}

HuffmanNode::HuffmanNode(
    std::size_t freq,
    std::shared_ptr<HuffmanNode> leftChild,
    std::shared_ptr<HuffmanNode> rightChild)
    : character('\0'),
      frequency(freq),
      left(std::move(leftChild)),
      right(std::move(rightChild)) {
}

bool HuffmanNode::isLeaf() const {
    return left == nullptr && right == nullptr;
}

namespace {

// std::priority_queue keeps the "largest" item on top, so comparing with >
// puts the lowest frequency on top instead.
struct HigherFrequency {
    bool operator()(
        const std::shared_ptr<HuffmanNode>& a,
        const std::shared_ptr<HuffmanNode>& b) const {
        return a->frequency > b->frequency;
    }
};

// Walk the tree, recording the path taken to reach each leaf.
void collectCodes(
    const std::shared_ptr<HuffmanNode>& node,
    const std::string& path,
    std::unordered_map<char, std::string>& codes) {

    if (node == nullptr) {
        return;
    }

    if (node->isLeaf()) {
        // The path is only empty when the root itself is the single leaf.
        codes[node->character] = path.empty() ? "0" : path;
        return;
    }

    collectCodes(node->left, path + '0', codes);
    collectCodes(node->right, path + '1', codes);
}

}  // namespace

std::shared_ptr<HuffmanNode> buildHuffmanTree(
    const std::unordered_map<char, std::size_t>& frequencies) {

    if (frequencies.empty()) {
        return nullptr;
    }

    std::priority_queue<
        std::shared_ptr<HuffmanNode>,
        std::vector<std::shared_ptr<HuffmanNode>>,
        HigherFrequency> minQueue;

    for (const auto& entry : frequencies) {
        minQueue.push(
            std::make_shared<HuffmanNode>(entry.first, entry.second));
    }

    // Greedy step: always combine the two least-frequent nodes.
    while (minQueue.size() > 1) {
        auto left = minQueue.top();
        minQueue.pop();
        auto right = minQueue.top();
        minQueue.pop();

        minQueue.push(std::make_shared<HuffmanNode>(
            left->frequency + right->frequency, left, right));
    }

    return minQueue.top();
}

std::unordered_map<char, std::string> generateHuffmanCodes(
    const std::shared_ptr<HuffmanNode>& root) {

    std::unordered_map<char, std::string> codes;
    collectCodes(root, "", codes);
    return codes;
}

std::string huffmanEncode(
    const std::string& text,
    const std::unordered_map<char, std::string>& codes) {

    std::string encoded;

    for (char ch : text) {
        auto it = codes.find(ch);
        if (it == codes.end()) {
            throw std::invalid_argument(
                "huffmanEncode: no code for character in text");
        }
        encoded += it->second;
    }

    return encoded;
}

std::string huffmanDecode(
    const std::string& encoded,
    const std::shared_ptr<HuffmanNode>& root) {

    if (encoded.empty()) {
        return "";
    }

    if (root == nullptr) {
        throw std::invalid_argument("huffmanDecode: tree is empty");
    }

    std::string decoded;

    // A single-character tree has no edges to follow: each '0' is one character.
    if (root->isLeaf()) {
        for (char bit : encoded) {
            if (bit != '0') {
                throw std::invalid_argument("huffmanDecode: invalid bit");
            }
            decoded += root->character;
        }
        return decoded;
    }

    const HuffmanNode* node = root.get();

    for (char bit : encoded) {
        if (bit == '0') {
            node = node->left.get();
        } else if (bit == '1') {
            node = node->right.get();
        } else {
            throw std::invalid_argument("huffmanDecode: invalid bit");
        }

        if (node == nullptr) {
            throw std::invalid_argument("huffmanDecode: invalid code");
        }

        if (node->isLeaf()) {
            decoded += node->character;
            node = root.get();
        }
    }

    // Stopping partway down the tree means the last code was cut off.
    if (node != root.get()) {
        throw std::invalid_argument("huffmanDecode: incomplete code at end");
    }

    return decoded;
}


// --------------------------------------------------
// Trie
// --------------------------------------------------

Trie::Trie()
    : root(std::make_unique<TrieNode>()) {
}

void Trie::insert(const std::string& word) {
    TrieNode* node = root.get();

    for (char ch : word) {
        auto& child = node->children[ch];
        if (child == nullptr) {
            child = std::make_unique<TrieNode>();
        }
        node = child.get();
    }

    // For the empty string this marks the root itself.
    node->isWord = true;
}

bool Trie::contains(const std::string& word) const {
    const TrieNode* node = root.get();

    for (char ch : word) {
        auto it = node->children.find(ch);
        if (it == node->children.end()) {
            return false;
        }
        node = it->second.get();
    }

    return node->isWord;
}

bool Trie::startsWith(const std::string& prefix) const {
    const TrieNode* node = root.get();

    for (char ch : prefix) {
        auto it = node->children.find(ch);
        if (it == node->children.end()) {
            return false;
        }
        node = it->second.get();
    }

    // Only false here for an empty prefix on a trie with no words.
    return node->isWord || !node->children.empty();
}

std::vector<std::string> Trie::wordsWithPrefix(
    const std::string& prefix) const {

    const TrieNode* node = root.get();

    for (char ch : prefix) {
        auto it = node->children.find(ch);
        if (it == node->children.end()) {
            return {};
        }
        node = it->second.get();
    }

    std::vector<std::string> results;
    collectWords(node, prefix, results);
    return results;
}

void Trie::collectWords(
    const TrieNode* node,
    const std::string& current,
    std::vector<std::string>& results) const {

    if (node->isWord) {
        results.push_back(current);
    }

    for (const auto& child : node->children) {
        collectWords(child.second.get(), current + child.first, results);
    }
}
