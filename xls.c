/*
	Author: Francisco Lopes
	Purpose: To learn c
	Copyright 2026
*/

#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <locale.h>

int main(int argc, char *argv[]){

	setlocale(LC_ALL, "");

	DIR *dir_stream = opendir(".");


	bool show_hidden = false;

	for ( int i = 0; i < argc; i++)
	{
		if (argc > 1 && strcmp(argv[i], "-a") == 0 ) show_hidden = true;
	}

	if (dir_stream == NULL)
	{
		printf("Could not open working directory");
		return 1;
	}

	struct dirent *entry;

	char file_names[256][256];
	int counter = 0;

	while ((entry = readdir(dir_stream)) != NULL )
	{
		if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
		{
			if (show_hidden == false) continue;
		}
		snprintf(file_names[counter], sizeof file_names[counter], "%s", entry->d_name);
		counter++;
	}

	char temp[256];	

	// bubble sort

	for ( int i = 0; i < counter - 1; i++)
	{
		for ( int j = 0; j < counter - i - 1; j++)
		{	
			if( strcoll(file_names[j], file_names[j + 1]) > 0) 
			{
				strcpy(temp, file_names[j]);
				strcpy(file_names[j], file_names[j + 1]);
				strcpy(file_names[j + 1], temp);
			}
		}
	}


	for ( int i = 0; i < counter; i++)
	{
		if (file_names[i][0] == '.') 
		{
			if (show_hidden == false) continue;
		}
		printf("%s  ", file_names[i]);	
	}
	printf("\n");

	closedir(dir_stream);
	return 0;

}

