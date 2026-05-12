#include <iostream>
#include <mpi.h>


int main(int argc, char** argv) {
    // 生成两个大向量
    int N =1e7;
    int* a = new int[N];
    int* b = new int[N];
    for (int i = 0; i < N; i++) {
        //a[i] = rand() % 100;
        //b[i] = rand() % 100;
	a[i] = (i+1) % 100;
    	b[i] = 2;	
    }
    int result = 0; // 记录结果
    double time = 0; //记录运行时间

    // 并行初始化
    MPI_Init(&argc, &argv);

    // 开始计时
    MPI_Barrier(MPI_COMM_WORLD);
    double time_start = MPI_Wtime();
    int rank = 0;
    int size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    
    // 每个进程分配到的数据个数
    int number0 = N / size;
    int number = number0;
    for (int i = 0; i < N - number0*size; i=i+1){
	    if (rank == i){
		    number = number0 + 1;
	    }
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
    //MPI_Reduce_scatter(&c, &dot_product, lena, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    MPI_Reduce(&c, &dot_product, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0){
        result = dot_product;
	double time_end = MPI_Wtime();
	time = time_end - time_start;
	printf("the number of processors: %d \n",size);
    	printf("the dot product of A and B is %d \n",result);
    	printf("the time is %.4e \n\n",time);
    }

    MPI_Finalize();

}
