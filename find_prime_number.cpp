#include <iostream>
#include <mpi.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int MAX = 10000000;
    int result = 0;
    MPI_Barrier(MPI_COMM_WORLD);
    double start_time = MPI_Wtime();
    int rank = 0;
    int size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // 不预先存储素数范围数组，
    // 分配数据和判断素数同时进行

    int scale = 0;
    int x = 0;
    int i = 3;
    int is_prime = 1;
    int count = 0;
    while (scale * size + rank <= MAX){
        // 判断x是否是素数
        x = scale * size + rank;
        if (x > 2){
            if (x % 2 == 0){
                is_prime = 0;
            }
	    else{
            	i = 3;
            	while (i*i <= x){
                	if (x % i == 0){
                    		is_prime = 0;
                    		break;
                	}
                	i = i + 2;
	    	}
	    }
	    if (is_prime == 1){
		    count = count + 1;
	    }
        }
        is_prime = 1;
        scale = scale + 1;
    }

    printf("professor: %d, the number of prime numbers is %d \n", rank, count);

    MPI_Reduce(&count, &result, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    result = result + 1; // 把 2 加进去
    if (rank == 0){
        double time = MPI_Wtime() - start_time;
        printf("the number of processors is %d \n", size);
        printf("the totalnumber of prime numbers is %d \n", result);
        printf("the time is %.4e \n \n", time);
    }

    MPI_Finalize();

    return 0;
    
}
