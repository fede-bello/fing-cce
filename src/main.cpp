#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  // Include the necessary header for sorting
#include "../include/Decoder.h"
#include "../include/Calculator.h"

using namespace std;

void saveValuesToFile(const vector<short>& values, ofstream& outputFile) {
    // Copy the values to a temporary vector to avoid modifying the original vector

    for (short value : values) {
        outputFile << value << " ";
    }
}

void printBits(short num) {
    for (int i = 15; i >= 0; --i) {
        std::cout << ((num >> i) & 1);
        if (i==8) std::cout << " ";
    }
    cout<<" ";
}

int main() {
    Decoder deco = Decoder(10, 7, "utils/misdatos.ech", "utils/misdatos.eras");

    // ofstream outputFile("output.txt");  // Open the output file
    
    vector<vector<short>> parityCheckMatrix = deco.parityCheckMatrix();

    while (true) {
        vector<short> receivedWord = deco.readBlockSymbolFile();

        if (receivedWord.empty()) {
            cout<<"No more blocks to read"<<endl;
            break;
        }

        vector<int> indexErasures = deco.readIndexErasFile();





        if (!deco.isUncorrectable(indexErasures)) {

            vector<short> syndromePolynomial = deco.calculateSyndromePolynomial(receivedWord, parityCheckMatrix); // S(x)
        
            vector<short> erasureLocatorPolynomial = deco.calculateErasureLocatorPolynomial(); // M(x)

            vector<short> modifiedSyndromePolynomial = deco.calculateModifiedSyndromePolynomial(syndromePolynomial, erasureLocatorPolynomial); //S*(x)

            pair<vector<short>, vector<short>> res = deco.extendedEuclideanAlgorithm(modifiedSyndromePolynomial); // CREEMOS QUE MAL ACA, PUEDE QUE SEA LA CONDICION DE PARADA
            
            vector<short> errorLocatorPolynomial = res.first; //  Lambda (x)

            // for (auto i: errorLocatorPolynomial) {
            //     cout<<i<<" ";
            // }
            // cout<<endl;
            vector<short> errorEvaluatorPolynomial = res.second; //  Gamma(x)
            // for (auto i: errorEvaluatorPolynomial) {
            //     cout<<i<<" ";
            // }
            // cout<<endl;
            
            errorLocatorPolynomial = deco.recalculateErrorLocatorPolynomial(erasureLocatorPolynomial, errorLocatorPolynomial);

            pair<vector<short>, vector<short>> errors = deco.ChienSearch(errorLocatorPolynomial);
            
            vector<short> roots = errors.first;
            
            vector<short> rootsIndexes = errors.second;
            vector<short> errorPolynomial = deco.ForneyAlgorithm(roots, errorLocatorPolynomial, errorEvaluatorPolynomial);
            vector<short> errorLocations = deco.CalculateErrorLocations(rootsIndexes);
           
            vector<short> decodedWord = deco.Decode(receivedWord, errorLocations, errorPolynomial);

            // for (auto i: decodedWord) {
            //     printBits(i);
            // }
            // cout<<endl;

            // Save sorted values to file
            // saveValuesToFile(decodedWord, outputFile);
        }

    }

    // outputFile.close();  // Close the output file
    // cout << "Sorted values saved to output.txt" << endl;
    cout<<endl;
    return 0;
}
