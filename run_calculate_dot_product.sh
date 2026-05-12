#!/bin/bash
mpicxx calculate_dot_product.cpp -o calculate_dot_product.out
mpirun -np 1 ./calculate_dot_product.out
mpirun -np 2 ./calculate_dot_product.out
mpirun -np 4 ./calculate_dot_product.out
mpirun -np 8 ./calculate_dot_product.out
