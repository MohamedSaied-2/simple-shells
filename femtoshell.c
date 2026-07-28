// Add the needed includes

#include <stdio.h>
#include <string.h>

#define LEN 20000

void my_echo(char* arr) {
	int i = 5;

        while(arr[i] != '\0') {
                printf("%c" , arr[i]);
                i++;
        }

        printf("\n");
	fflush(stdout);
}     


int femtoshell_main(int argc, char *argv[]) {
    	// Write your code here

	char buf[LEN];
	
	int status = 0;

        while(1) {

                printf("Zee3 ya sedy > ");
		fflush(stdout);

		if (fgets(buf, sizeof(buf), stdin) == NULL) {
       			 break; 
		}

		buf[strcspn(buf, "\n")] = '\0';

		if (strlen(buf) == 0) {
			continue;
		}

		else if(strncmp(buf , "echo" , 4) == 0) {
                        my_echo(buf);
                }

		else if(strncmp(buf , "exit" , 4) == 0)
		{	
		        printf("Good Bye\n");
			fflush(stdout);
			break;
		}


                else
                {
                        printf("Invalid command\n");
                	fflush(stdout);
			status = 1;
		}

	}

	return status;
}

