#include "project/HuffmanTrie.hpp"

#include <iostream>

int main() {
    std::cout << "=== Lab 025: Huffman Coding, Greedy Method, and Tries ===\n\n";

    // Huffman coding
    const std::string text = "this is an example";

    std::unordered_map<char, std::size_t> frequencies;
    for (char ch : text) {
        ++frequencies[ch];
    }

    const auto tree = buildHuffmanTree(frequencies);
    const auto codes = generateHuffmanCodes(tree);
    const std::string encoded = huffmanEncode(text, codes);

    std::cout << "Huffman Coding\n";
    std::cout << "  Text:    " << text << "\n";
    std::cout << "  Codes:\n";
    for (const auto& entry : codes) {
        std::cout << "    '" << entry.first << "' (x"
                  << frequencies[entry.first] << ") -> "
                  << entry.second << "\n";
    }
    std::cout << "  Encoded: " << encoded << "\n";
    std::cout << "  Decoded: " << huffmanDecode(encoded, tree) << "\n";
    std::cout << "  Size:    " << text.size() * 8 << " bits -> "
              << encoded.size() << " bits\n\n";

    // Trie
    Trie trie;
    for (const char* word : {"app", "apple", "application", "banana"}) {
        trie.insert(word);
    }

    std::cout << std::boolalpha;
    std::cout << "Trie (app, apple, application, banana)\n";
    std::cout << "  contains(\"apple\"):  " << trie.contains("apple") << "\n";
    std::cout << "  contains(\"appl\"):   " << trie.contains("appl") << "\n";
    std::cout << "  startsWith(\"appl\"): " << trie.startsWith("appl") << "\n";
    std::cout << "  wordsWithPrefix(\"app\"):\n";
    for (const std::string& word : trie.wordsWithPrefix("app")) {
        std::cout << "    " << word << "\n";
    }

    return 0;
}
