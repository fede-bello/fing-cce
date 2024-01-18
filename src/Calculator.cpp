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
        // cout<<"No se puede dividir por 0"<<endl;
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

short Calculator::EvaluatePolyWithNonZero(vector<short> poly, short i){
                                                // i its the i from alpha^i, therefore we can make use of the table
    short res = 0;
    for (long unsigned int j = 0; j < poly.size(); j++){
        res = Add(res, Multiplication(poly[i],gf929alog[Multiplication(i,j)]));
    }
    return res;
}

vector<short> Calculator::PolyDerivative(vector<short> poly){
    vector<short> res(poly.size()-1);
    for (long unsigned int i = 1; i < poly.size(); i++){
        res[i-1] = Multiplication(i, poly[i]);
    }
    return res;
}

std::pair<std::vector<short>, std::vector<short>> Calculator::PolyDivision(vector<short> numerator, vector<short> denominator) {
    std::vector<short> quotient, remainder;

    // Remove the leading zeros in the denominator (just in case, it shouldnt happen)
    while (!denominator.empty() && denominator.back() == 0) {
        denominator.pop_back();
    }

    if (denominator.empty() || denominator[denominator.size()-1]==0) {
        std::cerr << "Error: Division by zero!" << std::endl;
        return std::make_pair(quotient, remainder);
    }

    int numDegree = numerator.size() - 1;
    int denDegree = denominator.size() - 1;
    remainder = numerator;

    if (numDegree < denDegree) {
        quotient.push_back(0);
        return std::make_pair(quotient, numerator);
    }

    quotient.resize(numDegree - denDegree + 1, 0);


    // Perform division
    for (int i = numDegree; i >= denDegree; --i) {
        int term = Division(remainder[i], denominator[denDegree]);

        quotient[i - denDegree] = term;

        for (int j = 0; j <= denDegree; ++j) {
            remainder[i - j] = Subtract(remainder[i-j],Multiplication(term,denominator[denDegree - j]));
        }
    }

    // Remove extra zeros
    while (remainder.size()!=1 && remainder.back() == 0) {
        remainder.pop_back();
    }

    return std::make_pair(quotient, remainder);
}

std::vector<short> Calculator::PolySubtraction(vector<short> poly1, vector<short> poly2) {
    size_t maxDegree = std::max(poly1.size()-1, poly2.size()-1);

    // Make the polynomials have the same size
    std::vector<short> paddedPoly1(maxDegree+1, 0);
    std::vector<short> paddedPoly2(maxDegree+1, 0);

    for (size_t i = 0; i < poly1.size(); ++i) {
        paddedPoly1[i] = poly1[i];
    }

    for (size_t i = 0; i < poly2.size(); ++i) {
        paddedPoly2[i] = poly2[i];
    }

    std::vector<short> result(maxDegree+1);
    for (size_t i = 0; i < maxDegree+1; ++i) {
        result[i] = Subtract(paddedPoly1[i], paddedPoly2[i]);
    }

    // Remove leading zeros in the result
    while (!result.empty() && result.back() == 0) {
        result.pop_back();
    }

    return result;
}
