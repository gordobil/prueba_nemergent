
#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

typedef struct s_list List;
struct s_list {
	int		num;
	List	*next;
	List	*prev;
};

typedef struct {
	List	*listHead;
	size_t	size;
} NumList;

int			initList(NumList *l);
int			addNum(NumList *l, int num);
int			delList(NumList *l);
int			printList(NumList *l);

#endif
