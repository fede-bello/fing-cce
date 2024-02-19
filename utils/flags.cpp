#include <string>
#include <iostream> 

using namespace std;

bool flags(int &n, int &r, string &symbolfile, string &erasfile, string &outputfile, int argc, char *argv[]) {
    symbolfile = "test/misdatos.ech"; 
    erasfile = "test/misdatos.eras"; 
    outputfile = "exp/output.dat";
    
    if (((argc == 2) && (string(argv[1]) == "-h")) || argc==1){
        cerr << "Usage of: rsdecode -n n -r r -s symbolfile -e erasfile -o outputfile:" << endl;
        cerr << "Flags: " << endl;
        cerr << "n:              block length" << endl;
        cerr << "r:              code redundancy" << endl;
        cerr << "symbolfile:     file containing the received symbols (default: test/misdatos.ech)" << endl;
        cerr << "erasfile:       file containing the erasure positions (default: test/misdatos.eras)" << endl;
        cerr<< "outputfile:      file containing the decoded symbols (default: exp/output.dat)" << endl;
        cerr<< "Example: rsdecode -n 96 -r 32 -s test/misdatos.ech -e test/misdatos.eras -o exp/output.dat" << endl;
        return false; 
    }

    bool flagR = false;
    bool flagN = false;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "-n" && i + 1 < argc) {
            n = atoi(argv[i + 1]);
            flagN = true;
            i++; 
        } else if (arg == "-r" && i + 1 < argc) {
            r = atoi(argv[i + 1]);
            flagR = true;
            i++; 
        } else if (arg == "-s" && i + 1 < argc) {
            symbolfile = argv[i + 1];
            i++; 
        } else if (arg == "-e" && i + 1 < argc) {
            erasfile = argv[i + 1];
            i++; 
        } else if (arg == "-o" && i + 1 < argc) {
            outputfile = argv[i + 1];
            i++;
        } else {
            cerr << "Usage of: rsdecode -n n -r r -s symbolfile -e erasfile -o outputfile:" << endl;
            cerr << "Flags: " << endl;
            cerr << "n:              block length (default: 96)" << endl;
            cerr << "r:              code redundancy (default: 32)" << endl;
            cerr << "symbolfile:     file containing the received symbols (default: test/misdatos.ech)" << endl;
            cerr << "erasfile:       file containing the erasure positions (default: test/misdatos.eras)" << endl;
            cerr<< "outputfile:      file containing the decoded symbols (default: exp/output.dat)" << endl;
            cerr<< "Example: rsdecode -n 96 -r 32 -s test/misdatos.ech -e test/misdatos.eras -o exp/output.dat" << endl;
            return false; 
        }
    }

    if (n <= 0 || r < 0){
            cerr << "n and r must be positive integers." << endl;
            cerr<< "Run without arguments for use instructions." << endl;
            return false;
        }
        if (n <= r){
            cerr << "n must be greater than r." << endl;
            cerr<< "Run without arguments for use instructions." << endl;
            return false;
        }
        if (n>928){
            cerr << "n must be less than 929." << endl;
            cerr<< "Run without arguments for use instructions." << endl;
            return false;
        }

        if (!flagN){
            cerr << "-n flag must be provided." << endl;
            cerr<< "Run without arguments for use instructions." << endl;
            return false;
        }
        if (!flagR){
            cerr << "-r flag must be provided." << endl;
            cerr<< "Run without arguments for use instructions." << endl;
            return false;
        }

    return true;
}