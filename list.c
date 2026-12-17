
#include "list.h"

int			initList(NumList *l){
	if (!l)
		return (-1);

	l->size = 0;
	l->listHead = malloc(sizeof(List));
	if (!l->listHead)
		return (-2);
	
	l->listHead->num = 0;
	l->listHead->next = NULL;
	l->listHead->prev = NULL;

	return (0);
}

int			addNum(NumList *l, int num){
	if (!l || !l->listHead)
		return (-1);

	List	*n = l->listHead->next;
	List	*prev = l->listHead;
	while (n != NULL && n->num < num){
		prev = n;
		n = n->next;
	}

	List	*newNum = malloc(sizeof(List));
	if (!newNum)
		return (-2);

	newNum->num = num;
	newNum->next = n;
	newNum->prev = prev;
	prev->next = newNum;
	if (n != NULL)
		n->prev = newNum;

	l->size++;
	return (0);
}

int			delList(NumList *l){
	if (!l || !l->listHead)
		return (-1);

	List	*n = l->listHead;
	while (n != NULL){
		List	*next = n->next;
		free(n);
		n = next;
	}

	l->listHead = NULL;
	l->size = 0;

	return (0);
}

int			printList(NumList *l){
	if (!l || !l->listHead)
		return (-1);

	List	*n = l->listHead->next;
	int		i = 0;
	while (n != NULL){
		printf("[%d]\t=\t%d\n", i, n->num);
		i++;
		n = n->next;
	}
	printf("\n");

	return (0);
}
