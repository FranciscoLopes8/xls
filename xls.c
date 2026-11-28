/*
	Author: Francisco Lopes
	Purpose: To learn c
	Copyright 2026
*/

#include <stdio.h>
#include <dirent.h>
#include <string.h>

int main(int agrc, char **argv){

	DIR *dir_stream = opendir(".");

	if (dir_stream == NULL)
	{
		printf("Could not open working directory");
		return 0;
	}

	struct dirent *entry;

	while ((entry = readdir(dir_stream)) != NULL )
	{
		if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) 
		{	
			continue;
		}
			printf("%s ", entry -> d_name);
	}
	
	closedir(dir_stream);
	return 0;

}

