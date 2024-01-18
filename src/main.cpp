#include <iostream>
#include <string>
#include "../include/Decoder.h"
#include "../include/Calculator.h"
using namespace std;


int main()
{

    Decoder deco = Decoder(5, 3, "utils/misdatos.ech", "utils/misdatos.eras");   
    Calculator calc = Calculator(929);
    calc.Add(1,1);



        // Example usage
    std::vector<short> numerator = {928,1,928,1};  

    auto result = deco.ChienSearch(numerator);

    std::cout << "Search: ";
    for (auto i : result) {
        std::cout << i << " ";
    }   
    cout<<endl;

}
