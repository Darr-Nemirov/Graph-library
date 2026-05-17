#ifndef GRAPH_H    // Защита от многократного включения (используется в заголовочный файлах)
#define GRAPH_H
#include <stddef.h>


/**
 * @brief Коды ошибок библиотеки
 */
typedef enum {
    OK = 0,                 ///< Успех
    ERR_NULL_POINTER = 1,   ///< Передан NULL-указатель
    ERR_VERTEX_REPEAT = 2,  ///< Вершина уже существует
    ERR_MEMORY = 3          ///< Ошибка выделения памяти
} ErrorCode;


/**
 * @brief Непрозрачный тип графа (структура определена в graph.c)
 */
typedef struct graph graph_t;


/**
 * @brief Создаёт новый пустой граф
 * @return указатель на граф или NULL при ошибке
 */
graph_t* graph_create(void);     // Функция создания графа


/**
 * @brief Добавляет вершину в граф
 * @param grph указатель на граф
 * @param vertex_id идентификатор вершины
 * @param err указатель на код ошибки (может быть NULL)
 * @return код ошибки
 */
ErrorCode graph_add_vertex(graph_t* grph, int vertex_id, ErrorCode *err);


/**
 * @brief Уничтожает граф и освобождает память
 * @param grph указатель на граф
 */
void graph_free(graph_t** grph);


#endif
