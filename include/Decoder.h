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

        vector<short> readBlock(const std::string &filename, const int n);

        vector<int> findIndexErasures(const std::string &filename, const int n);

    // metodos y variables que se pueden acceder de cualquier lado
    public:
        Decoder(int n, int r, string symbolfile, string erasfile);

        // aca hay que siempre llamar primero a "readIndexErasFile" porque es el que NO incrementa la cantidad de bloques leidos
        vector<short> readBlockSymbolFile();

        vector<int> readIndexErasFile();


        // vector<bool>  indicesBorraduraBloque(string nombreArchivo);

        // array leerBloqueRecibido(string nombreArchivo);

        // array calcularErasureLocatorPolynomial();

        // array calcularSindrome(array bloqueRecibido);

        // array calcularErrorLocatorPolynomial();
        
        // array calcularErrorEvaluatorPolynomial();
        
};

#endif