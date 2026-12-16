
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <stdint.h>
#include <stddef.h>
#include "thread.h"
#include "list.h"

int	toInt(char *str, size_t *num){
	if (str[0] == '\0')
		return (-1);
	int	len = strlen(str);
	for (int i = 0; i < len; i++){
		if (!isdigit(str[i]))
			return (-1);
	}
	*num = (size_t)atoi(str);
	if (*num < 1)
		return (-1);
	return (0);
}

int	error(int error){
	switch (error){
		case 1:
			fprintf(stderr, "Error: invalid number of arguments.\nExp: ./lists THREAD_NUM NUMS_PER_THREAD\n");
			break ;
		case 2:
			fprintf(stderr, "Error: invalid arguments.\nExp: ./lists THREAD_NUM NUMS_PER_THREAD\n");
			break ;
		case 3:
			fprintf(stderr, "Error: too many threads.\n");
			break ;
		case 4:
			fprintf(stderr, "Error: too many numbers.\n");
			break ;
		case 5:
			fprintf(stderr, "Error: too much memory requested.\n");
			break ;
		case 6:
			fprintf(stderr, "Error: error initializing list.\n");
			break ;
		case 7:
			fprintf(stderr, "Error: error initializing mutex.\n");
			break ;
		case 8:
			fprintf(stderr, "Error: error allocating thread memory.\n");
			break ;
		default:
			fprintf(stderr, "Error.\n");
	}
	return (-1);
}

int	main(int argc, char **argv){
	if (argc != 3)
		return (error(1));

	size_t		threadNum = 0;
	size_t		numsPerThread = 0;
	pthread_t	*threads;
	SharedData	data;

	if (toInt(argv[1], &threadNum) < 0 || toInt(argv[2], &numsPerThread))
		return (error(2));
	
	size_t		totalNums = threadNum * numsPerThread;

	if (threadNum > SIZE_MAX / sizeof(pthread_t) || threadNum > SIZE_MAX / sizeof(SharedData))
		return (error(3));
	if (numsPerThread > SIZE_MAX / threadNum)
		return (error(4));
	if (totalNums > SIZE_MAX / sizeof(int))
		return (error(5));

	data.numsPerThread = numsPerThread;
	data.error = 0;

	if (initList(&data.positives, totalNums) != 0)
		return (error(6));
	if (initList(&data.negatives, totalNums) != 0)
		return (delList(&data.positives), error(6));
	if (pthread_mutex_init(&data.mutex, NULL) != 0)
		return (delList(&data.positives), delList(&data.negatives), error(7));

	threads = malloc(threadNum * sizeof(pthread_t));
	if (!threads)
		return (delList(&data.positives), delList(&data.negatives), error(8));






	return (0);
}