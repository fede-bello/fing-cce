#include "../include/Calculator.h"

short Calculator::Add(int num1, int num2){
    return (num1 + num2) % this->q;
}

short Calculator::Subtract(int num1, int num2){
    return (num1 - num2 + 929) % this->q;
}

short Calculator::Multiplication(int num1, int num2){
    return (num1 * num2) % this->q;
}

short Calculator::Inverse(int num){
    return gf929inv[num];
}

short Calculator::Division(int num1, int num2){
    if (num2 == 0){
        cout<<"No se puede dividir por 0"<<endl;
        return 0;
        // agregar exception
    }
    return Multiplication(num1,Inverse(num2));
}

vector<short> Calculator::PolyMultiplication(vector<short> poly1, vector<short> poly2){ 
    vector<short> res(poly1.size() + poly2.size() - 1, 0);  // Inicializado con ceros
    for (long unsigned int i = 0; i < poly1.size(); i++){
        for (long unsigned int j = 0; j < poly2.size(); j++){
            res[i+j] = Add(res[i+j], Multiplication(poly1[i], poly2[j]));
        }
    }
    return res;
}


