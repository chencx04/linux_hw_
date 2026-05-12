#include <iostream>
#include <mpi.h>


int main(int argc, char** argv) {
    // 生成两个大向量
    int N =1e7;
    int* a = new int[N];
    int* b = new int[N];
    for (int i = 0; i < N; i++) {
        a[i] = rand() % 100;
        b[i] = rand() % 100;
    }
    int result = 0; // 记录结果

    // 并行初始化
    MPI_Init(&argc, &argv);

    int rank = 0;
    int size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int* time = new int[size];
    
    // 每个进程分配到的数据个数
    int number0 = N / size + 1;
    int number = number0;
    if (rank == size - 1) {
        number = N - number0 * (size-1);
    }

    // 每个进程计算本地子向量的点积
    int* part_a = new int[number];
    int* part_b = new int[number];
    int c = 0;
    part_a = &a[rank*number0];
    part_b = &b[rank*number0];
    for (int i = 0; i < number; i++) {
        c += part_a[i] * part_b[i];
    }

    int dot_product = 0;
    // 规约求和 + 存储数据
    int lena[size] = {0};
    lena[0] = 1;
    MPI_Reduce_scatter(&c, &dot_product, lena, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

    if (rank == 0){
        result = dot_product;
    }

    time[rank] = MPI_Wtime();

    MPI_Finalize();

    printf("the dot product of A and B is %d \n",result);
    printf("the time is %.4d \n",time[0]);
}
