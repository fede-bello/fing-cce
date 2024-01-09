#include <algorithm>
#include "../include/Decoder.h"

Decoder::Decoder(int n, int r, string symbolfile, string erasfile){
    this->n = n;
    this->r = r;
    this->cantBloquesLeidos = 0;
    this->symbolfile = symbolfile;
    this->erasfile = erasfile;
}

// -------------------------- PRIVATE -------------------------- //

vector<short>  Decoder::readBlock(const std::string &filename, const int n){        // LEE UN BLOQUE Y LO ALMACENA EN UN BUFFER
    // leer un bloque implica n simbolos, n simbolos son 2*n bytes
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening file " << filename << std::endl;
        return {};
    }

    int bytesToRead =2*n;

    // Add offset to the read 
    file.seekg(this->cantBloquesLeidos*bytesToRead, std::ios::beg);

    std::vector<short> buffer(n);
    file.read(reinterpret_cast<char*>(buffer.data()), bytesToRead);

    if (file.gcount() < static_cast<std::streamsize>(bytesToRead)) {
        std::cerr << "Error reading from file " << filename << std::endl;
        return {};
    }
    file.close();

    // Exchange byte order
    std::transform(buffer.begin(), buffer.end(), buffer.begin(), [](short value) {
        return (value << 8) | ((value >> 8) & 0xFF);
    });

    return buffer;
}

vector<int> Decoder::findIndexErasures(const std::string &filename, const int n) {  // LEE UN BLOQUE Y DEVUELVE LOS INDICES DE BORRADURAS
    vector<int> indices;

    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Error al abrir el archivo: " << filename << std::endl;
        return indices;  
    }
    int bytesToRead = n;
    file.seekg(this->cantBloquesLeidos*bytesToRead, std::ios::beg);

    char byte;
    int index = 0;
    while (file.read(&byte, 1) && (index<n)) {
        if (byte == 1) {
            indices.push_back(index);
        }
        index++;
    }

    file.close();

    return indices;
}

// -------------------------- PUBLIC -------------------------- //

vector<short> Decoder::readBlockSymbolFile(){
    vector<short> res = this->readBlock(this->symbolfile, this->n);
    this->cantBloquesLeidos++;
    return res;
}

vector<int> Decoder::readIndexErasFile(){
    return this->findIndexErasures(this->erasfile, this->n);
}



