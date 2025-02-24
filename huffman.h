#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <memory>
#include <bitset>
#include <vector>
#include <string>

class Huffman {
private:
    struct Node {
        uint8_t ch;
        int freq;
        std::shared_ptr<Node> left;
        std::shared_ptr<Node> right;

        Node(uint8_t ch, int freq) : ch(ch), freq(freq), left(nullptr), right(nullptr) {}
        Node(int freq, std::shared_ptr<Node> left, std::shared_ptr<Node> right)
            : ch(0), freq(freq), left(left), right(right) {}
    };

    const std::string input_ = "input.txt";
    const std::string compressed_ = input_ + ".hffmn";
    const std::string decompressed_ = input_ + "_decompressed.txt";
    std::map<uint8_t, int> char_freq_;
    std::map<uint8_t, std::string> huff_codes_;
    std::shared_ptr<Node> root_;


    struct CompareNodes {
        bool operator()(const std::shared_ptr<Node>& a, const std::shared_ptr<Node>& b) const {
            return a->freq > b->freq;
        }
    };

    void BuildCodes(const std::shared_ptr<Node>& node, const std::string& code);
    void PrintCodes();
    void WriteHeader(std::ofstream& out);
    void ReadHeader(std::ifstream& in);
    void CompressFile();
    void DecompressFile();

public:
    Huffman();
    ~Huffman();

    void ReadFile();
    void BuildTree();
    void Compress();
    void Decompress();
};