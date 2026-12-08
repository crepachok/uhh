#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define THREADS_NUM 10

int shared = 14;

void* print_hello_world(void* tid){
	printf("Hello world from thread number: %d\n", tid);
	pthread_exit(NULL);
}

int main(){
	pthread_t threads[THREADS_NUM];
	int status, i;

	for (i = 0; i < THREADS_NUM; i++){
		printf("Creating thread number: %d\nShared = %d", i, shared);

		status = pthread_create(&threads[i], nullptr, print_hello_world, (void*)i);
		if (status != 0){
			printf("Failde to create thread number: %d\n", i);
			exit(-1);
		}
	}

	pthread_join(threads[THREADS_NUM], NULL);
	exit(0);
}
