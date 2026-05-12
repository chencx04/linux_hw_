#include <iostream>
#include <mpi.h>
#include <math.h>

int main(int argc, char** argv) {
    
    MPI_Init(&argc, &argv);

    MPI_Barrier(MPI_COMM_WORLD);
    double start_time = MPI_Wtime();
    double result = 0;
    int rank = 0;
    int size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    double h = 1e-8; // 单位网格的长度 
    double len = 1.0 / size; // 每个进程需要计算的区间长度
    double a = rank * len; // 每个进程计算区间的起点
    double b = a + len; // 每个进程计算区间的终点

    // 每个进程需要计算的网格数
    int number = len / h; 
    if (number * h < len) {
        number = number + 1;
    }

    double sum = 0;
    double f1 = 0;
    double f2 = 0;
    // 累加前面网格的梯形面积
    for (int i = 0; i < number-1; i++) {
        f1 = exp(a + i * h);
        f2 = exp(a + (i + 1) * h);
        sum += (f1 + f2) * h / 2;
    }
    // 加上最后一个网格（长度可能不是 h ）
    f1 = exp(a + (number-1) * h);
    f2 = exp(b);
    sum += (f1 + f2) * (len - (number-1) * h) / 2;

    MPI_Reduce(&sum, &result, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        double end_time = MPI_Wtime();
        double time = end_time - start_time;
        printf("the number of processors is %d \n", size);
        printf("the integral of exp(x) from 0 to 1 is %.14f \n", result);
        printf("the time is %.4e \n \n", time);
    }


    MPI_Finalize();

    return 0;
}
