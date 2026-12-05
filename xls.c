/*
	Author: Francisco Lopes
	Purpose: To learn c
	Copyright 2026
*/

#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdint.h>
#include <locale.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

#define HAS(mode, bit) (((mode) & (bit)) != 0)

bool show_hidden = false;
bool show_long = false;

long long total;

void long_format(char file_names[][256], int counter, struct stat *info);

int main(int argc, char *argv[]){

	setlocale(LC_ALL, "");

	DIR *dir_stream = opendir(".");


	if (dir_stream == NULL)
	{
		printf("Could not open working directory");
		return 1;
	}
	
	struct dirent *entry;
	struct stat info;
	
	char file_names[256][256];
	int counter = 0;
	char temp[256];

	while ((entry = readdir(dir_stream)) != NULL )
	{
		snprintf(file_names[counter], sizeof file_names[counter], "%s", entry->d_name);
		if (lstat(file_names[counter], &info) == -1) continue;
		total += info.st_blocks;
		counter++;
	}

	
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
	
	for ( int i = 0; i < argc; i++)
	{
		if (argc > 1 && strcmp(argv[i], "-a") == 0 ) show_hidden = true; 
		if (argc > 1 && strcmp(argv[i], "-l") == 0 ) 
		{
			show_long = true;
			long_format(file_names, counter, &info);
		}
		if (argc > 1 && (strcmp(argv[i], "-la") == 0 || strcmp(argv[i], "-al") == 0) )
		{
			show_hidden = true; 
			show_long = true;
			long_format(file_names, counter, &info);
		}
	}

	if (show_long == false)
	{
		for ( int i = 0; i < counter; i++)
		{
			if (file_names[i][0] == '.') 
			{
				if (show_hidden == false) continue;
			}
			printf("%s  ", file_names[i]);	
		}
		printf("\n");
	}

	closedir(dir_stream);
	return 0;

}

void long_format(char file_names[][256], int counter, struct stat *info)
{
	char file[256][256];

	printf("total %lld ", (total + 1) / 2); //total block size
	printf("\n");

	for ( int i = 0; i < counter; i++)
	{
		char perms[10] = "";
		
		snprintf(file[i], sizeof(file[i]), "%s", file_names[i]);
		
		if (file[i][0] == '.') 
		{
			if (show_hidden == false) continue;
		}
		
		if (lstat(file[i], info) == -1) return;

		if (S_ISREG(info->st_mode)) strcat(perms, "-");
		if (S_ISDIR(info->st_mode)) strcat(perms, "d");
		if (S_ISLNK(info->st_mode)) strcat(perms, "l");
	
		// owner
		perms[1] = HAS(info->st_mode, S_IRUSR) ? 'r' : '-';
		perms[2] = HAS(info->st_mode, S_IWUSR) ? 'w' : '-';
		perms[3] = HAS(info->st_mode, S_IXUSR) ? 'x' : '-';

		// group
		perms[4] = HAS(info->st_mode, S_IRGRP) ? 'r' : '-';
		perms[5] = HAS(info->st_mode, S_IWGRP) ? 'w' : '-';
		perms[6] = HAS(info->st_mode, S_IXGRP) ? 'x' : '-';

		// everybody
		perms[7] = HAS(info->st_mode, S_IROTH) ? 'r' : '-';
		perms[8] = HAS(info->st_mode, S_IWOTH) ? 'w' : '-';
		perms[9] = HAS(info->st_mode, S_IXOTH) ? 'x' : '-';

		struct passwd *pwd;
		struct group *grp;

		pwd = getpwuid(info->st_uid);
		grp = getgrgid(info->st_gid);
	
		struct tm *time = localtime(&info->st_mtime);
		
		char month[4];

		switch(time->tm_mon) {
			case 0:
				snprintf(month, sizeof month, "%s", "Jan");
				break;
			
			case 1:
				snprintf(month, sizeof month, "%s", "Feb");
				break;

			case 2:
				snprintf(month, sizeof month, "%s", "Mar");
				break;

			case 3:
				snprintf(month, sizeof month, "%s", "Apr");
				break;

			case 4:
				snprintf(month, sizeof month, "%s", "May");
				break;

			case 5:
				snprintf(month, sizeof month, "%s", "jun");
				break;

			case 6:
				snprintf(month, sizeof month, "%s", "Jul");
				break;

			case 7:
				snprintf(month, sizeof month, "%s", "Aug");
				break;

			case 8:
				snprintf(month, sizeof month, "%s", "Set");
				break;

			case 9:
				snprintf(month, sizeof month, "%s", "Oct");
				break;

			case 10:
				snprintf(month, sizeof month, "%s", "Nov");
				break;

			case 11:
				snprintf(month, sizeof month, "%s", "Dec");
				break;
		}

		printf("%s  ", perms);
		printf("%2lu ", (unsigned long)info->st_nlink);
		printf("%s ", pwd->pw_name);
		printf("%s ", grp->gr_name);
		printf("%5d ", (intmax_t) info->st_size);
		printf("%s ", month);
		printf("%2d ", time->tm_mday);
		printf("%02d:%02d ", time->tm_hour, time->tm_min);
		printf("%s" , file[i]);
		printf("\n");
	}

	return;
}
