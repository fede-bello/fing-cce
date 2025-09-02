# Project Error Correcting Codes

---

GitLab repository: https://gitlab.fing.edu.uy/federico.bello/laboratorio-cce

## Decoder Purpose (PDF417 Reed–Solomon)

This project implements a decoder for one of the shortened Reed–Solomon (RS) codes used in the PDF417 barcode. These RS codes are defined over the finite field GF(929) and have parameters [n, n − r, r + 1] with n ≤ 928 and r = 2s + 1, where s ∈ {0, 1, 2, ..., 8}. The project also investigates the error- and erasure-correction capability of these codes under random corruption and erasures.

## Project Folder Structure

- **doc:** Contains project background, requirements, code documentation, and the report.
- **include:** Holds all project header files.
- **src:** Contains the application's source files.
- **test:** Includes all test code files and intermediate results.
- **exp:** Holds experiment results.
- **utils:** Contains extra executable files or auxiliary functions. They are zipped due to size constraints, so unzip them before using them.

## Compilation and Cleanup

Execute every command in the parent directory, i.e., /laboratorio-cce/

To clean the compilation:

```
make clean
```

To compile:

```
make
```

All options for the build are available for modification in the Makefile.

## Tests

The repository comes with two default test scripts: `./test/testingR.sh` and `./test/testingE.sh`. These scripts test the error probability of the block by changing the amount of redundancy and testing erasures, respectively. Both tests save results into the exp directory, where the results are already loaded. To test personalized data, the pipeline would be:

```
./utils/eechannel -q 929 -n <code_dimension> -R <amount_blocks> -s <seed> test/misdatos.dat
./utils/rsencode -q 929 -n <code_length> -r <redundancy> test/misdatos.dat test/misdatos.rse
./utils/eechannel -q 929 -n <code_length> -e <error_probability> -b <erasure_probability> -B <erasure_length> -s <seed> test/misdatos.rse
./rsdecode -n <code_length> -r <redundancy>
```

This creates random data and saves it in `test/misdatos.dat`, then encodes that data and saves it in `test/misdatos.rse`, simulates a channel, and finally attempts decoding. To analyze the results:

```
./utils/diffblock -q 929 -n <code_dimension> test/misdatos.dat output.dat
```

Try running `./rsdecode` without any arguments to see available options and more information.
