#include "../include/Decoder.h"

Decoder::Decoder(int n, int r, string symbolfile, string erasfile){
    this->n = n;
    this->r = r;
    this->cantBloquesLeidos = 0;
    this->symbolfile = symbolfile;
    this->erasfile = erasfile;
}

vector<char>  Decoder::readBlock(string filename, int n){
    // leer un bloque implica n simbolos, n simbolos son 2*n bytes
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening file " << filename << std::endl;
        return {};
    }

    int bytesToRead =2*n;

    std::vector<char> buffer(bytesToRead);
    file.read(buffer.data(), bytesToRead);

    if (file.gcount() < static_cast<std::streamsize>(bytesToRead)) {
        std::cerr << "Error reading from file " << filename << std::endl;
        return {};
    }
    file.close();

    this->cantBloquesLeidos++;

    return buffer;
}

vector<char>  Decoder::readBlockTEMP(string filename){
    return readBlock(filename, this->n);
}


vector<char> Decoder::readBlockEraseFile(){
    return this->readBlock(this->erasfile, this->n/2);
}

vector<char> Decoder::readBlockSymbolFile(){
    return this->readBlock(this->symbolfile, this->n);
}



