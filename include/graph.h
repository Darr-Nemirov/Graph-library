#ifndef GRAPH_H    // Защита от многократного включения (используется в заголовочный файлах)
#define GRAPH_H
#include <stddef.h>

typedef struct graph graph_t;    // Пользователь будет видеть только тип

graph_t* graph_create(void);     // Функция создания графа

void graph_free(graph_t* gh);    // Функция уничтожения графа

#endif
