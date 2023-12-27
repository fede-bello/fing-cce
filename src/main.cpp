#include <iostream>
#include <string>
#include "../include/Decoder.h"
using namespace std;

int main()
{
    string filename = "utils/misdatos.eras";
    Decoder deco = Decoder(4, 0, filename, "xd" );
    vector<bool> res = deco.readBlockTEMP(filename);

    cout<< "Holaaa" << endl;
    cout<< res.size() <<endl;
    for (unsigned i=0; i< res.size(); i++){
        cout << res[i];
    }

    return(0);
}
