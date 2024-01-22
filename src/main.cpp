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
void saveBitsToFile(const vector<short>& bits, ofstream& outputFile) {
    for (short bit : bits) {
        outputFile << bit;
    }
}


int main() {
   
    Decoder deco = Decoder(96, 32, "utils/misdatos.ech", "utils/misdatos.eras");

    ofstream outputFile("output.txt");  
    
    vector<vector<short>> parityCheckMatrix = deco.parityCheckMatrix();
    

    while (true) {
        vector<short> decodedWord;
        vector<short> receivedWord = deco.readBlockSymbolFile();
   
        if (receivedWord.empty()) {
            cout<<"No more blocks to read"<<endl;
            break;
        }

        vector<int> indexErasures = deco.readIndexErasFile();
        
        if (!deco.isUncorrectable(indexErasures)) {

            vector<short> syndromePolynomial = deco.calculateSyndromePolynomial(receivedWord, parityCheckMatrix); 
        

            if (!syndromePolynomial.empty()){
                                
                vector<short> erasureLocatorPolynomial = deco.calculateErasureLocatorPolynomial(); 

                vector<short> modifiedSyndromePolynomial = deco.calculateModifiedSyndromePolynomial(syndromePolynomial, erasureLocatorPolynomial); 
               
                pair<vector<short>, vector<short>> res = deco.extendedEuclideanAlgorithm(modifiedSyndromePolynomial); 
                
                vector<short> errorLocatorPolynomial = res.first; 
                
                vector<short> errorEvaluatorPolynomial = res.second; 
                
                errorLocatorPolynomial = deco.recalculateErrorLocatorPolynomial(erasureLocatorPolynomial, errorLocatorPolynomial);

                pair<vector<short>, vector<short>> errors = deco.ChienSearch(errorLocatorPolynomial);
             
                vector<short> roots = errors.first;
                
                vector<short> rootsIndexes = errors.second;

                vector<short> errorPolynomial = deco.ForneyAlgorithm(rootsIndexes, errorLocatorPolynomial, errorEvaluatorPolynomial);

                
                vector<short> errorLocations = deco.CalculateErrorLocations(rootsIndexes);

                decodedWord = deco.Decode(receivedWord, errorLocations, errorPolynomial);
                std::reverse(decodedWord.begin(), decodedWord.end());

                transform(decodedWord.begin(), decodedWord.end(), decodedWord.begin(), [](short value) {
                return (value << 8) | ((value >> 8) & 0xFF);
            });

                // for (auto i: decodedWord){
                //     printBits(i);
                // }
            }
            else {
                decodedWord = receivedWord;
                        std::reverse(decodedWord.begin(), decodedWord.end());
            transform(decodedWord.begin(), decodedWord.end(), decodedWord.begin(), [](short value) {
                            return (value << 8) | ((value >> 8) & 0xFF);

                        });
                // for (auto i: decodedWord){printBits(i);};

            }         
        }
        else{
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
