
#ifndef THREAD_H
#define THREAD_H

#include <pthread.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include "list.h"

typedef struct {
	NumList			list;
	pthread_mutex_t	mutex;
} ThreadList;

typedef struct {
	ThreadList		*positives;
	ThreadList		*negatives;
	size_t			numsPerThread;
} ThreadData;

void	*threadExec(void *threadPointer);

#endif