#include "DS.h"

void ht_insert(HashTable *p_hash, const Student x)
{
        int h = ht_hash(x.id);
        Elm *p_elm = l_search(&p_hash->h[h], x.id);
        if (p_elm == NULL) {
                l_push_back(&p_hash->h[h], x);
                p_hash->len++;
        }
}
int ht_hash(const char s[])
{
        unsigned long hash = 0;

        while (*s != '\0') {
                hash = hash * 31 + (unsigned char)(*s);
                s++;
        }

        return (int)(hash % HASH_TABLE_SIZE);
}
void ht_init(HashTable *p_hash)
{
    int i;
    p_hash->h = (List *)malloc(sizeof(List) * HASH_TABLE_SIZE);

    if (p_hash->h == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    p_hash->len = 0;

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        p_hash->h[i].head = NULL;
        p_hash->h[i].tail = NULL;
        p_hash->h[i].len = 0;
    }
}
Student *ht_search(HashTable *p_hash, const char id[])
{
        int h = ht_hash(id);
        Elm *p_elm = l_search(&p_hash->h[h], id);

        if (p_elm == NULL)
                return NULL;

        return &p_elm->x;
}
void ht_update(HashTable *p_hash, const Student x)
{
        Student *p = ht_search(p_hash, x.id);

        if (p != NULL) {
                strcpy(p->ner, x.ner);
                strcpy(p->ovog, x.ovog);
        } else {
                ht_insert(p_hash, x);
        }
}
void ht_del(HashTable *p_hash, const char id[])
{
        int h = ht_hash(id);
        List *list = &p_hash->h[h];
        Elm *cur = list->head;
        int pos = 0;

        while (cur != NULL) {
                if (strcmp(cur->x.id, id) == 0) {
                        l_erase(list, pos);
                        p_hash->len--;
                        return;
                }
                cur = cur->next;
                pos++;
        }
}
void ht_release(HashTable *p_hash)
{
        int i;
        for (i = 0; i < HASH_TABLE_SIZE; i++) {
                while (p_hash->h[i].head != NULL)
                        l_pop_front(&p_hash->h[i]);
        }
        free(p_hash->h);
        p_hash->h = NULL;
        p_hash->len = 0;
}
void student_print(FILE *fout, const Student *p)
{
        if (p == NULL)
                fprintf(fout, "xooson\n");
        else
                fprintf(fout, "%s %s %s\n", p->ovog, p->ner, p->id);
}
