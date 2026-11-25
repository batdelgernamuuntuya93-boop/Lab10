#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, Student x)
{
	Elm *newElm = (Elm *)malloc(sizeof(Elm));
	Elm *cur;

	if (newElm == NULL)
		return;

	newElm->stu = x;
	newElm->next = NULL;

	if (p->head == NULL)
		p->head = newElm;
	else
	{
		cur = p->head;
		while (cur->next != NULL)
			cur = cur->next;
		cur->next = newElm;
	}

	p->size++;
}

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, Student x)
{
	Elm *newElm = (Elm *)malloc(sizeof(Elm));

	if (newElm == NULL)
		return;

	newElm->stu = x;
	newElm->next = p->head;
	p->head = newElm;
	p->size++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, Student x, int pos)
{
	Elm *newElm;
	Elm *cur;
	Elm *prev;
	int i;

	if (pos <= 0)
	{
		l_push_front(p, x);
		return;
	}

	if (pos >= p->size)
	{
		l_push_back(p, x);
		return;
	}

	newElm = (Elm *)malloc(sizeof(Elm));
	if (newElm == NULL)
		return;

	newElm->stu = x;
	cur = p->head;
	prev = NULL;

	for (i = 0; i < pos && cur != NULL; i++)
	{
		prev = cur;
		cur = cur->next;
	}

	newElm->next = cur;
	prev->next = newElm;
	p->size++;
}

/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
	Elm *temp;

	if (p->head == NULL)
		return;

	temp = p->head;
	p->head = p->head->next;
	free(temp);
	p->size--;
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
	Elm *cur;
	Elm *prev;

	if (p->head == NULL)
		return;

	if (p->head->next == NULL)
	{
		free(p->head);
		p->head = NULL;
		p->size--;
		return;
	}

	cur = p->head;
	prev = NULL;

	while (cur->next != NULL)
	{
		prev = cur;
		cur = cur->next;
	}

	prev->next = NULL;
	free(cur);
	p->size--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
	Elm *cur;
	Elm *prev;
	int i;

	if (p->head == NULL || pos < 0 || pos >= p->size)
		return;

	if (pos == 0)
	{
		l_pop_front(p);
		return;
	}

	cur = p->head;
	prev = NULL;

	for (i = 0; i < pos; i++)
	{
		prev = cur;
		cur = cur->next;
	}

	prev->next = cur->next;
	free(cur);
	p->size--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
	Elm *cur = p->head;

	while (cur != NULL)
	{
		/* DS.h-д Student бүтцийн field-үүдийн дагуу өөрчилж болно */
		printf("%s\n", cur->stu.id);
		cur = cur->next;
	}
}

/*
  p-ийн зааж буй List-с id-тай оюутныг хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, const char id[])
{
	Elm *cur = p->head;

	while (cur != NULL)
	{
		if (strcmp(cur->stu.id, id) == 0)
			return cur;
		cur = cur->next;
	}

	return NULL;
}
