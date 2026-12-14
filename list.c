#include "DS.h"

void l_push_back(List *p, Student x)
{
	Elm *newElm = malloc(sizeof(Elm));
	if (newElm == NULL)
		return;

	newElm->x = x;
	newElm->next = NULL;

	if (p->tail == NULL)
		p->head = newElm;
	else
		p->tail->next = newElm;

	p->tail = newElm;
	p->len++;
}
void l_push_front(List *p, Student x)
{
	Elm *newElm = malloc(sizeof(Elm));
	if (newElm == NULL)
		return;

	newElm->x = x;
	newElm->next = p->head;
	p->head = newElm;
	if (p->tail == NULL)
		p->tail = newElm;
	p->len++;
}
void l_insert(List *p, Student x, int pos)
{
	Elm *newElm;
	Elm *cur;
	int i;

	if (pos <= 0)
	{
		l_push_front(p, x);
		return;
	}

	if (pos >= p->len)
	{
		l_push_back(p, x);
		return;
	}

	newElm = (Elm *)malloc(sizeof(Elm));
	if (newElm == NULL)
		return;

	newElm->x = x;
	cur = p->head;
	for (i = 0; i < pos - 1; i++)
	{
		cur = cur->next;
	}

	newElm->next = cur->next;
	cur->next = newElm;
	p->len++;
}
void l_pop_front(List *p)
{
	Elm *temp;

	if (p->head == NULL)
		return;

	temp = p->head;
	p->head = p->head->next;
	if (p->head == NULL)
		p->tail = NULL;
	free(temp);
	p->len--;
}
void l_pop_back(List *p)
{
	Elm *cur;

	if (p->head == NULL)
		return;

	if (p->head == p->tail)
	{
		free(p->head);
		p->head = NULL;
		p->tail = NULL;
		p->len--;
		return;
	}

	cur = p->head;
	while (cur->next != p->tail)
		cur = cur->next;

	free(p->tail);
	p->tail = cur;
	p->tail->next = NULL;
	p->len--;
}
void l_erase(List *p, int pos)
{
	Elm *cur;
	int i;

	if (p->head == NULL || pos < 0 || pos >= p->len)
		return;

	if (pos == 0)
	{
		l_pop_front(p);
		return;
	}

	cur = p->head;
	for (i = 0; i < pos - 1; i++)
		cur = cur->next;

	Elm *removed = cur->next;
	cur->next = removed->next;
	if (removed == p->tail)
		p->tail = cur;
	free(removed);
	p->len--;
}
void l_print(List *p)
{
	Elm *cur = p->head;

	while (cur != NULL)
	{
		printf("%s\n", cur->x.id);
		cur = cur->next;
	}
}
Elm *l_search(List *p, const char id[])
{
	Elm *cur = p->head;

	while (cur != NULL)
	{
		if (strcmp(cur->x.id, id) == 0)
			return cur;
		cur = cur->next;
	}

	return NULL;
}
