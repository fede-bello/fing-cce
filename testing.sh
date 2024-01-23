./utils/eechannel -q 929 -n 64 -R 100000 test/misdatos.dat
./utils/rsencode -q 929 -n 96 -r 32 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 96 -e 0.006 -b 0.1 -B 24 test/misdatos.rse