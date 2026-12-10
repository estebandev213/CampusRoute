# Contrato técnico

## Modelo

`Graph` representa un grafo simple, no dirigido y ponderado. Cada vértice tiene un `VertexId` entero desde 0 hasta `size() - 1`, un nombre y una lista de vecinos ordenada por ID. En el [campus](campus.md) los doce identificadores se muestran como letras A–L. El generador de cuadrículas usa IDs consecutivos por filas.

`Graph::contains` valida identificadores. Los métodos con IDs fuera de rango lanzan `std::out_of_range`. Se permiten pesos enteros no negativos. Los lazos, pesos negativos y aristas repetidas se rechazan con `std::invalid_argument`. Se admiten hasta `INT_MAX` vértices y se lanza `std::length_error` si se supera ese límite.

Al insertar una conexión, el grafo localiza las posiciones en las dos listas. Reserva espacio en ambas antes de insertar para mantener la simetría si falla una reserva. Cada arista está representada en dos listas de adyacencia.

## Algoritmos

Las funciones reciben un `Graph` constante, origen y destino. Validan ambos extremos y devuelven `RouteResult`. Recorren toda la componente alcanzable desde el origen para registrar las mismas métricas de cobertura. BFS y DFS examinan vecinos en orden ascendente de ID. En Dijkstra se usa el menor ID para desempatar entradas de igual distancia. En una relajación de igual costo se conserva el primer predecesor. Para desempates y ejemplos, consulta las [decisiones de implementación](implementation.md).

## Resultados

| Campo | Contrato |
| --- | --- |
| `reachable` | Indica si el destino es alcanzable. |
| `path` | Lista de IDs de origen a destino. Si no hay ruta, la lista está vacía. |
| `visitOrder` | Orden de procesamiento completo. BFS registra extracciones de la cola, DFS registra descubrimientos y Dijkstra registra vértices fijados. |
| `totalDistance` | Suma de los pesos de la ruta en metros si es alcanzable. Se lanza `std::overflow_error` si excede `INT_MAX`. |
| `connections` | Cantidad de aristas de la ruta más corta según el criterio del algoritmo, o de la ruta válida devuelta por DFS. |
| `visitedVertices` | Cantidad de vértices en `visitOrder`. |
| `examinedEdges` | Cantidad de entradas de adyacencia examinadas. El contador usa `std::size_t`. |
| `executionTimeUs` | Cronómetro interno de microsegundos con `std::chrono::steady_clock`. Incluye el recorrido y la reconstrucción y se activa después de validar IDs. |

Si origen y destino coinciden, `path` contiene ese vértice y tanto la distancia como las conexiones son cero. Si el destino es inalcanzable, `totalDistance` y `connections` conservan el valor cero por defecto y la interfaz los presenta como no disponibles.

## Integración

`campusroute_core` compila el modelo, el generador y los tres algoritmos sin Qt. La aplicación de escritorio, la consola, las pruebas y el benchmark consumen esta biblioteca. `CAMPUSROUTE_BUILD_GUI=OFF` permite configurar y probar el motor sin Qt. El cronómetro externo del benchmark mide la llamada completa. Su método y formatos están descritos en los [resultados](../results/README.md).
