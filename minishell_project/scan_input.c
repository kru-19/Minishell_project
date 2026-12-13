#include"main.h"
int ret = 0;
void signal_handler(int signum)
{
	// if pid = 0 means , no foreground process is running then shld execute the minishell
	if(ret == 0)
	{
		printf("%s\n",prompt);
	}
}
void scan_input(char *prompt, char *input_string)
{
	signal(SIGINT, signal_handler);
	while(1)
	{
	printf("%s", prompt);
	scanf(" %[^\n]", input_string);

	if( strncmp(input_string, "PSI=", 4) == 0)
	{
		if(input_string[4] != ' ')
		{
                 	strcpy(prompt, input_string+4);   
		}
		else
		{
			printf("command not found\n");
		}
	}
	else
	{
	char *command = get_command(input_string);

	int ret_value =	check_command_type(command);

		 if(ret_value == BUILTIN)
		{
			execute_internal_commands(input_string);
		}
		else if(ret_value == EXTERNAL)
		{
			int convert_cmnd_to_array(char *input,char * argv[])
			{
				char *token;
				int i = 0;
				token = strtok(input, " \t\n");
				while(token != NULL)
				{
					argv[i] = token;
					i++;
					token =	strtok(NULL, " \t\n");
				}
				argv[i]  = NULL;
				return i;
			}
			char ori_input[100];
			char *pipe_position;
			char *argv[50];
			strcpy(ori_input, input_string);
			pipe_position	= strchr(ori_input,'|');
			// case1 : pipe is absent
			if(pipe_position == NULL)
			{

				int ret = fork();
				if(ret == 0)
				{
					//child process
					signal(SIGINT, SIG_DFL);//if child process is running means, it shld terminate
					convert_cmnd_to_array(ori_input,argv);
					execvp(argv[0],argv);
				}
				else if(ret > 0)
				{
					//parent process
					waitpid(ret , NULL, 0);
				}
				else
					perror("fork");
			}
			else
			{
				*pipe_position = '\0';
				char *left_cmnd = ori_input;
			        char *right_cmnd = pipe_position+1;	
				
				char *left_argv[50];
				char *right_argv[50];

				convert_cmnd_to_array(left_cmnd,left_argv);
				convert_cmnd_to_array(right_cmnd,right_argv);

				int fd[2];
				if(pipe(fd) == -1)
				{
					perror("pipe");
					return;
				}
				int ret1  = fork();
				if(ret1  == 0)
				{
					//first child, writing into pipe
					close(fd[0]);
					dup2(fd[1],1);
					execvp(left_argv[0],left_argv);

					perror("execvp");
       					 _exit(1);
				}
				else if(ret1 < 0)
				{
					perror("fork");
					return;
				}
				int ret2 = fork();
				if(ret2 == 0)
				{
					//second child ,reading from pipe
					close(fd[1]);
					dup2(fd[0],0);
					execvp(right_argv[0],right_argv);

					perror("execvp");
       					 _exit(1);
				}
				else if(ret2 < 0 )
				{
					perror("fork");
					return;
				}
				close(fd[0]);
				close(fd[1]);
				waitpid(ret1 , &status , 0);
				waitpid(ret2 , &status , 0);
				 
			}


		}
		else if(ret_value == NO_COMMAND)
		{
			printf("Invalid Command\n");
		}
	}
}
}
