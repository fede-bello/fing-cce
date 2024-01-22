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

        int q=929;

        int rho;

        int alpha=3;
        
        int cantBloquesLeidos;

        string symbolfile, erasfile;

        vector<short> xr;

        vector<short> readBlock(const std::string &filename, const int n);

        vector<short> findIndexErasures(const std::string &filename, const int n);

    public:
        Decoder(int n, int r, string symbolfile, string erasfile);

        Decoder(int n, int r, int alpha, int q, string symbolfile, string erasfile);

        void nextBlock();

        vector<short> getXr();

        vector<short> readBlockSymbolFile();

        vector<short> readIndexErasFile();

        vector<vector<short>> parityCheckMatrix();

        vector<short> calculateSyndromePolynomial(vector<short> symbols, vector<vector<short>> H);

        vector<short> calculateErasureLocatorPolynomial(vector<short> indexErasures);

        bool isUncorrectable(vector<short> indexErasures);

        vector<short> calculateModifiedSyndromePolynomial(vector<short> syndromePolynomial, vector<short> erasureLocatorPolynomial);

        pair<vector<short>, vector<short>> extendedEuclideanAlgorithm(vector<short> poly1, vector<short> poly2);

        vector<short> recalculateErrorLocatorPolynomial(vector<short> erasureLocatorPoly, vector<short> calculateErrorLocatorPoly);

        pair<vector<short>,vector<short>> ChienSearch(vector<short> errorLocatorPoly);
        
        vector<short> ForneyAlgorithm(vector<short> errorLocatorPolyRoots,vector<short> errorLocatorPoly, vector<short> errorEvaluatorPolynomial);

        vector<short> CalculateErrorLocations(vector<short> rootsIndexes);

        vector<short> Decode(vector<short> receivedWord, vector<short> errorLocations, vector<short> errorValues);

};

#endif