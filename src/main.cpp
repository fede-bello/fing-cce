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

int main() {
    Decoder deco = Decoder(10, 3, "utils/misdatos.ech", "utils/misdatos.eras");

    ofstream outputFile("output.txt");  // Open the output file
    while (true) {
        vector<short> xr = deco.readBlockSymbolFile();
        if (xr.empty()) {
            cout<<"No more blocks to read"<<endl;
            break;
        }

        vector<int> indexErasures = deco.readIndexErasFile();
        vector<vector<short>> parityCheckMatrix = deco.parityCheckMatrix();
        vector<short> syndromePolynomial = deco.calculateSyndromePolynomial();
        vector<short> erasureLocatorPolynomial = deco.calculateErasureLocatorPolynomial();

        if (!deco.isUncorrectable(indexErasures)) {
            vector<short> modifiedSyndromePolynomial = deco.calculateModifiedSyndromePolynomial(syndromePolynomial, erasureLocatorPolynomial);
            pair<vector<short>, vector<short>> res = deco.extendedEuclideanAlgorithm(modifiedSyndromePolynomial, erasureLocatorPolynomial);
            vector<short> errorLocatorPolynomial = res.first;
            vector<short> errorEvaluatorPolynomial = res.second;
            errorLocatorPolynomial = deco.recalculateErrorLocatorPolynomial(errorLocatorPolynomial, errorEvaluatorPolynomial);
            pair<vector<short>, vector<short>> errors = deco.ChienSearch(errorLocatorPolynomial);
            vector<short> roots = errors.first;
            vector<short> rootsIndexes = errors.second;
            vector<short> errorPolynomial = deco.ForneyAlgorithm(roots, errorLocatorPolynomial, errorEvaluatorPolynomial);
            vector<short> errorLocations = deco.CalculateErrorLocations(rootsIndexes);

            vector<short> decodedWord = deco.Decode(xr, errorLocations, errorPolynomial);

            // Save sorted values to file
            saveValuesToFile(decodedWord, outputFile);
        }
    }

    outputFile.close();  // Close the output file
    cout << "Sorted values saved to output.txt" << endl;
    return 0;
}
