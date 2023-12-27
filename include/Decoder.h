#include <iostream> 
#include <string>
#include <fstream>
#include <vector>
using namespace std; 
#ifndef Deco
#define Deco


//  viendo el apendice va pseudocodigo:
// precisamos el conjunto K y la palabra reibida "y"
// hay que calcular el sindrome y el error locator polynomial
// hay que calcular el (nuevo) erasure locator polynomial
// hay que calcular el error evaluator polynomial



class Decoder{
    private:
        int n, r;
        string symbolfile, erasfile;

        vector<bool> readBlock(string filename);
    public:
        Decoder(int n, int r, string symbolfile, string erasfile);

        vector<bool> readBlockEraseFile();

        vector<bool> readBlockSymbolFile();
        // vector<bool>  indicesBorraduraBloque(string nombreArchivo);

        // array leerBloqueRecibido(string nombreArchivo);

        // array calcularErasureLocatorPolynomial();

        // array calcularSindrome(array bloqueRecibido);

        // array calcularErrorLocatorPolynomial();
        
        // array calcularErrorEvaluatorPolynomial();
        
};

#endif