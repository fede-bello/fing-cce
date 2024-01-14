#include <iostream>
#include <string>
#include "../include/Decoder.h"
#include "../include/Calculator.h"
using namespace std;


int main()
{

    Decoder deco = Decoder(5, 3, "utils/misdatos.ech", "utils/misdatos.eras");   
    Calculator calc = Calculator(929);



        // Example usage
    std::vector<short> numerator = {1,1,1};   // 4 - 3x^2 + 6x^3 + 2x^4
    std::vector<short> denominator = {1};            // 2 + x

    auto result = calc.PolyDivision(numerator, denominator);

    std::cout << "Quotient: ";
    for (auto i : result.first) {
        std::cout << i << " ";
    }   
    cout<<endl;
    cout<<"Remainder: " ;
    for (auto i : result.second) {
        std::cout << i << " ";
    }
    cout<<endl;
}
