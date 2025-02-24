#include "huffman.h"
#include <iostream>

int main() {
    Huffman huffman;

    huffman.Compress();
    std::cout << "File compressed successfully!" << std::endl;

    huffman.Decompress();
    std::cout << "File decompressed successfully!" << std::endl;

    system("pause");
    return 0;
}