#!/bin/bash
mpicxx calculate_definite_integral_trap.cpp -o calculate_definite_integral_trap.out
mpirun -np 1 ./calculate_definite_integral_trap.out
mpirun -np 2 ./calculate_definite_integral_trap.out
mpirun -np 4 ./calculate_definite_integral_trap.out
mpirun -np 8 ./calculate_definite_integral_trap.out
