#include"main.h"
char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};
void execute_internal_commands(char *input_string)
{
	int i=0;
	char command[10] ={'\0'};
	while (input_string[i] != ' ' && input_string[i] != '\0')
	{
		command[i] = input_string[i];
		i++;
	}
	command[i] = '\0';

	if(strcmp(command,"exit") == 0)
		exit(0);

	else if(strcmp(command ,"pwd")==0)
	{
		char buffer[50];
		 getcwd(buffer,50);
		 printf("%s\n",buffer);
	}

	else if(strcmp(command, "cd") == 0)
	{	
		 char *cmd = strtok(input_string, " ");
   		 char *arg = strtok(NULL, " ");
       		 if (arg != NULL)
        		{
         		if(chdir(arg) == 0)

				printf("directory changed successfully\n");
        		else
           			 perror("chdir");
	        	}
		
    	}
        else if(strcmp(command, "echo") == 0)
    	{
        	char *arg = input_string + 5;

       		 if(strcmp(arg, "$?") == 0)
       		 {
           		 printf("%d\n", WEXITSTATUS(status));
       		 }
       		 else if(strcmp(arg, "$$") == 0)
       		 {
           	 	 printf("%d\n", getpid());
        	}
       		 else if(strcmp(arg, "$SHELL") == 0)
       		 {
           		 printf("%s\n", getenv("SHELL"));
        	}
       		 else
        	{
           		 printf("%s\n", arg);
       		 }
   	 }
    	else
    	{
       		 printf("Invalid command\n");
	}
}
		
 char *get_command( char *input_string)
{
	int i=0;
	static char command[100] = {'\0'};
	while(input_string[i] != ' ' &&
          input_string[i] != '\t' &&
          input_string[i] != '|' &&
          input_string[i] != '\0')
	{
		command[i] = input_string[i];
		i++;
	}
	command[i] = '\0';
	return command;

}
int check_command_type(char *command)
{
	int i = 0;
	while(builtins[i] != NULL)
	{
	if(strcmp(builtins[i],command) == 0)
		return BUILTIN;
	i++;
	}
	
	i = 0;

	char ch;
	char line[100];
	int ret;
        int fd = open("external_commands.txt", O_RDONLY);
	if(fd == -1)
	{
		perror("open");
	}
	while((ret = read(fd,&ch,1)) >  0)
	{
		if(ch != '\n')
		{
			line[i++] = ch;
		}
		else
		{
			line[i] = '\0';

			if(strcmp(command,line)==0)
			{
				close(fd);
				return EXTERNAL;
			}
			i = 0;
		}
	}
	 if (i > 0)
   	 {
        	line[i] = '\0';

       		 if (strcmp(command, line) == 0)
        		{
           			 close(fd);
           			 return EXTERNAL;
        		}
    	}
	 close(fd);
	return NO_COMMAND;

}
