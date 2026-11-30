# Primer avance funcional

## Dijkstra

El motor utiliza una cola de prioridad mínima de pares (distancia, ID). Inicializa las distancias a infinito, fija el origen en cero y extrae el vértice pendiente de menor distancia. Descarta entradas desactualizadas, fija cada vértice una sola vez y relaja las aristas con pesos no negativos. En caso de empate, el menor ID tiene prioridad. La ruta se reconstruye a partir de predecesores.

Se procesa toda la componente alcanzable para comparar los recorridos. La complejidad temporal es O((V+E) log V) para grafos simples; el espacio auxiliar es O(V+E) por las posibles entradas desactualizadas del heap. Se usa long long internamente y se rechazan las distancias que excedan el rango de RouteResult.

## Interfaz

La ventana Qt emplea el mismo motor que la consola y las pruebas. Calcula los tres algoritmos con las mismas entradas y compara rutas, distancias, conexiones y vértices/adyacencias examinados. La animación reproduce el orden de visita registrado, no las operaciones internas de las estructuras de datos. El mapa es esquemático.

## Verificación

La suite de Dijkstra compara las 144 combinaciones del campus con un oráculo independiente de Floyd-Warshall y comprueba casos adicionales de empates, entradas desactualizadas, pesos cero, aislamiento e IDs inválidos. Los resultados de ejecución y las capturas deben obtenerse del código compilado; no se incluyen resultados simulados.

## Pendientes

Validar la compilación gráfica en el kit local de Qt, registrar capturas reales y resultados para Actividad 10, incorporar la visualización de operaciones de las estructuras de datos y permitir cierres temporales de caminos. El tipo int del contrato compartido limita las distancias de BFS y DFS a grafos pequeños; para grafos arbitrariamente grandes se necesitará ampliar el contrato y revisar la suma de pesos.
