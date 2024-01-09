#include <iostream> 
#include <string>
#include <fstream>
#include <vector>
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

};


#endif