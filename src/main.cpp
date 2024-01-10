#include <iostream>
#include <string>
#include "../include/Decoder.h"
#include "../include/Calculator.h"
using namespace std;


int main()
{

    Decoder deco = Decoder(5, 3,  "utils/misdatos.ech", "utils/misdatos.eras");


   
    vector<short> caca = deco.calculateErasureLocatorPolynomial();

    for (short value : caca) {
        std::cout << value << " ";
    }


    // vector<int> res = deco.readIndexErasFile();

    // cout<< "Indices Borraduras: ";
    // for (int value : res) {
    //     std::cout << value << " ";
    // }
    // cout<<endl;

    // vector<short> symbols = deco.readBlockSymbolFile();

    // cout<< "Simbolos: ";
    // for (int value : symbols) {
    //     std::cout << value << " ";
    // }
    // cout<<endl;

    // res = deco.readIndexErasFile();

    // cout<< "Indices Borraduras: ";
    // for (int value : res) {
    //     std::cout << value << " ";
    // }
    // cout<<endl;

    //  symbols = deco.readBlockSymbolFile();

    // cout<< "Simbolos: ";
    // for (int value : symbols) {
    //     std::cout << value << " ";
    // }
    // cout<<endl;

    return(0);
}
