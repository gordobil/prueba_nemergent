
#include "thread.h"

int		randomInt(void){
	return (int)((unsigned int)rand() << 16 | (unsigned int)rand());
}

void	*threadExec(void *threadPointer){
	ThreadData	*thread = (ThreadData *)threadPointer;

	for (int i = 0; i < thread->numsPerThread; i++){
		int	n = randomInt();
		if (n > 0){
			if (pthread_mutex_lock(&thread->positives->mutex) != 0)
				break ;
			if (addNum(&thread->positives->list, n) != 0)
				break ;
			if (pthread_mutex_unlock(&thread->positives->mutex) != 0)
				break ;
		}
		else if (n < 0){
			if (pthread_mutex_lock(&thread->negatives->mutex) != 0)
				break ;
			if (addNum(&thread->negatives->list, n) != 0)
				break ;
			if (pthread_mutex_unlock(&thread->negatives->mutex) != 0)
				break ;
		}
		else
			continue ;
	}

	return (NULL);
}