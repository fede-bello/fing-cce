#include <iostream>
#include <string>
#include "../include/Decoder.h"
#include "../include/Calculator.h"
using namespace std;


int main()
{

    Decoder deco = Decoder(4, 0, "utils/misdatos.ech", "utils/misdatos.eras");

    Calculator calc = Calculator(929);

    cout<< calc.Multiplication(1, 2) <<endl;

    cout<< calc.Multiplication(100, 23) <<endl;

    cout<< calc.Multiplication(0, 929) <<endl;

    cout<< calc.Multiplication(7, 928) <<endl;
     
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
