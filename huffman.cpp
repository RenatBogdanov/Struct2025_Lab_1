#include "huffman.h"

Huffman::Huffman()
{
}

Huffman::~Huffman()
{
}

void Huffman::ReadFile()
{
    // Открываем файл для чтения
    std::ifstream in(input_, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Failed to open file: " << input_ << std::endl;
        return;
    }
    std::cout << "File is open!" << std::endl;

    uint8_t ch;
    // Читаем байты из файла и считаем их частоту
    while (in.get(reinterpret_cast<char&>(ch))) {
        char_freq_[ch]++;
    }

    in.close();
}

void Huffman::BuildTree()
{
    std::priority_queue<std::shared_ptr<Node>, std::vector<std::shared_ptr<Node>>, CompareNodes> pq;

    // Добавляем все узлы в очередь с приоритетами
    for (const auto& pair : char_freq_) {
        pq.push(std::make_shared<Node>(pair.first, pair.second));
    }

    // Построение дерева Хаффмана
    while (pq.size() > 1) {
        auto left = pq.top(); pq.pop();
        auto right = pq.top(); pq.pop();

        auto parent = std::make_shared<Node>(left->freq + right->freq, left, right);
        pq.push(parent);
    }

    // Получаем корневой узел дерева
    root_ = pq.top();

    // Заполняем таблицу кодов
    BuildCodes(root_, "");
}

void Huffman::BuildCodes(const std::shared_ptr<Node>& node, const std::string& code)
{
    if (node->left) BuildCodes(node->left, code + "0");
    if (node->right) BuildCodes(node->right, code + "1");
    if (!node->left && !node->right) huff_codes_[node->ch] = code;
}

void Huffman::PrintCodes()
{
    std::cout << "Symbol\tCode" << std::endl;
    for (const auto& pair : huff_codes_) {
        std::cout << static_cast<char>(pair.first) << "\t" << pair.second << std::endl;
    }
}

void Huffman::WriteHeader(std::ofstream& out)
{
    // Записываем количество уникальных символов
    uint16_t num_chars = char_freq_.size();
    out.write(reinterpret_cast<char*>(&num_chars), sizeof(num_chars));

    // Записываем символы и их частоты
    for (const auto& pair : char_freq_) {
        out.write(reinterpret_cast<const char*>(&pair.first), sizeof(pair.first));
        out.write(reinterpret_cast<const char*>(&pair.second), sizeof(pair.second));
    }
}

void Huffman::ReadHeader(std::ifstream& in)
{
    // Читаем количество уникальных символов
    uint16_t num_chars;
    in.read(reinterpret_cast<char*>(&num_chars), sizeof(num_chars));

    // Читаем символы и их частоты
    for (uint16_t i = 0; i < num_chars; ++i) {
        uint8_t ch;
        int freq;
        in.read(reinterpret_cast<char*>(&ch), sizeof(ch));
        in.read(reinterpret_cast<char*>(&freq), sizeof(freq));
        char_freq_[ch] = freq;
    }

    BuildTree();
}

void Huffman::CompressFile()
{
    std::ifstream in(input_, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Failed to open file: " << input_ << std::endl;
        return;
    }

    std::ofstream out(compressed_, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Failed to open file: " << compressed_ << std::endl;
        return;
    }

    // Записываем заголовок
    WriteHeader(out);

    // Считываем байты из файла и кодируем их
    std::string bit_string;
    uint8_t ch;
    while (in.get(reinterpret_cast<char&>(ch))) {
        bit_string += huff_codes_[ch];
    }

    // Записываем остаток битов в файл
    while (bit_string.size() % 8 != 0) {
        bit_string += "0";
    }

    for (size_t i = 0; i < bit_string.size(); i += 8) {
        uint8_t byte = std::bitset<8>(bit_string.substr(i, 8)).to_ulong();
        out.write(reinterpret_cast<char*>(&byte), sizeof(byte));
    }

    in.close();
    out.close();
}

void Huffman::DecompressFile()
{
    std::ifstream in(compressed_, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Failed to open file: " << compressed_ << std::endl;
        return;
    }

    std::ofstream out(decompressed_, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Failed to open file: " << decompressed_ << std::endl;
        return;
    }

    // Читаем заголовок
    ReadHeader(in);

    // Считываем закодированные байты
    std::string bit_string;
    uint8_t byte;
    while (in.get(reinterpret_cast<char&>(byte))) {
        bit_string += std::bitset<8>(byte).to_string();
    }

    // Декодируем битовую строку
    std::shared_ptr<Node> current = root_;
    for (char bit : bit_string) {
        if (bit == '0') {
            current = current->left;
        }
        else {
            current = current->right;
        }

        if (current->left == nullptr && current->right == nullptr) {
            out.write(reinterpret_cast<char*>(&current->ch), sizeof(current->ch));
            current = root_;
        }
    }

    in.close();
    out.close();
}

void Huffman::Compress()
{
    ReadFile();
    BuildTree();
    PrintCodes();  // Выводим коды символов в консоль
    CompressFile();
}

void Huffman::Decompress()
{
    DecompressFile();
}