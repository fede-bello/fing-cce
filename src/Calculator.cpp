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
        cerr << "Error: Division by 0" << endl;
        return 0;
    }
    return Multiplication(num1,Inverse(num2));
}

vector<short> Calculator::PolyMultiplication(vector<short> poly1, vector<short> poly2){ 
    if(!(poly1.empty() || poly2.empty())){
        vector<short> res(poly1.size() + poly2.size() - 1, 0);  
        for (int i = 0; i < (int)poly1.size(); i++){
            for (int j = 0; j < (int)poly2.size(); j++){
                res[i+j] = Add(res[i+j], Multiplication(poly1[i], poly2[j]));
            }
        }
        return res;
    }
    else {
        return {};
    }
}

short Calculator::EvaluatePolyWithNonZero(vector<short> poly, short i){
                                                // i its the i from alpha^i, therefore we can make use of the table
    if (!(poly.empty() || (poly.size() == 1 && poly[0] == 0))){
    
        int size = (int)poly.size();
        short res = poly[size - 1];

        for (int j = size - 2; j >= 0; j--){
            res = Add(poly[j], Multiplication(res, gf929alog[i % (this->q-1)]));
        }

        return res;
    } 
    else {
        return 0;
    }
}

vector<short> Calculator::PolyDerivative(vector<short> poly){
    if (!poly.empty()){
        vector<short> res(poly.size()-1);
        for (long unsigned int i = 1; i < poly.size(); i++){
            res[i-1] = Multiplication(i, poly[i]);
        }
        return res;
    }
    else {
        return {};
    }
}

std::pair<std::vector<short>, std::vector<short>> Calculator::PolyDivision(vector<short> numerator, vector<short> denominator) {
    std::vector<short> quotient, remainder;

    // Remove the leading zeros in the denominator (just in case, it shouldnt happen)
    while (!denominator.empty() && denominator.back() == 0) {
        denominator.pop_back();
    }

    if (denominator.empty()) {
        std::cerr << "Error: Division by zero!" << std::endl;
        return std::make_pair(quotient, remainder);
    }
    else if (!numerator.empty()) {
        int numDegree = numerator.size() - 1;
        int denDegree = denominator.size() - 1;
        remainder = numerator;

        if (numDegree < denDegree) {
            quotient.push_back(0);
        }
        else {
            quotient.resize(numDegree - denDegree + 1, 0);

            for (int i = numDegree; i >= denDegree; --i) {
                int term = Division(remainder[i], denominator[denDegree]);

                quotient[i - denDegree] = term;

                for (int j = 0; j <= denDegree; ++j) {
                    remainder[i - j] = Subtract(remainder[i-j], Multiplication(term, denominator[denDegree - j]));
                }
            }

            // Remove extra zeros
            while (remainder.size()!=1 && remainder.back() == 0) {
                remainder.pop_back();
            }
        }
    }
    
    return std::make_pair(quotient, remainder);
    
}

std::vector<short> Calculator::PolySubtraction(vector<short> poly1, vector<short> poly2) {
    size_t maxDegree = std::max(poly1.size(), poly2.size());
    std::vector<short> result(maxDegree);

    for (size_t i = 0; i < maxDegree; ++i) {
        short term1 = (i < poly1.size()) ? poly1[i] : 0;
        short term2 = (i < poly2.size()) ? poly2[i] : 0;
        result[i] = Subtract(term1, term2);
    }

    // Remove leading zeros in the result
    while (!result.empty() && result.back() == 0) {
        result.pop_back();
    }

    return result;
}
