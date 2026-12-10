# Análisis experimental de CampusRoute

## Metodología

El ejecutable `campusroute_benchmark` invoca directamente los mismos BFS, DFS y Dijkstra de la interfaz y de la consola. Los tres reciben un mismo grafo por tamaño, con origen en el ID 0 y destino en el último ID, ubicados en esquinas opuestas. El generador conecta vecinos ortogonales con pesos enteros de 1 a 100 m simulados. Recorre las celdas por filas, asigna primero el peso de la arista a la derecha y después el de la arista hacia abajo. Usa `std::mt19937` con semilla `20261209` para cada tamaño.

| Cuadrícula | Vértices (V) | Aristas (E) | Entradas de adyacencia (2E) | Mínimo de conexiones |
| --- | ---: | ---: | ---: | ---: |
| 10 × 10 | 100 | 180 | 360 | 18 |
| 30 × 30 | 900 | 1 740 | 3 480 | 58 |
| 100 × 100 | 10 000 | 19 800 | 39 600 | 198 |

Cada combinación tuvo 3 calentamientos y 30 repeticiones medidas (270 muestras y 27 calentamientos en total). Las seis permutaciones de ejecución se repiten cinco veces por tamaño. Cada algoritmo aparece diez veces en cada posición. El intervalo de `std::chrono::steady_clock` empieza antes de invocar el algoritmo y termina cuando devuelve `RouteResult`. Incluye validación de IDs, inicialización, recorrido, instrumentación interna y reconstrucción. Se generan los grafos de antemano para cada lote y se validan las rutas, resumen tiempos y escriben archivos fuera de los intervalos medidos. La mediana describe el tiempo típico de cada combinación y la desviación estándar usa el divisor `n = 30`.

El experimento se ejecutó el **9 de diciembre de 2026 a las 20:28, UTC−5** (10 de diciembre a las 01:28 UTC). Se usó Windows 11 Pro, compilación 26300, AMD Ryzen 5 5600G y GNU 15.1.0 de MinGW en Release. El [registro generado](../results/benchmark_environment.txt) identifica el commit completo y el estado limpio de las fuentes al compilar.

## Mediciones y rutas

| V | Algoritmo | Mín. (µs) | Máx. (µs) | Media (µs) | Mediana (µs) | Desv. (µs) | Distancia (m) | Conexiones |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 100 | BFS | 1,90 | 4,60 | 2,29 | 2,10 | 0,55 | 770 | 18 |
| 100 | DFS | 3,20 | 6,00 | 3,85 | 3,60 | 0,68 | 4 615 | 90 |
| 100 | Dijkstra | 3,10 | 11,00 | 4,03 | 3,40 | 1,60 | 444 | 18 |
| 900 | BFS | 7,40 | 11,00 | 7,89 | 7,60 | 0,87 | 2 586 | 58 |
| 900 | DFS | 15,80 | 30,60 | 20,99 | 16,60 | 5,49 | 43 813 | 870 |
| 900 | Dijkstra | 20,00 | 37,60 | 22,79 | 20,45 | 3,94 | 1 605 | 60 |
| 10 000 | BFS | 128,20 | 227,70 | 154,12 | 151,00 | 21,48 | 10 137 | 198 |
| 10 000 | DFS | 288,60 | 410,50 | 341,06 | 331,00 | 32,23 | 499 700 | 9 900 |
| 10 000 | Dijkstra | 968,30 | 1 100,40 | 1 016,88 | 1 012,55 | 30,34 | 4 866 | 206 |

Los resultados completos están en los [datos individuales](../results/benchmark_raw.csv) y el [resumen](../results/benchmark_summary.csv). Las gráficas usan los CSV como fuente.

- [Tiempo mediano por algoritmo y tamaño](../results/charts/tiempo-mediano.png)
- [Crecimiento con ejes logarítmicos](../results/charts/crecimiento.png)
- [Distancias acumuladas](../results/charts/distancias.png)
- [Número de conexiones](../results/charts/conexiones.png)

### Comprobaciones

Para cada calentamiento se comprobó que la ruta comienza y termina en los extremos esperados, que todas sus conexiones existen y que la suma de sus pesos coincide con la distancia informada. Se verificaron explícitamente la cota de Manhattan para BFS y que la distancia de Dijkstra fuera menor o igual que la de ambas rutas validadas. Cada muestra medida coincidió con la ruta y las métricas de la primera ejecución de calentamiento de su algoritmo y tamaño. Además, CTest contrasta las 144 consultas de Dijkstra del campus con Floyd–Warshall como oráculo independiente del grafo de 12 vértices.

Las cuadrículas son conexas. Cada algoritmo visita los V vértices y examina las 2E entradas, una por lista y dirección por arista. En la cuadrícula mayor son 10 000 visitas y 39 600 adyacencias por ejecución, incluso cuando cambia el orden de visita o el camino. En Dijkstra las extracciones obsoletas no cuentan como visitas y se descartan antes de examinar adyacencias.

## Complejidad de las implementaciones

Sea `V` el número total de vértices. Sean `Vr` los vértices de la componente del origen, `Er` sus aristas, `P` la longitud de la ruta reconstruida en vértices y `H` el máximo de entradas pendientes del Min-Heap.

| Algoritmo | Costo de esta implementación | Mejor caso respecto al tamaño total | Peor caso | Espacio auxiliar |
| --- | --- | --- | --- | --- |
| BFS | Θ(V + Vr + Er + P), equivalente a Θ(V + Er) | Θ(V) con origen aislado | Θ(V + E) | O(V) |
| DFS | Θ(V + Vr + Er + P), equivalente a Θ(V + Er) | Θ(V) con origen aislado | Θ(V + E) | O(V) |
| Dijkstra | O(V + Vr + Er + P + (Er + 1) log(H + 1)) | Θ(V) con origen aislado o camino desde un extremo | O((V + E) log V) para grafos simples con V ≥ 2 | O(V + E) |

BFS encola cada vértice una vez al descubrirlo. La cola FIFO procesa niveles por número de aristas. DFS guarda el índice del próximo vecino en cada estado y retoma la exploración en ese índice al retroceder. Ambos examinan cada entrada de la componente una vez y reconstruyen en O(P). En un grafo conexo, con V y E fijados, ambos recorren Θ(V + E) para cualquier destino.

Dijkstra añade operaciones de inserción y extracción de la cola de prioridad. Una relajación que mejora la distancia agrega una entrada. Las entradas anteriores pueden permanecer en la cola hasta la extracción, por lo que `H` puede estar acotado por O(E + 1). Las aristas de un grafo simple son O(V²), así que log(E + 1) es O(log V) para V ≥ 2. Con un camino y origen en un extremo, la cola contiene a lo sumo un candidato a la vez y cada operación cuesta tiempo constante. En todos los algoritmos, inicializar vectores de tamaño V cuesta Θ(V). Un destino igual al origen conserva el recorrido completo y produce una ruta de un vértice.

## Comportamiento observado

De 100 a 10 000 vértices, `V + E` creció 106,43 veces. La mediana creció 71,90 veces para BFS, 91,94 para DFS y 297,81 para Dijkstra. El primer salto (100 → 900) multiplicó los tiempos por 3,62, 4,61 y 6,01 respectivamente. El segundo (900 → 10 000) los multiplicó por 19,87, 19,94 y 49,51. El aumento más fuerte de Dijkstra en la cuadrícula mayor es compatible con el trabajo del heap. Las tres observaciones no permiten estimar un exponente ni medir por separado las operaciones de cada estructura.

BFS fue la opción más rápida por mediana en esta ejecución y logró las conexiones mínimas de Manhattan. En las cuadrículas de 900 y 10 000 vértices, Dijkstra aceptó dos y ocho conexiones adicionales, respectivamente, para recorrer menos metros. DFS siguió los IDs de vecinos en profundidad y produjo recorridos con rutas extensas. La misma cantidad de adyacencias examinadas puede resultar en costos distintos por gestión de cola, pila o heap, asignaciones de memoria y longitud de la ruta reconstruida. En 100 vértices, Dijkstra obtuvo una mediana de 3,40 µs y DFS de 3,60 µs. Los promedios quedaron en 4,03 µs y 3,85 µs, respectivamente, con un máximo de 11,00 µs para Dijkstra.

### Cuándo utilizar cada algoritmo

- **BFS** para minimizar conexiones o cuando todas tienen igual costo positivo.
- **DFS** para explorar en profundidad, obtener una ruta válida o verificar conectividad. El camino devuelto depende del orden de vecinos y puede recorrer gran parte de la componente.
- **Dijkstra** cuando la suma de pesos no negativos determina el objetivo. Paga el trabajo de mantener la prioridad por distancia para garantizar ese criterio.

### Limitaciones

Las cuadrículas son dispersas con grado máximo cuatro. En grafos densos aumentan las adyacencias que se inspeccionan y las oportunidades de relajar distancias. Un grafo con componentes pequeñas reduce la exploración desde un origen dado, aunque los vectores auxiliares siguen dimensionados por V. Cambiar los pesos puede variar la ruta y las mejoras de distancia de Dijkstra. Las rutas de BFS y DFS siguen los IDs y la conectividad.

Se utilizó una semilla, una consulta por tamaño y un entorno de ejecución. Se midió tiempo de pared en un equipo de uso general, sujeto a planificación del sistema, caché, frecuencia del procesador, asignaciones y optimización del compilador. Estas condiciones influyen particularmente en las muestras de pocos microsegundos. Las verificaciones de CI comprueban funcionamiento y formato de salida. Las mediciones publicadas proceden de una sola ejecución de Release.

Los datos muestran que la elección de algoritmo depende del objetivo de la ruta. El ahorro de conexiones de BFS y la reducción de distancia de Dijkstra son resultados distintos que pueden demostrarse tanto con el campus como con las cuadrículas.
