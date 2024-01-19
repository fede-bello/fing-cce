#include <iostream> 
#include <string>
#include <fstream>
#include <vector>
#include "Calculator.h"
using namespace std; 
#ifndef Deco
#define Deco


//  viendo el apendice va pseudocodigo:
// precisamos el conjunto K y la palabra reibida "y"
// hay que calcular el sindrome y el error locator polynomial
// hay que calcular el (nuevo) erasure locator polynomial
// hay que calcular el error evaluator polynomial



class Decoder{
    // metodos y variables que solo se pueden acceder desde dentro de la clase
    private: 
        int n, r;

        int q=929;

        int rho;

        int alpha=3;
        
        int cantBloquesLeidos;

        string symbolfile, erasfile;

        vector<short> xr;

        vector<short> readBlock(const std::string &filename, const int n);

        vector<int> findIndexErasures(const std::string &filename, const int n);

    // metodos y variables que se pueden acceder de cualquier lado
    public:
        Decoder(int n, int r, string symbolfile, string erasfile);

        Decoder(int n, int r, int alpha, int q, string symbolfile, string erasfile);

        // aca hay que siempre llamar primero a "readIndexErasFile" porque es el que NO incrementa la cantidad de bloques leidos
        vector<short> readBlockSymbolFile();

        vector<int> readIndexErasFile();

        vector<vector<short>> parityCheckMatrix();

        vector<short> calculateSyndromePolynomial(vector<short> symbols, vector<vector<short>> H);

        vector<short> calculateErasureLocatorPolynomial();

        bool isUncorrectable(vector<int> indexErasures);

        vector<short> calculateModifiedSyndromePolynomial(vector<short> syndromePolynomial, vector<short> erasureLocatorPolynomial);

        pair<vector<short>, vector<short>> extendedEuclideanAlgorithm(vector<short> poly1);

        vector<short> recalculateErrorLocatorPolynomial(vector<short> erasureLocatorPoly, vector<short> calculateErrorLocatorPoly);

        pair<vector<short>,vector<short>> ChienSearch(vector<short> errorLocatorPoly);
        
        vector<short> ForneyAlgorithm(vector<short> errorLocatorPolyRoots,vector<short> errorLocatorPoly, vector<short> errorEvaluatorPolynomial);

        vector<short> CalculateErrorLocations(vector<short> rootsIndexes);

        vector<short> Decode(vector<short> receivedWord, vector<short> errorLocations, vector<short> errorValues);
};

#endif