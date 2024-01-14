#include <algorithm>
#include "../include/Decoder.h"
#include "../include/Calculator.h"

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

Decoder::Decoder(int n, int r, string symbolfile, string erasfile){
    this->n = n;
    this->r = r;
    this->cantBloquesLeidos = 0;
    this->symbolfile = symbolfile;
    this->erasfile = erasfile;
}

Decoder::Decoder(int n, int r, int alpha ,int q,string symbolfile, string erasfile){
    this->n = n;
    this->r = r;
    this->q = q;
    this->alpha=alpha;
    this->cantBloquesLeidos = 0;
    this->symbolfile = symbolfile;
    this->erasfile = erasfile;
}

vector<short> Decoder::readBlockSymbolFile(){
    vector<short> res = this->readBlock(this->symbolfile, this->n);
    this->cantBloquesLeidos++;
    return res;
}

vector<int> Decoder::readIndexErasFile(){
    return this->findIndexErasures(this->erasfile, this->n);
}

vector<vector<short>> Decoder::parityCheckMatrix(){
    vector<vector<short>> res;
    for (int i = 0; i < this->r; i++){
        vector<short> row;
        for (int j = 0; j < this->n; j++){
            row.push_back(gf929alog[((i+1)*j)%(this->q-1)]);
        }
        res.push_back(row);
    }
    return res;
}

// CONVENCION PARA LOS POLINOMIOS: POLINOMIO[0] ES EL TERMINO DE MENOR ORDEN (INDEPENDIENTE) //

// NO FUE PROBADA AUN
vector<short> Decoder::calculateSyndromePolynomial(){       
    Calculator calc = Calculator(this->q);                  
    vector<short> res;
    vector<vector<short>> H = this->parityCheckMatrix();
    vector<short> symbols = this->readBlockSymbolFile();
    
    for (int i = 0; i < this->r; i++){      // Calcula el producto Matricial entre H e y //
        short sum = 0;
        for (int j = 0; j < this->n; j++){
            sum += calc.Multiplication(symbols[j],H[i][j]);
        }
        res.push_back(sum);
    }
    
    return res;
}

vector<short> Decoder::calculateErasureLocatorPolynomial(){
    Calculator calc = Calculator(this->q);
    vector<int> indices = this->readIndexErasFile();
    vector<short> res(1,1);     // Se inicializa el polonomio en 1 
    for (short indice : indices){
        vector<short> aux = {1, calc.Subtract(0,gf929alog[indice])};
        res = calc.PolyMultiplication(res, aux);
    }
 
    return res;
}

bool Decoder::isUncorrectable(vector<int> indexErasures){
    return (int)indexErasures.size() > this->r;
}

vector<short> Decoder::calculateModifiedSyndromePolynomial(vector<short> syndromePolynomial, vector<short> erasureLocatorPolynomial){
    Calculator calc = Calculator(this->q);
    vector<short> res = calc.PolyMultiplication(syndromePolynomial, erasureLocatorPolynomial);

    return res;
}

