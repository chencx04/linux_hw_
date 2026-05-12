#!/bin/bash
mpicxx find_prime_number.cpp -o find_prime_number.out
mpirun -np 1 ./find_prime_number.out
mpirun -np 2 ./find_prime_number.out
mpirun -np 4 ./find_prime_number.out
