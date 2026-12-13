#include<stdio.h>
#include"main.h"
int status = 0;
char prompt[25] = "minishell$: ";
int main()
{
//	int status = 0;
//	char prompt[25] = "minishell$: ";
        char input_string[25];
	system("clear");
	scan_input(prompt,input_string);
}
