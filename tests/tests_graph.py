import ctypes
import sys
import os


#---------------------------------------------------------------------------------- #
# Загрузка библиотеки
#---------------------------------------------------------------------------------- #

lib_path = os.path.join(os.path.dirname(__file__), "..", "libgraph.so")
lib = ctypes.CDLL(lib_path)


#---------------------------------------------------------------------------------- #
# Типы аргументов для каждой функции
#---------------------------------------------------------------------------------- #

# graph_create: graph_t *graph_create(void)
lib.graph_create.argtypes = []
lib.graph_create.restype = ctypes.c_void_p

# graph_add_vertex: ErrorCode graph_add_vertex(graph_t *grph, int vertex_id, ErrorCode *err)
lib.graph_add_vertex.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(ctypes.c_int)]
lib.graph_add_vertex.restype = ctypes.c_int

# graph_add_edge: ErrorCode graph_add_edge(graph_t *grph, int vertex1, int vertex2, ErrorCode *err)
lib.graph_add_edge.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.POINTER(ctypes.c_int)]
lib.graph_add_edge.restype = ctypes.c_int

# graph_remove_edge: ErrorCode graph_remove_edge(graph_t *grph, int vertex1, int vertex2, ErrorCode *err)
lib.graph_remove_edge.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.POINTER(ctypes.c_int)]
lib.graph_remove_edge.restype = ctypes.c_int

# graph_are_adjacent: ErrorCode graph_are_adjacent(graph_t *grph, int vertex1, int vertex2, int* result, ErrorCode *err
lib.graph_are_adjacent.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.POINTER(ctypes.c_int), ctypes.POINTER(ctypes.c_int)]
lib.graph_are_adjacent.restype = ctypes.c_int

# graph_depth_first: ErrorCode graph_depth_first(graph_t *grph, int start_vertex, int* visited, size_t visited_size, ErrorCode *err)
lib.graph_depth_first.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(ctypes.c_int), ctypes.c_size_t, ctypes.POINTER(ctypes.c_int)]
lib.graph_depth_first.restype = ctypes.c_int

# graph_breadth_first: ErrorCode graph_breadth_first(graph_t *grph, int start_vertex, int* visited, size_t visited_size, ErrorCode *err)
lib.graph_breadth_first.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(ctypes.c_int), ctypes.c_size_t, ctypes.POINTER(ctypes.c_int)]
lib.graph_breadth_first.restype = ctypes.c_int

# graph_free: void graph_free(graph_t **grph)
lib.graph_free.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
lib.graph_free.restype = None


#---------------------------------------------------------------------------------- #
# Коды ошибок 
#---------------------------------------------------------------------------------- #

OK                        = 0    # Нет ошибок
ERR_NULL_POINTER          = 1    # Ошибка пустого указателя
ERR_VERTEX_REPEAT         = 2    # Ошибка существования вершины
ERR_MEMORY                = 3    # Ошибка выделения памяти
ERR_VERTEX_NOT_FOUND      = 4    # Ошибка поиска вершины графа
ERR_SELF_LOOP             = 5    # Ошибка зацикливания вершины
ERR_EDGE_EXISTS           = 6    # Ошибка уже существующего ребра
ERR_EDGE_INVALID_INDEX    = 7    # Ошибка диапазона ребра
ERR_EDGE_NOT_FOUND        = 8    # Ошибка поиска ребра графа


#---------------------------------------------------------------------------------- #
# Функция написания результата тестирования
#---------------------------------------------------------------------------------- #

class TestResult:
    def __init__(self):
        self.passed = 0
        self.failed = 0
    
    def print_result(self, test_name, condition):
        if condition:
            print(f"  [PASSED] {test_name}")
            self.passed += 1
        else:
            print(f"  [FAILED] {test_name}")
            self.failed += 1
    
    def summary(self):
        print(f"\nResults: {self.passed} passed, {self.failed} failed")
        return self.failed == 0


#---------------------------------------------------------------------------------- #
# Главная функция и тесты
#---------------------------------------------------------------------------------- #

def main():

    print("\nRunning Python tests for graph library (ctypes)\n")
    result = TestResult()
    
    # 1 тест - функция создания графа
    grph = ctypes.c_void_p(lib.graph_create())
    result.print_result("graph_create", grph.value is not None)
    
    err = ctypes.c_int(OK)
    
    # 2 тест - функция добавления вершины графа
    lib.graph_add_vertex(grph, 0, ctypes.byref(err))
    lib.graph_add_vertex(grph, 1, ctypes.byref(err))
    lib.graph_add_vertex(grph, 2, ctypes.byref(err))
    result.print_result("graph_add_vertex (3 vertices)", err.value == OK)
        
    # 3 тест - функция добавления соседних вершин (ребер)
    lib.graph_add_edge(grph, 0, 1, ctypes.byref(err))
    lib.graph_add_edge(grph, 1, 2, ctypes.byref(err))
    result.print_result("graph_add_edge", err.value == OK)

    # 4 тест - функция проверки наличия ребра
    adj = ctypes.c_int(0)
    lib.graph_are_adjacent(grph, 0, 1, ctypes.byref(adj), ctypes.byref(err))
    result.print_result("graph_are_adjacent (0-1)", err.value == OK and adj.value == 1)
    
    lib.graph_are_adjacent(grph, 0, 2, ctypes.byref(adj), ctypes.byref(err))
    result.print_result("graph_are_adjacent (0-2)", err.value == OK and adj.value == 0)
    
    # 5 тест - функция обхода графа в глубину
    visited_size = 10
    visited = (ctypes.c_int * visited_size)()
    for vert in range(visited_size):
        visited[vert] = 0
    lib.graph_depth_first(grph, 0, visited, visited_size, ctypes.byref(err))
    
    visited_0 = visited[0] == 1 if len(visited) > 0 else 0
    visited_1 = visited[1] == 1 if len(visited) > 1 else 0
    visited_2 = visited[2] == 1 if len(visited) > 2 else 0
    dfs_ok = (visited_0 and visited_1 and visited_2)
    result.print_result("graph_depth_first", err.value == OK and dfs_ok)
    
    # 6 тест - функция обхода графа в ширину
    for vert in range(visited_size):
        visited[vert] = 0
    lib.graph_breadth_first(grph, 0, visited, visited_size, ctypes.byref(err))
    
    visited_0 = visited[0] == 1 if len(visited) > 0 else 0
    visited_1 = visited[1] == 1 if len(visited) > 1 else 0
    visited_2 = visited[2] == 1 if len(visited) > 2 else 0
    bfs_ok = (visited_0 and visited_1 and visited_2)
    result.print_result("graph_breadth_first", err.value == OK and bfs_ok)
    
    # 7 тест - функция удаления соседних вершин (ребер)
    lib.graph_remove_edge(grph, 1, 2, ctypes.byref(err))
    result.print_result("graph_remove_edge (1-2)", err.value == OK)
    
    # 8 тест - функция уничтожения графа
    grph_ptr = ctypes.c_void_p(grph.value)
    lib.graph_free(ctypes.byref(grph_ptr))
    result.print_result("graph_free", grph_ptr.value is None)
    
    success = result.summary()
    return 0 if success else 1

if __name__ == "__main__":
    sys.exit(main())