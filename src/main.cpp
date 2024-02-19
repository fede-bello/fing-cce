#include <iostream>
#include <fstream>
#include "../utils/flags.cpp"
#include <vector>
#include <algorithm>  
#include "../include/Decoder.h"
#include "../include/Calculator.h"
#include <chrono>

using namespace std;

int main(int argc, char *argv[]) {     

    // enum block_types {
    //     CORRECTED,
    //     UNCORRECTABLE,
    //     CORRECT
    // };
    int n,r;
    string symbolfile, erasfile, outputfilePath;

    if (!flags(n, r, symbolfile, erasfile, outputfilePath, argc, argv)) {
        return 0;
    }
    
    auto start = chrono::high_resolution_clock::now();
    Decoder deco = Decoder(n, r);

    int cont_bloques_total = 0;
    int cont_bloques_corregidos = 0;
    int cont_bloques_incorregibles = 0;
    int cont_bloques_correctos = 0;

    ifstream sfile(symbolfile, ios::binary);
    if (!sfile.is_open()) {
        cout << "Error reading the symbols file." << symbolfile <<  endl;
        return 0;
    }

    ifstream efile(erasfile, ios::binary);
    if (!efile.is_open()) {
        cout << "Error reading the erasure file." << erasfile <<  endl;
        return 0;
    }

    ofstream outputFile(outputfilePath);  
    if (!outputFile.is_open()){
        std::cerr << "Error opening output file." << std::endl;
        return 0;
    }
    
    vector<vector<short>> parityCheckMatrix = deco.parityCheckMatrix();
    
    while (true) {
        
        vector<short> receivedWord = deco.readBlockSymbolFile(sfile);
   
        if (receivedWord.empty()) {
            break;
        }

        vector<short> decodedWord = receivedWord;

        vector<short> indexErasures = deco.readIndexErasFile(efile);
        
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
                    if ((errorValues.empty() || (errorLocations.empty()))){
                        cont_bloques_incorregibles++;
                    }
                    else{
                        decodedWord = deco.Decode(receivedWord, errorLocations, errorValues);
                        cont_bloques_corregidos++;
                    }
                }
                else {
                    cont_bloques_incorregibles++;
                }
            }
            else {
                cont_bloques_correctos++;
            }         
        }
        else {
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

    sfile.close();

    efile.close();
    auto end = chrono::high_resolution_clock::now();
    auto secondsDuration = chrono::duration_cast<chrono::seconds>(end - start);
    cout << "Tiempo de ejecución: " << secondsDuration.count() << " segundos" << endl;
    cout << "Cantidad de Bloques Corregidos: " << cont_bloques_corregidos << endl;
    cout << "Cantidad de Bloques Incorregibles: " << cont_bloques_incorregibles << endl;
    cout << "Cantidad de Bloques Correctos: " << cont_bloques_correctos << endl;
    cout << "Cantidad de Bloques Totales: " << cont_bloques_total << endl;

    return 0;
}
