# Decisiones de implementación

## BFS y DFS

BFS marca al descubrir y encola para respetar el orden de los niveles desde el origen. DFS mantiene una pila de pares (vértice, índice del siguiente vecino). Cuando agota los vecinos de un vértice, retira su estado y retoma el último índice guardado en el anterior. Los descubrimientos registran predecesor y peso para reconstruir la ruta al terminar. Se comprueba el rango de cada suma antes de acumular el peso. El dato de distancia puede llegar hasta `INT_MAX`, incluso para rutas que incluyen aristas de peso cero.

## Dijkstra

`std::priority_queue` con `std::greater` extrae el par (distancia, ID) mínimo. El algoritmo conserva la mejor distancia tentativa de cada vértice en `long long`. Una mejora registra un nuevo predecesor y una nueva entrada en la cola. Se descartan entradas obsoletas al extraerlas. Solo se cuentan visitas a vértices fijados. La ruta se construye siguiendo predecesores y se comprueba que la distancia quepa en `RouteResult`.

El desempate por ID se aplica entre los candidatos ya en la cola de prioridad. Una ruta alternativa del mismo costo conserva el primer predecesor. CTest cubre pesos cero, empates, entradas obsoletas, destinos aislados, igualdad de extremos e IDs fuera de rango.

## Mapa y experimentos

La ventana de Qt calcula las rutas con los tres algoritmos ante la misma consulta y actualiza el mapa al elegir el algoritmo. La animación reproduce el orden de visita registrado. El mapa incluye nombres y pesos simulados, un marcador de origen y destino y colores para distinguir exploración y ruta.

Las cuadrículas del benchmark comparten el modelo del campus. Los pesos se generan con el motor estándar `std::mt19937` y un rechazo de las últimas salidas que no completan un múltiplo de 100, para que el reparto por módulo sea uniforme y no dependa de cómo implemente la biblioteca una distribución. La [pestaña Experimentos](screenshots/experimentos.jpg) carga los datos del CSV resumido. El experimento se ejecuta desde la consola y su cálculo queda fuera de la interfaz. El [análisis experimental](analisis-experimental.md) detalla las complejidades y los resultados.
