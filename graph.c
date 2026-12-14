#include "DS.h"

/*
  Графыг эхлүүлэх функц.
*/
void gr_init_graph(Graph *g, int n)
{
    int i;
    g->adj = (List *)malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

/*
  Чиглэлгүй графт ирмэг нэмэх функц.
*/
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);

    g->m++;
}

/*
  Гүний хайлтаар холбоост бүрдлүүдийг олох функц.
*/
void gr_connected_components(Graph *g, int *cc)
{
    cc[0] = 0;

    int *visited = calloc(g->n + 1, sizeof(int));
    int *stack = malloc(sizeof(int) * (g->n + 1));

    if (visited == NULL || stack == NULL) {
        free(visited);
        free(stack);
        return;
    }

    for (int i = 1; i <= g->n; i++) {

        if (visited[i])
            continue;

        int top = 0;
        int count = 0;

        stack[top++] = i;
        visited[i] = 1;

        while (top > 0) {
            int v = stack[--top];
            count++;

            Elm *p = g->adj[v].head;

            while (p != NULL) {
                int u = p->x;

                if (!visited[u]) {
                    visited[u] = 1;
                    stack[top++] = u;
                }

                p = p->next;
            }
        }

        cc[++cc[0]] = count;
    }

    free(visited);
    free(stack);
}