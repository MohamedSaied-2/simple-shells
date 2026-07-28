// Add the needed includes

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_PATH_LENGTH	4096

char* line = NULL;
char** myargv = NULL;
size_t len = 0;
ssize_t nread;
int myargc;
int status = 0;

void my_echo(char *arr)
{

    for (int i = 1 ; i < myargc ; i++) {
    	printf("%s" , myargv[i]);
	
	if ( i < myargc-1) {
		printf(" ");
	}
    }	

    printf("\n");
    fflush(stdout);
}

void my_pwd(void)
{
    char buf[MAX_PATH_LENGTH];

    if ((getcwd(buf, MAX_PATH_LENGTH)) != NULL) {
	printf("%s\n", buf);
    }

    else {
	printf("error\n");
	exit(-1);
    }

}

void my_cd(void) {

	char current[MAX_PATH_LENGTH];

	if (getcwd(current, sizeof(current)) == NULL) {
        	perror("cd: getcwd failed");
        	return;    	
	}
	
	char* target = myargv[1];
	
	if(target == NULL || strcmp(target , "~") == 0) {
		target = getenv("HOME");
		if(target == NULL) { 
			printf("cd: Home not set \n"); 
			return;
		} 		
	}	

	else if(strcmp(target , "-") == 0) {
		
		target = getenv("OLDPWD");
		
		if (target == NULL) {
			printf("cd: OLDPWD not set \n");
			return;
		}

		printf("%s\n" , target);
	}

	if (chdir(target) == 0) {
		setenv("OLDPWD" , current , 1);
		
		char new[MAX_PATH_LENGTH];

		if (getcwd(new , sizeof(new)) != NULL) {
			setenv("PWD" , new , 1);
		}
	}

	else {
		printf("cd: %s: No such file or directory\n" , target);
		status = -14;
	}
}

void tokenize(char *line) {
    int max_words = 10;
    myargc = 0;

    myargv = malloc(max_words * sizeof(char*));

    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (myargc >= max_words - 1) {
            max_words *= 2;
            myargv = realloc(myargv, max_words * sizeof(char*));
        }

        myargv[myargc] = token;
        myargc++;
        
        token = strtok(NULL, " ");
    }
    
    myargv[myargc] = NULL;
}

int picoshell_main(int argc, char *argv[])
{
    // Write your code here



    while (1) {

	printf("Zee3 ya sedy > ");
	fflush(stdout);

	nread = getline(&line, &len, stdin);

	if (nread == -1) {
	    break;
	}

	line[strcspn(line, "\n")] = '\0';

	if (strlen(line) == 0) {
	    continue;
	}

	tokenize(line);

	if (myargv[0] == NULL) {
		free(myargv);
		continue;
	}

	if (strcmp(myargv[0], "echo") == 0) {
	    my_echo(line);
	}

	else if (strcmp(myargv[0], "pwd") == 0) {
	    my_pwd();
	}

	else if (strcmp(myargv[0], "cd") == 0) {
	    my_cd();
	}

	else if (strcmp(myargv[0] , "exit") == 0) {
	    printf("Good Bye\n");
	    fflush(stdout);
	    free(myargv);
	    break;
	}


	else {
		pid_t pid = fork();
		
		if (pid < 0) {
			printf("Error to child\n");
		}

		else if (pid == 0) {
			execvp(myargv[0] , myargv);
			status = 127;	
			printf("%s: command not found\n" , myargv[0]);
			exit(127);
		}	

		else {
			int child_status;

			wait(&child_status);
			
			if (WIFEXITED(child_status)) {
                		status = WEXITSTATUS(child_status);
            		}		
		}
	}
	
	free(myargv);
    }

    free(line);
    return status;
}
