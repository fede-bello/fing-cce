#include <iostream> 
#include <string>
#include <fstream>
#include <vector>
#include "Calculator.h"
using namespace std; 
#ifndef Deco
#define Deco


class Decoder{
    private: 
        
        int n, r;

        int q = 929;

        int rho;

        int alpha = 3;
        
        int cantBloquesLeidos;

        vector<short> xr;

        Calculator calc = Calculator(q);

        vector<short> readBlock(ifstream & symbolfile, const int &n);

        vector<short> findIndexErasures(ifstream & erasfile, const int &n);

    public:
        
        Decoder(const int &n, const int &r);

        void nextBlock();

        vector<short> getXr();

        vector<short> readBlockSymbolFile(ifstream & symbolfile);

        vector<short> readIndexErasFile(ifstream & erasfile);

        vector<vector<short>> parityCheckMatrix();

        vector<short> calculateSyndromePolynomial(const vector<short> &symbols,const vector<vector<short>> &H);

        vector<short> calculateErasureLocatorPolynomial(const vector<short> &indexErasures);

        bool isUncorrectable(vector<short> indexErasures);

        vector<short> calculateModifiedSyndromePolynomial(const vector<short> &syndromePolynomial, const vector<short> &erasureLocatorPolynomial);

        pair<vector<short>, vector<short>> extendedEuclideanAlgorithm(const vector<short> &poly1,const vector<short> &poly2);

        vector<short> recalculateErrorLocatorPolynomial(const vector<short> &erasureLocatorPoly, const vector<short> &calculateErrorLocatorPoly);

        vector<short> ChienSearchNonZero(const vector<short> &errorLocatorPoly);
        
        pair<vector<short>, vector<short>> ForneysAlgorithm(const vector<short> &errorLocatorPolyRootsIndexes,const vector<short> &errorLocatorPoly,const vector<short> &errorEvaluatorPolynomial);

        vector<short> Decode(const vector<short> &receivedWord, const vector<short> &errorLocations, const vector<short> &errorValues);


};

#endif