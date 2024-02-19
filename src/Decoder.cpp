#include <algorithm>
#include "../include/Decoder.h"
#include "../include/Calculator.h"

// -------------------------- PRIVATE -------------------------- //

vector<short>  Decoder::readBlock(ifstream & file, const int &n){        
    int bytesToRead = 2*n;

    // Add offset to the read
    file.seekg(this->cantBloquesLeidos*bytesToRead, ios::beg);

    vector<short> buffer(n);
    file.read(reinterpret_cast<char*>(buffer.data()), bytesToRead);

    if (file.gcount() < static_cast<streamsize>(bytesToRead)) {
        return {};
    }

    transform(buffer.begin(), buffer.end(), buffer.begin(), [](short value) {
        return (value << 8) | ((value >> 8) & 0xFF);
    });


    return buffer;
}

vector<short> Decoder::findIndexErasures(ifstream & file, const int &n) {  
    vector<short> indices;

    short bytesToRead = n;
    
    file.seekg(this->cantBloquesLeidos*bytesToRead,  ios::beg);

    char byte;
    short index = 0;
    while (file.read(&byte, 1) && (index<n)) {
        if (byte == 1) {
            indices.push_back(n-index-1);
        }
        index++;
    }
    return indices;
}

// -------------------------- PUBLIC -------------------------- //

Decoder::Decoder(const int &n, const int &r){
    this->n = n;
    this->r = r;
    this->cantBloquesLeidos = 0;
    for (int i = 0; i < this->r; i++){
        this->xr.push_back(0);
    }
    this->xr.push_back(1);
}

void Decoder::nextBlock(){
    this->cantBloquesLeidos++;
}

vector<short> Decoder::getXr(){
    return this->xr;
}

vector<short> Decoder::readBlockSymbolFile(ifstream & symbolfile){
    vector<short> res = this->readBlock(symbolfile, this->n);
    return res;
}


vector<short> Decoder::readIndexErasFile(ifstream & erasfile){
    vector<short> res = this->findIndexErasures(erasfile, this->n);
    return res;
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

// POLY[0] is the independent term //

vector<short> Decoder::calculateSyndromePolynomial(const vector<short> &symbols, const vector<vector<short>> &H){       
    vector<short> res;
        
    for (int i = 0; i < this->r; i++){    
        short sum = 0;
        for (int j = 0; j < this->n; j++){
            sum = calc.Add(sum,calc.Multiplication(symbols[this->n - j- 1],H[i][j]));
        }
        res.push_back(sum);
    }

    // remove leading zeros
    while (!res.empty() && res.back() == 0) {
        res.pop_back();
    }
    
    return res;
}

vector<short> Decoder::calculateErasureLocatorPolynomial(const vector<short> &indexErasures){
    vector<short> res(1,1);     
    for (short indice : indexErasures){
        vector<short> aux = {1, calc.Subtract(0,gf929alog[indice])};
        res = calc.PolyMultiplication(res, aux);
    } 
    return res;
}

bool Decoder::isUncorrectable(vector<short> indexErasures){
    this->rho = (int)indexErasures.size();
    return this->rho > this->r;
}

vector<short> Decoder::calculateModifiedSyndromePolynomial(const vector<short> &syndromePolynomial,const  vector<short> &erasureLocatorPolynomial){
    vector<short> res = calc.PolyMultiplication(syndromePolynomial, erasureLocatorPolynomial);
    return calc.PolyDivision(res, this->xr).second;
}

pair<vector<short>, vector<short>> Decoder::extendedEuclideanAlgorithm(const vector<short> &poly1,const vector<short> &poly2) {
    double stop = (this->r + this->rho) / 2.0;
    vector<short> r0 = poly2;
    vector<short> r1 = poly1;
    vector<short> t0 = {0};
    vector<short> t1 = {1};
    while (!(r1.size() - 1 < stop && stop <= r0.size() - 1)) {
        pair <vector<short>, vector<short>> res = calc.PolyDivision(r0, r1);
        vector<short> quotient = res.first;
        r0 = r1;
        r1 = res.second;

        vector<short> temp = t0;
        t0 = t1;
        t1 = calc.PolySubtraction(temp, calc.PolyMultiplication(quotient, t1));
    }
    return make_pair(t1,r1);
}

vector<short> Decoder::recalculateErrorLocatorPolynomial(const vector<short> &erasureLocatorPoly,const vector<short> &calculateErrorLocatorPoly){
    return calc.PolyMultiplication(erasureLocatorPoly, calculateErrorLocatorPoly);
}

vector<short> Decoder::ChienSearchNonZero(const vector<short> &poly){
    vector<short> index = {};        
    int amountRoots = 0;    
    int degree = (int)poly.size() - 1;  

     if (!poly.empty()){
         for (int i=1; i < this->q && amountRoots < degree; i++){
            if (calc.EvaluatePolyWithNonZero(poly, i) == 0){
                index.push_back(i);
                amountRoots++;
            }
        }
        }
    if (amountRoots == degree){
        return index;
    }
    else {
        return {};
    }

    
}

pair<vector<short>, vector<short>> Decoder::ForneysAlgorithm(const vector<short> &errorLocatorPolyRootsIndexes,const  vector<short> &errorLocatorPoly,const vector<short> &errorEvaluatorPolynomial){
    vector<short> errorValues;
    vector<short> errorLocations;
    vector<short> derivative = calc.PolyDerivative(errorLocatorPoly);

    if (errorLocatorPolyRootsIndexes.empty()){
        return make_pair(errorValues, errorLocations);
    }
    
    for (short i : errorLocatorPolyRootsIndexes){
        errorValues.push_back(calc.Multiplication(928, calc.Division(calc.EvaluatePolyWithNonZero(errorEvaluatorPolynomial, i), calc.EvaluatePolyWithNonZero(derivative, i))));
        errorLocations.push_back((928 - i) % 928);
    }
    
    return make_pair(errorValues, errorLocations);
}

vector<short> Decoder::Decode(const vector<short> &receivedWord,const vector<short> &errorLocations,const vector<short> &errorValues){
    int j=0;
    vector<short> decodedWord = receivedWord;
    for (auto i: errorLocations){
        if (i < (int)receivedWord.size()){
            decodedWord[this->n - i - 1] = calc.Subtract(receivedWord[this->n - i - 1], errorValues[j]);
        }
        j++;
    }

    return decodedWord;
}

