#include "../include/Decoder.h"

Decoder::Decoder(int n, int r, string symbolfile, string erasfile){
    this->n = n;
    this->r = r;
    this->symbolfile = symbolfile;
    this->erasfile = erasfile;
}

vector<bool>  Decoder::readBlock(string filename, int n){
    // leer un bloque implica leer 
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening file " << filename << std::endl;
        return {};
    }

    int bytesToRead =n;

    std::vector<char> buffer(bytesToRead);
    file.read(buffer.data(), bytesToRead);

    if (file.gcount() < static_cast<std::streamsize>(bytesToRead)) {
        std::cerr << "Error reading from file " << filename << std::endl;
        return {};
    }

    // Convert the bytes to bits and store in a vector<bool>
    std::vector<bool> result;
    for (int i = 0; i < bytesToRead; ++i) {
        result.push_back((buffer[i / 8] >> (7 - i % 8)) & 1);
    }

    file.close();

    return result;
}

vector<bool>  Decoder::readBlockTEMP(string filename){
    return readBlock(filename);
}




