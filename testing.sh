./utils/eechannel -q 929 -n 5 -R 4 test/misdatos.dat
./utils/rsencode -q 929 -n 10 -r 5 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 10 -e 0.1 -b 0.2 -B 2 test/misdatos.rse