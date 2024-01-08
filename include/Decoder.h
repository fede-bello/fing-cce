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
    // metodos y variables que solo se pueden acceder desde dentro de la clase
    private: 
        int n, r;
        
        int cantBloquesLeidos;

        string symbolfile, erasfile;

        vector<char> readBlock(string filename, int n);
    // metodos y variables que se pueden acceder de cualquier lado
    public:
        Decoder(int n, int r, string symbolfile, string erasfile);

        vector<char> readBlockTEMP(string filename);

        vector<char> readBlockEraseFile();

        vector<char> readBlockSymbolFile();
        // vector<bool>  indicesBorraduraBloque(string nombreArchivo);

        // array leerBloqueRecibido(string nombreArchivo);

        // array calcularErasureLocatorPolynomial();

        // array calcularSindrome(array bloqueRecibido);

        // array calcularErrorLocatorPolynomial();
        
        // array calcularErrorEvaluatorPolynomial();
        
};

#endif