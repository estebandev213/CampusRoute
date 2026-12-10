# Resumen técnico para el informe final

## Problema, alcance y objetivos

CampusRoute modela doce lugares de un campus simulado con doce conexiones bidireccionales. Las aristas tienen pesos en metros y el almacén L está aislado. El proyecto busca distinguir qué significa una ruta conveniente, comparar soluciones para una consulta idéntica y relacionar el comportamiento experimental con el análisis de los algoritmos. El mapa interactivo apoya la demostración y las cuadrículas permiten estudiar el crecimiento del tiempo.

## Algoritmos y estructuras

| Algoritmo | Estructuras y criterio | Justificación |
| --- | --- | --- |
| BFS | Cola FIFO, vector de descubrimientos y predecesores | Al procesar por niveles, la primera llegada tiene el mínimo número de conexiones. |
| DFS | Pila de pares (vértice, próximo vecino), descubrimientos y predecesores | Explora ramas en profundidad y encuentra un camino en la componente de origen según el orden de vecinos. |
| Dijkstra | Min-Heap de pares (distancia, ID), distancias tentativas, vértices fijados y predecesores | La elección voraz de menor distancia es segura con pesos no negativos. La prioridad ordena los empates por ID. |

El modelo es una lista de adyacencia por vértice. Conserva ambos sentidos y orden por ID. Las implementaciones registran el recorrido completo de la componente de origen y reconstruyen el camino con el árbol de predecesores.

## Fragmentos de la implementación

BFS descubre a cada vecino una vez y lo deja al final de la cola. El peso guardado se usa para informar la distancia real de la ruta hallada por conexiones. [BFS.cpp](../src/algorithms/BFS.cpp)

```cpp
            // Guardamos el camino al descubrir un vecino.
            descubierto[vecino] = true;
            predecesor[vecino] = actual;
            pesoAnterior[vecino] = arista.weight;
            cola.push(arista.to); // Encolamos el vecino.
```

DFS incrementa el índice antes de descender. Al terminar una rama, la pila conserva dónde reanudar cada nivel. [DFS.cpp](../src/algorithms/DFS.cpp)

```cpp
        if (estado.second >= vecinos.size()) {
            pila.pop_back(); // Retrocedemos cuando no quedan vecinos.
            continue;
        }

        const Edge& arista = vecinos[estado.second++]; // Vecinos en orden ascendente de ID.
```

Dijkstra actualiza distancia y predecesor solo ante una mejora estricta. La nueva entrada compite con otras distancias tentativas en la cola de prioridad. [Dijkstra.cpp](../src/algorithms/Dijkstra.cpp)

```cpp
            // Relajamos la arista si encontramos una distancia menor.
            const Distancia nuevoCosto = costo + arista.weight;
            if (nuevoCosto < distancia[vecino]) {
                distancia[vecino] = nuevoCosto;
                predecesor[vecino] = actual;
                cola.emplace(nuevoCosto, vecino);
            }
```

## Metodología y resultados

El generador produce redes conexas de 100, 900 y 10 000 vértices. Se reutilizó cada red para los tres algoritmos con origen y destino en esquinas opuestas, pesos de 1 a 100 y semilla `20261209`. Se midió cada invocación con `steady_clock` en Release, después de tres calentamientos, rotando el orden y dejando fuera generación, renderizado y escritura. Se registraron 30 repeticiones por combinación.

| Vértices | Mediana BFS / DFS / Dijkstra (µs) | Distancia BFS / DFS / Dijkstra (m) | Conexiones BFS / DFS / Dijkstra |
| ---: | --- | --- | --- |
| 100 | 2,00 / 3,60 / 3,40 | 770 / 4 615 / 444 | 18 / 90 / 18 |
| 900 | 8,00 / 24,25 / 22,70 | 2 586 / 43 813 / 1 605 | 58 / 870 / 60 |
| 10 000 | 153,45 / 339,30 / 1 005,30 | 10 137 / 499 700 / 4 866 | 198 / 9 900 / 206 |

El benchmark valida extremos, adyacencias, suma de pesos, mínimo Manhattan de BFS y distancia de Dijkstra frente a las otras rutas. Las 270 muestras conservaron los conteos esperados de visitas y adyacencias para cada cuadrícula. [Datos y entorno](../results/README.md)

## Complejidades, interpretación y límites

El mejor caso global de BFS y DFS es Θ(V) con origen aislado, porque los vectores se inicializan para todo el grafo. En grafos conexos ambos hacen Θ(V + E) y usan O(V) de memoria auxiliar. Dijkstra también tiene un mejor caso Θ(V) para un origen aislado. Su cota de peor caso es O((V + E) log V) en grafos simples y su espacio auxiliar es O(V + E) por las entradas pendientes del heap. El costo de reconstrucción es lineal en la longitud del camino devuelto.

La mediana de BFS fue la menor en las tres cuadrículas. El costo del heap ganó peso relativo en la cuadrícula de 10 000 vértices, donde Dijkstra tardó una mediana de 1 005,30 µs. A cambio, encontró una ruta aproximadamente un 52 % más corta en distancia que BFS, con ocho conexiones adicionales. DFS resultó apropiado para demostrar la exploración en profundidad y el efecto del orden de vecinos en el camino elegido. Los tiempos corresponden a una semilla, una consulta por tamaño, grafos dispersos de grado máximo cuatro y un solo equipo. La comparación con la teoría y la variabilidad de las muestras se desarrollan en el [análisis experimental](analisis-experimental.md).

## Verificación para la presentación

| Criterio | Evidencia del repositorio |
| --- | --- |
| Planteamiento y diseño | Problema, modelo, estrategia voraz y estructuras descritos en el README y el contrato técnico. |
| Implementación y funcionamiento | Compilación Release con y sin Qt, CTest, comandos de consola y tres algoritmos integrados. |
| Análisis y experimentación | 270 muestras, nueve resúmenes, cuatro gráficas y análisis de complejidad de estas implementaciones. |
| Documentación y demostración | Instrucciones de compilación y réplica, capturas auténticas y casos A → E y A → L. |

El equipo debe revisar las conclusiones y ensayar la explicación de la estrategia voraz, el contraejemplo de A → E y la diferencia entre aristas y adyacencias antes de entregar el informe y el video.

## Referencias técnicas

- E. W. Dijkstra (1959). *A note on two problems in connexion with graphs*. Numerische Mathematik, 1, 269–271. [Publicación original](https://doi.org/10.1007/BF01386390)
- cppreference. Estructura de prioridad, reloj monotónico y motor pseudoaleatorio de la STL. [std::priority_queue](https://en.cppreference.com/cpp/container/priority_queue) · [std::chrono::steady_clock](https://en.cppreference.com/cpp/chrono/steady_clock) · [std::mersenne_twister_engine](https://en.cppreference.com/cpp/numeric/random/mersenne_twister_engine)
- Qt. Componentes de escritorio de Qt Widgets. [Documentación de Qt Widgets](https://doc.qt.io/qt-6/qtwidgets-index.html)
- Kitware. Ejecución de pruebas desde CMake. [Manual de CTest](https://cmake.org/cmake/help/latest/manual/ctest.1.html)
