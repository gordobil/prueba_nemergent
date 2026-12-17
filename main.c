
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <stdint.h>
#include <stddef.h>
#include <time.h>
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
			fprintf(stderr, "Error: error creating threads.\n");
			break ;
		case 9:
			fprintf(stderr, "Error: error joining threads.\n");
			break ;
		case 10:
			fprintf(stderr, "Error: error allocating memory.\n");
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

	if (toInt(argv[1], &threadNum) < 0 || toInt(argv[2], &numsPerThread))
		return (error(2));

	if (threadNum > SIZE_MAX / sizeof(pthread_t))
		return (error(3));
	if (numsPerThread > SIZE_MAX / threadNum)
		return (error(4));

	size_t		totalNums = threadNum * numsPerThread;

	if (totalNums > SIZE_MAX / sizeof(int))
		return (error(5));

	ThreadList	positives;
	ThreadList	negatives;

	if (initList(&positives.list) != 0)
		return (error(6));
	if (initList(&negatives.list) != 0)
		return (delList(&positives.list), error(6));
	if (pthread_mutex_init(&positives.mutex, NULL) != 0)
		return (delList(&positives.list), delList(&negatives.list), error(7));
	if (pthread_mutex_init(&negatives.mutex, NULL) != 0)
		return (pthread_mutex_destroy(&positives.mutex), delList(&positives.list), delList(&negatives.list), error(7));

	pthread_t	*threads = malloc(threadNum * sizeof(pthread_t));
	if (!threads)
		return (pthread_mutex_destroy(&positives.mutex), pthread_mutex_destroy(&negatives.mutex),
				delList(&positives.list), delList(&negatives.list), error(10));
	ThreadData	*threadData = malloc(threadNum * sizeof(ThreadData));
	if (!threadData)
		return (pthread_mutex_destroy(&positives.mutex), pthread_mutex_destroy(&negatives.mutex),
				delList(&positives.list), delList(&negatives.list), free(threads), error(10));

	srand(time(NULL));

	for (int i = 0; i < threadNum; i++){
		threadData[i].positives = &positives;
		threadData[i].negatives = &negatives;
		threadData[i].numsPerThread = numsPerThread;
		if (pthread_create(&threads[i], NULL, threadExec, &threadData[i]) != 0)
			return (delList(&positives.list), delList(&negatives.list), free(threads), free(threadData),
					pthread_mutex_destroy(&positives.mutex), pthread_mutex_destroy(&negatives.mutex), error(8));
	}

	for (int i = 0; i < threadNum; i++){
		if (pthread_join(threads[i], NULL) != 0)
			return (delList(&positives.list), delList(&negatives.list), free(threads), free(threadData),
					pthread_mutex_destroy(&positives.mutex), pthread_mutex_destroy(&negatives.mutex), error(9));
	}

	printList(&positives.list);
	printList(&negatives.list);
	delList(&positives.list);
	delList(&negatives.list);
	pthread_mutex_destroy(&positives.mutex);
	pthread_mutex_destroy(&negatives.mutex);
	free(threads);
	free(threadData);

	return (0);
}