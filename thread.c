
#include "thread.h"

int		randomInt(void){
	return (int)((unsigned int)rand() << 16 | (unsigned int)rand());
}

void	*threadExec(void *threadPointer){
	ThreadData	*thread = (ThreadData *)threadPointer;

	for (int i = 0; i < thread->numsPerThread; i++){
		int	n = randomInt();
		if (n >= 0){
			pthread_mutex_lock(&thread->positives->mutex);
			addNum(&thread->positives->list, n);
			pthread_mutex_unlock(&thread->positives->mutex);
		}
		else{
			pthread_mutex_lock(&thread->negatives->mutex);
			addNum(&thread->negatives->list, n);
			pthread_mutex_unlock(&thread->negatives->mutex);
		}
	}

	return (NULL);
}