
#ifndef THREAD_H
#define THREAD_H

#include <pthread.h>
#include <stddef.h>
#include "list.h"

typedef struct {
	NumList			negatives;
	NumList			positives;
	pthread_mutex_t	mutex;
	size_t			numsPerThread;
	int				error;
} SharedData;

#endif