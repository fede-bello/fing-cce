#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  
#include "../include/Decoder.h"
#include "../include/Calculator.h"

using namespace std;

void printBits(short num) {
    for (int i = 15; i >= 0; --i) {
        std::cout << ((num >> i) & 1);
    
    if (i==8) {
        std::cout << " ";
    }
    }
    cout<<" ";
}

int main(int argc, char *argv[]) {

    int n = 96; 
    int r = 32; 
    string symbolfile = "utils/misdatos.ech"; 
    string erasfile = "utils/misdatos.eras"; 
    if ((argc == 2) && (string(argv[1]) == "-h")){
        cerr << "Usage of: " << argv[0] << " -n n -r r -s symbolfile -e erasfile:" << endl<<endl;
        cerr << "n:              block length (default: 96)" << endl;
        cerr << "r:              code redundancy (default: 32)" << endl;
        cerr << "symbolfile:     file containing the received symbols (default: utils/misdatos.ech)" << endl;
        cerr << "erasfile:       file containing the erasure positions (default: utils/misdatos.eras)" << endl;
        cerr<< "Example: "<<argv[0]<<" -n 96 -r 32 -s utils/misdatos.ech -e utils/misdatos.eras"<<endl;
        return 1; 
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
            cerr << "Usage of: " << argv[0] << "-n n -r r -s symbolfile -e erasfile" << endl;
            cerr << "n: block length (default: 96)" << endl;
            cerr << "r: code redundancy (default: 32)" << endl;
            cerr << "symbolfile: file containing the received symbols (default: utils/misdatos.ech)" << endl;
            cerr << "erasfile: file containing the erasure positions (default: utils/misdatos.eras)" << endl;
            cerr<< "Example: "<<argv[0]<<" -n 96 -r 32 -s utils/misdatos.ech -e utils/misdatos.eras"<<endl;
            return 1; 
        }
    }
    
    Decoder deco = Decoder(n, r, symbolfile, erasfile);

    ofstream outputFile("test/output.txt");  
    
    if (!outputFile.is_open()){
        std::cerr << "Error al abrir el archivo de salida." << std::endl;
        return 0;
    }
    
    vector<vector<short>> parityCheckMatrix = deco.parityCheckMatrix();
    
    while (true) {

        vector<short> decodedWord;
        
        vector<short> receivedWord = deco.readBlockSymbolFile();

        transform(receivedWord.begin(), receivedWord.end(), receivedWord.begin(), [](short value) {
            return (value << 8) | ((value >> 8) & 0xFF);
        });

        std::reverse(receivedWord.begin(), receivedWord.end());
   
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

                pair<vector<short>, vector<short>> error = deco.ForneysAlgorithm(rootsIndexes, errorLocatorPolynomial, errorEvaluatorPolynomial);
                vector<short> errorPolynomial = error.first;
                vector<short> errorLocations = error.second;

                decodedWord = deco.Decode(receivedWord, errorLocations, errorPolynomial);

                std::reverse(decodedWord.begin(), decodedWord.end());
                transform(decodedWord.begin(), decodedWord.end(), decodedWord.begin(), [](short value) {
                    return (value << 8) | ((value >> 8) & 0xFF);
                });

            }
            else {
                decodedWord = receivedWord;
                std::reverse(decodedWord.begin(), decodedWord.end());
                transform(decodedWord.begin(), decodedWord.end(), decodedWord.begin(), [](short value) {
                    return (value << 8) | ((value >> 8) & 0xFF);
                });

            }         
        }
        else {
            decodedWord = receivedWord;
            std::reverse(decodedWord.begin(), decodedWord.end());
            transform(decodedWord.begin(), decodedWord.end(), decodedWord.begin(), [](short value) {
                return (value << 8) | ((value >> 8) & 0xFF);
            });  
        }     
        
        outputFile.write((char*)decodedWord.data(), decodedWord.size() * sizeof(short));

        deco.nextBlock();

    }

    outputFile.close(); 

    return 0;
}
