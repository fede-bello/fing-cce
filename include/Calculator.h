#include <iostream> 
#include <string>
#include <fstream>
#include <vector>
#include <tuple>
#include "gf929tables.h"
using namespace std; 
#ifndef Calc
#define Calc

class Calculator{
    private:
        int q = 929;
    public:
    
        Calculator(){};

        Calculator(int q){this->q = q;};

        short Add(int num1, int num2);

        short Subtract(int num1, int num2);     

        short Multiplication(int num1, int num2);

        short Inverse(int num);

        short Division(int num1, int num2);

        vector<short> PolyMultiplication(vector<short> poly1, vector<short> poly2);

        short EvaluatePolyWithNonZero(vector<short> poly, short i);

        vector<short> PolyDerivative(vector<short> poly);

        // first entry is the quotient and the second entry is the remainder
        pair<vector<short>, vector<short>> PolyDivision(vector<short> dividendo, vector<short> divisor);

        vector<short> PolySubtraction(vector<short> poly1, vector<short> poly2);
        

};


#endif