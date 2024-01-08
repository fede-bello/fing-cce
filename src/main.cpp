#include <iostream>
#include <string>
#include "../include/Decoder.h"
using namespace std;

int main()
{
    string filename = "temp";

    Decoder deco = Decoder(5, 0, filename, "xd" );

    vector<char> res = deco.readBlockTEMP(filename);

    cout<< "Holaaa" << endl;
    cout<< res.size() <<endl;
    for (unsigned i=0; i< res.size(); i++){
        cout << res[i];
    }
    cout<<endl;

    return(0);
}
