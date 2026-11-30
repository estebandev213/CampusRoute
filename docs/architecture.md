# Contrato técnico

## Modelo

Los identificadores internos de los vértices van de 0 a 11 (A = 0, B = 1, …, L = 11). Los nombres se consultan mediante Graph::name. El grafo es no dirigido, simple y ponderado. Cada arista debe aparecer en ambas listas de adyacencia. No se admiten pesos negativos, identificadores inválidos, lazos ni aristas duplicadas. Las listas de vecinos se mantienen en orden ascendente por ID.

Graph::contains permite validar los identificadores. Las operaciones del grafo que reciben datos inválidos deben rechazarlos explícitamente. El módulo Graph implementa Graph.cpp y makeCampusGraph a partir de docs/campus.md.

### Implementación del modelo

Graph guarda los nombres de los lugares por ID y una lista de adyacencia por vértice. Al insertar una arista, busca la posición de cada vecino por ID e inserta la conexión en ambas listas, conservando el orden ascendente sin volver a ordenar la lista completa después de cada inserción. La inserción reserva espacio en las dos listas antes de modificarlas para evitar dejar una conexión a medias si falla una reserva.

Los IDs fuera de rango producen std::out_of_range. Los lazos, pesos negativos y conexiones duplicadas producen std::invalid_argument. makeCampusGraph carga los nombres y las distancias de campus.md; el vértice L se mantiene aislado.

## Algoritmos

Las tres funciones reciben un grafo constante, origen y destino, y devuelven RouteResult. El controlador valida los parámetros antes de invocarlas; las funciones deben rechazar IDs fuera del rango válido. Se procesa toda la componente alcanzable desde el origen, incluso si se encuentra antes el destino.

- BFS: cola FIFO, marca al descubrir, minimiza conexiones.
- DFS: pila de estados (vértice, índice del siguiente vecino), marca al descubrir, no garantiza una ruta óptima.
- Dijkstra: estrategia voraz, cola de prioridad mínima, descarta entradas desactualizadas y relaja aristas. En empates de distancia, usar el menor ID primero. Conservar el primer predecesor si la distancia no mejora.

BFS y DFS visitan vecinos en orden alfabético. Dijkstra registra solamente los vértices cuya distancia queda fijada. Todos reconstruyen el camino desde los predecesores y lo invierten.

## Resultados

- reachable: indica si existe camino al destino.
- path: secuencia origen → destino; vacía si no existe camino.
- visitOrder: orden completo de procesamiento (DFS: descubrimiento; BFS: extracción de cola; Dijkstra: fijación).
- totalDistance: suma de los pesos de la ruta, en metros.
- connections: número de aristas en la ruta (path.size() - 1 si es alcanzable).
- visitedVertices: tamaño de visitOrder.
- examinedEdges: cantidad de entradas de adyacencia examinadas (una arista no dirigida puede contarse dos veces).
- executionTimeUs: tiempo del algoritmo sin renderizado, entrada/salida ni espera de interfaz. Medido con std::chrono::steady_clock, incluyendo la reconstrucción de la ruta.

Si el destino no es alcanzable, la interfaz mostrará la ausencia de ruta y no presentará distancia ni conexiones como resultados válidos. Si origen = destino, path contiene un único vértice, distancia y conexiones valen cero.

## Integración

No incluir dependencias Qt en core ni algorithms. La biblioteca campusroute_core compila Graph.cpp y los tres algoritmos. La opción CAMPUSROUTE_BUILD_GUI=OFF permite ejecutar CTest y la consola sin Qt. Las pruebas utilizan el mismo motor que la interfaz, sin duplicar algoritmos.
