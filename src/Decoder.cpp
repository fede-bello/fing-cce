#include <algorithm>
#include "../include/Decoder.h"
#include "../include/Calculator.h"

// -------------------------- PRIVATE -------------------------- //

vector<short>  Decoder::readBlock(const  string &filename, const int n){        // LEE UN BLOQUE Y LO ALMACENA EN UN BUFFER
    // leer un bloque implica n simbolos, n simbolos son 2*n bytes
    ifstream file(filename,  ios::binary);
    if (!file.is_open()) {
         cerr << "Error opening file " << filename <<  endl;
        return {};
    }

    int bytesToRead =2*n;

    // Add offset to the read 
    file.seekg(this->cantBloquesLeidos*bytesToRead,  ios::beg);

     vector<short> buffer(n);
    file.read(reinterpret_cast<char*>(buffer.data()), bytesToRead);

    if (file.gcount() < static_cast< streamsize>(bytesToRead)) {
        // cout << "Error reading from file " << filename <<  endl;
        file.close();
        return vector<short> {};
    }
    file.close();

    // Exchange byte order
     transform(buffer.begin(), buffer.end(), buffer.begin(), [](short value) {
        return (value << 8) | ((value >> 8) & 0xFF);
    });

    return buffer;
}

vector<int> Decoder::findIndexErasures(const  string &filename, const int n) {  // LEE UN BLOQUE Y DEVUELVE LOS INDICES DE BORRADURAS
    vector<int> indices;

    ifstream file(filename,  ios::binary);

    if (!file.is_open()) {
         cerr << "Error al abrir el archivo: " << filename <<  endl;
        return indices;  
    }

    int bytesToRead = n;
    
    file.seekg(this->cantBloquesLeidos*bytesToRead,  ios::beg);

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
    for (int i = 0; i < this->r; i++){
        this->xr.push_back(0);
    }
    this->xr.push_back(1);
}

Decoder::Decoder(int n, int r, int alpha ,int q,string symbolfile, string erasfile){
    this->n = n;
    this->r = r;
    this->q = q;
    this->alpha=alpha;
    this->cantBloquesLeidos = 0;
    this->symbolfile = symbolfile;
    this->erasfile = erasfile;
    for (int i = 0; i < this->r; i++){
        this->xr.push_back(0);
    }
    this->xr.push_back(1);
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

vector<short> Decoder::calculateSyndromePolynomial(vector<short> symbols, vector<vector<short>> H){       
    Calculator calc = Calculator(this->q);                  
    vector<short> res;
    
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
    this->rho = (int)indexErasures.size();
    return this->rho > this->r;
}

vector<short> Decoder::calculateModifiedSyndromePolynomial(vector<short> syndromePolynomial, vector<short> erasureLocatorPolynomial){
    Calculator calc = Calculator(this->q);

    vector<short> res = calc.PolyMultiplication(syndromePolynomial, erasureLocatorPolynomial);

    return calc.PolyDivision(res, this->xr).second;
}

pair<vector<short>, vector<short>> Decoder::extendedEuclideanAlgorithm(vector<short> poly) {
    double stop = (this->r + this->rho) / 2.0;
    Calculator calc = Calculator(this->q);
    vector<short> r0 = this->xr;
    vector<short> r1 = poly;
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

vector<short> Decoder::recalculateErrorLocatorPolynomial(vector<short> erasureLocatorPoly, vector<short> calculateErrorLocatorPoly){
    Calculator calc = Calculator(this->q);
    return calc.PolyMultiplication(erasureLocatorPoly, calculateErrorLocatorPoly);
}

pair<vector<short>,vector<short>> Decoder::ChienSearch(vector<short> poly){
    vector<short> res;  
    vector<short> index;
    vector<vector<short>> gammaMatrix;
    Calculator calc = Calculator(this->q);
    
    int amountRoots = 0;    // Cantidad de roots encontradas
    
    int degree = (int)poly.size() - 1;  // Grado del Polinomio
    
    if (poly[0] == 0){        //Evaluo si 0 es root (NUNCA DEBERIA ENTRAR)
        res.push_back(0);
        amountRoots++;
        
        if (amountRoots == degree){
            return make_pair(res,index);
        }
    }

    // -------------- Evaluo si 1 = alpha^0 es root -------------- //
    int sum = 0;
    
    for (auto i: poly){
        sum = calc.Add(sum, i);
    }
    
    if (sum == 0){
        index.push_back(0);     // <-------- Index y Res cambiados
        res.push_back(1);
        amountRoots++;        
        if (amountRoots == degree){
            return make_pair(res, index);
        }
    }
    // ----------------------------------------------------------- //

    gammaMatrix.push_back(poly);
        
    for (int i = 1; i <= this->q-2; i++){   // Recorro el resto de los elementos del alfabeto: 
                                            // desde alpha^1 hasta alpha^927.
        vector<short> row;
        sum = 0;
        
        for (int j = 0; j <= degree; j++){      // Recorro todos los elementos de la fila i-1 de gammaMatrix
            row.push_back(calc.Multiplication(gammaMatrix[i-1][j], gf929alog[j])); // Voy creando la nueva fila
            sum = calc.Add(sum, row[j]);
        }
        
        if (sum == 0){
            res.push_back(gf929alog[i]);
            index.push_back(i);
            amountRoots++;
            if (amountRoots == degree){
                return make_pair(res,index);
            }
        }

        gammaMatrix.push_back(row);
    }
    
    return make_pair(res, index);
}

vector<short> Decoder::ForneyAlgorithm(vector<short> errorLocatorPolyRoots,vector<short> errorLocatorPoly, vector<short> errorEvaluatorPolynomial){
    Calculator calc = Calculator(this->q);
    vector<short> res;
    vector<short> derivative = calc.PolyDerivative(errorLocatorPoly);
    if (errorLocatorPolyRoots.empty()){
        return res;
    }
    for (short i : errorLocatorPolyRoots){
        res.push_back(calc.Multiplication(928,calc.Division(calc.EvaluatePolyWithNonZero(errorEvaluatorPolynomial, i), calc.EvaluatePolyWithNonZero(derivative, i))));
    }
    return res;
}

vector<short> Decoder::CalculateErrorLocations(vector<short> rootsIndexes){
    vector<short> errorIndexes;
    for (auto i: rootsIndexes){
        errorIndexes.push_back((1 - i + 928) % 928);
    }    
    return errorIndexes;
}

vector<short> Decoder::Decode(vector<short> receivedWord, vector<short> errorLocations, vector<short> errorValues){
    Calculator calc = Calculator(this->q);
    int j=0;
    for (auto i: errorLocations){
        receivedWord[i] = calc.Subtract(receivedWord[i], errorValues[j]);
        j++;
    }
    return receivedWord;
}

