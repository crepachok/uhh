#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
	pid_t pid = fork();

	if (pid == 0){
		printf("Child process pid: %d\n", getpid());
		sleep(5);
		_exit(228);
	}
	else{
		printf("Parent process pid: %d. Waiting child...\n", getpid());

		int status;
		int c_pid = wait(&status);

		printf("Child process pid: %d. Ended with status code: %d\n", c_pid, status);
	}
}