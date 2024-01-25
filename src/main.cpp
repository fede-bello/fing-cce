#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  
#include "../include/Decoder.h"
#include "../include/Calculator.h"

using namespace std;

int main(int argc, char *argv[]) {     


    int n = 96; 
    int r = 32; 
    string symbolfile = "test/misdatos.ech"; 
    string erasfile = "test/misdatos.eras"; 
    
    if ((argc == 2) && (string(argv[1]) == "-h")){
        cerr << "Usage of: rsdecode -n n -r r -s symbolfile -e erasfile:" << endl;
        cerr << "Flags: " << endl;
        cerr << "n:              block length (default: 96)" << endl;
        cerr << "r:              code redundancy (default: 32)" << endl;
        cerr << "symbolfile:     file containing the received symbols (default: test/misdatos.ech)" << endl;
        cerr << "erasfile:       file containing the erasure positions (default: test/misdatos.eras)" << endl;
        cerr<< "Example: rsdecode -n 96 -r 32 -s test/misdatos.ech -e test/misdatos.eras" << endl;
        return 0; 
    }

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "-n" && i + 1 < argc) {
            n = atoi(argv[i + 1]);
            i++; 
        } else if (arg == "-r" && i + 1 < argc) {
            r = atoi(argv[i + 1]);
            i++; 
        } else if (arg == "-s" && i + 1 < argc) {
            symbolfile = argv[i + 1];
            i++; 
        } else if (arg == "-e" && i + 1 < argc) {
            erasfile = argv[i + 1];
            i++; 
        } else {
            cerr << "Usage of: rsdecode -n n -r r -s symbolfile -e erasfile:" << endl;
            cerr << "Flags: " << endl;
            cerr << "n:              block length (default: 96)" << endl;
            cerr << "r:              code redundancy (default: 32)" << endl;
            cerr << "symbolfile:     file containing the received symbols (default: test/misdatos.ech)" << endl;
            cerr << "erasfile:       file containing the erasure positions (default: test/misdatos.eras)" << endl;
            cerr<< "Example: rsdecode -n 96 -r 32 -s test/misdatos.ech -e test/misdatos.eras" << endl;
            return 1; 
        }
    }

    Decoder deco = Decoder(n, r, symbolfile, erasfile);

    int cont_bloques_total = 0;
    int cont_bloques_corregidos = 0;
    int cont_bloques_incorregibles = 0;
    int cont_bloques_correctos = 0;
    vector<short> errorLengths(r, 0);

    ofstream outputFile("output.dat");  
    
    if (!outputFile.is_open()){
        std::cerr << "Error al abrir el archivo de salida." << std::endl;
        return 0;
    }
    
    vector<vector<short>> parityCheckMatrix = deco.parityCheckMatrix();
    
    while (true) {

        vector<short> decodedWord;
        
        vector<short> receivedWord = deco.readBlockSymbolFile();
   
        if (receivedWord.empty()) {
            break;
        }

        vector<short> indexErasures = deco.readIndexErasFile();
        
        if (!deco.isUncorrectable(indexErasures)) {

            vector<short> syndromePolynomial = deco.calculateSyndromePolynomial(receivedWord, parityCheckMatrix); 
        
            if (!syndromePolynomial.empty()){
                                
                vector<short> erasureLocatorPolynomial = deco.calculateErasureLocatorPolynomial(indexErasures); 

                vector<short> modifiedSyndromePolynomial = deco.calculateModifiedSyndromePolynomial(syndromePolynomial, erasureLocatorPolynomial); 
               
                pair<vector<short>, vector<short>> res = deco.extendedEuclideanAlgorithm(modifiedSyndromePolynomial, deco.getXr()); 
                vector<short> errorLocatorPolynomial = res.first; 
                vector<short> errorEvaluatorPolynomial = res.second; 
                
                errorLocatorPolynomial = deco.recalculateErrorLocatorPolynomial(erasureLocatorPolynomial, errorLocatorPolynomial);

                vector<short> rootsIndexes = deco.ChienSearchNonZero(errorLocatorPolynomial);

                if (!rootsIndexes.empty()) {
                    pair<vector<short>, vector<short>> error = deco.ForneysAlgorithm(rootsIndexes, errorLocatorPolynomial, errorEvaluatorPolynomial);
                    vector<short> errorValues = error.first;
                    vector<short> errorLocations = error.second;

                    decodedWord = deco.Decode(receivedWord, errorLocations, errorValues);
                    errorLengths[errorLocations.size() - indexErasures.size()]++;
                    cont_bloques_corregidos++;
                }
                else {
                    decodedWord = receivedWord;
                    cont_bloques_incorregibles++;
                }

            }
            else {
                decodedWord = receivedWord;
                cont_bloques_correctos++;
                errorLengths[0]++;
            }         
        }
        else {
            decodedWord = receivedWord;
            cont_bloques_incorregibles++;
        }

        decodedWord.erase(decodedWord.end() - r, decodedWord.end());

        transform(decodedWord.begin(), decodedWord.end(), decodedWord.begin(), [](short value) {
            return (value << 8) | ((value >> 8) & 0xFF);
        });       
        
        outputFile.write((char*)decodedWord.data(), decodedWord.size() * sizeof(short));

        deco.nextBlock();

        cont_bloques_total++;

    }

    outputFile.close(); 
    
    cout << "Cantidad de Bloques Corregidos: " << cont_bloques_corregidos << endl;
    cout << "Cantidad de Bloques Incorregibles: " << cont_bloques_incorregibles << endl;
    cout << "Cantidad de Bloques Correctos: " << cont_bloques_correctos << endl;
    cout << "Cantidad de Bloques Totales: " << cont_bloques_total << endl;
    for (int i = 0; i < r; i++) {
        cout << "Cantidad de Bloques Corregidos con " << i << " errores: " << errorLengths[i] << endl;
    }

    return 0;
}
