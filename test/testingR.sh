./utils/eechannel -q 929 -n 64 -R 1000000 -s 42 test/misdatos.dat 
./utils/rsencode -q 929 -n 72 -r 8 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 72 -e 0.006 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 72 -r 8 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 72 -r 8 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 72 -e 0.01 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 72 -r 8 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 72 -r 8 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 72 -e 0.03 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 72 -r 8 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 72 -r 8 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 72 -e 0.1 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 72 -r 8 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 72 -r 8 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 72 -e 0.3 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 72 -r 8 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 72 -r 8 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 72 -e 0.6 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 72 -r 8 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 80 -r 16 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 80 -e 0.006 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 80 -r 16 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 80 -r 16 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 80 -e 0.01 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 80 -r 16 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 80 -r 16 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 80 -e 0.03 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 80 -r 16 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 80 -r 16 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 80 -e 0.1 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 80 -r 16 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 80 -r 16 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 80 -e 0.3 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 80 -r 16 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 80 -r 16 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 80 -e 0.6 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 80 -r 16 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 96 -r 32 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 96 -e 0.006 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 96 -r 32 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 96 -r 32 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 96 -e 0.01 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 96 -r 32 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 96 -r 32 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 96 -e 0.03 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 96 -r 32 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 96 -r 32 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 96 -e 0.1 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 96 -r 32 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 96 -r 32 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 96 -e 0.3 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 96 -r 32 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 96 -r 32 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 96 -e 0.6 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 96 -r 32 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt
./utils/rsencode -q 929 -n 128 -r 64 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 128 -e 0.006 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 128 -r 64 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 128 -r 64 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 128 -e 0.01 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 128 -r 64 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 128 -r 64 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 128 -e 0.03 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 128 -r 64 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 128 -r 64 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 128 -e 0.1 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 128 -r 64 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 128 -r 64 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 128 -e 0.3 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 128 -r 64 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt
echo "----------------------" >> exp/redundancy.txt 
./utils/rsencode -q 929 -n 128 -r 64 test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n 128 -e 0.6 -b 0.1 -B 24 -s 42 test/misdatos.rse
time ./rsdecode -n 128 -r 64 >> exp/redundancy.txt
./utils/diffblock -q 929 -n 64 test/misdatos.dat output.dat >> exp/redundancy.txt

