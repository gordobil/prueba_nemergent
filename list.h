#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

typedef struct {
	int		*num;
	size_t	size;
	size_t	maxSize;
} NumList;

int			initList(NumList *l, size_t maxSize);
int			addNum(NumList *l, int num);
void		delList(NumList *l);
void		printList(NumList *l);
void		sortList(NumList *l);

#endif