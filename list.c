#include "DS.h"

/* Жагсаалтын төгсгөлд элемент нэмэх */
void l_push_back(List *p, int x)
{
    Elm *new_elm = malloc(sizeof(Elm));
    if (new_elm == NULL)
        return;

    new_elm->x = x;
    new_elm->next = NULL;

    if (p->head == NULL) {
        p->head = new_elm;
        p->tail = new_elm;
    } else {
        p->tail->next = new_elm;
        p->tail = new_elm;
    }

    p->len++;
}

/* Жагсаалтын эхэнд элемент нэмэх */
void l_push_front(List *p, int x)
{
    Elm *new_elm = malloc(sizeof(Elm));
    if (new_elm == NULL)
        return;

    new_elm->x = x;
    new_elm->next = p->head;

    p->head = new_elm;

    if (p->tail == NULL)
        p->tail = new_elm;

    p->len++;
}

/* pos байрлалд элемент оруулах */
void l_insert(List *p, int x, int pos)
{
    if (pos <= 0) {
        l_push_front(p, x);
        return;
    }

    if (pos >= p->len) {
        l_push_back(p, x);
        return;
    }

    Elm *current = p->head;

    for (int i = 0; i < pos - 1; i++)
        current = current->next;

    Elm *new_elm = malloc(sizeof(Elm));
    if (new_elm == NULL)
        return;

    new_elm->x = x;
    new_elm->next = current->next;
    current->next = new_elm;

    p->len++;
}

/* Эхний элементийг устгах */
void l_pop_front(List *p)
{
    if (p->head == NULL)
        return;

    Elm *temp = p->head;
    p->head = p->head->next;

    free(temp);
    p->len--;

    if (p->head == NULL)
        p->tail = NULL;
}

/* Сүүлийн элементийг устгах */
void l_pop_back(List *p)
{
    if (p->head == NULL)
        return;

    if (p->head == p->tail) {
        free(p->head);
        p->head = NULL;
        p->tail = NULL;
        p->len = 0;
        return;
    }

    Elm *current = p->head;

    while (current->next != p->tail)
        current = current->next;

    free(p->tail);
    p->tail = current;
    p->tail->next = NULL;

    p->len--;
}

/* pos байрлалын элементийг устгах */
void l_erase(List *p, int pos)
{
    if (pos < 0 || pos >= p->len)
        return;

    if (pos == 0) {
        l_pop_front(p);
        return;
    }

    Elm *current = p->head;

    for (int i = 0; i < pos - 1; i++)
        current = current->next;

    Elm *temp = current->next;
    current->next = temp->next;

    if (temp == p->tail)
        p->tail = current;

    free(temp);
    p->len--;
}

/* Жагсаалтыг хэвлэх */
void l_print(List *p)
{
    Elm *current = p->head;

    while (current != NULL) {
        printf("%d\n", current->x);
        current = current->next;
    }
}

/* x утгыг хайх */
Elm *l_search(List *p, int x)
{
    Elm *current = p->head;

    while (current != NULL) {
        if (current->x == x)
            return current;

        current = current->next;
    }

    return NULL;
}