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