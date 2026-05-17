#ifndef GRAPH_H    // Защита от многократного включения (используется в заголовочный файлах)
#define GRAPH_H
#include <stddef.h>

/**
 * @brief Непрозрачный тип графа (структура определена в graph.c)
 */
typedef struct graph graph_t;

/**
 * @brief Создаёт новый пустой граф
 * @return указатель на граф или NULL при ошибке
 */
graph_t* graph_create(void);     // Функция создания графа

void graph_free(graph_t* gh);    // Функция уничтожения графа

#endif
