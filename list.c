
#include "list.h"

int			initList(NumList *l, size_t maxSize){
	if (maxSize <= 0)
		return (-1);

	l->maxSize = maxSize;
	l->num = malloc(maxSize * sizeof(int));
	l->size = 0;

	if (!l->num)
		return (-2);
	return (0);
}

int			addNum(NumList *l, int num){
	if (l->size >= l->maxSize)
		return (-1);

	l->num[l->size] = num;
	l->size++;

	return (0);
}

void		delList(NumList *l){
	free(l->num);
	l->num = NULL;
	l->size = 0;
	l->maxSize = 0;
}

void		printList(NumList *l){
	for (int i = 0; i < l->size; i++){
		printf("[%d] -> %d\n", i, l->num[i]);
	}
	printf("\n");
}

static int	compareNums(const void *a, const void *b){
	int	aN = *(const int *)a;
	int	bN = *(const int *)b;

	if (aN > bN)
		return (1);
	if (aN < bN)
		return (-1);

	return (0);
}

void		sortList(NumList *l){
	qsort(l->num, l->size, sizeof(int), compareNums);
}