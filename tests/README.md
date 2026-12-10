# Pruebas de CampusRoute

| Suite CTest | Cobertura |
| --- | --- |
| `campusroute_graph_tests` | Datos originales, adyacencias ordenadas, simetría, duplicados, lazos, aislamiento y validación de pesos e IDs. |
| `campusroute_traversal_tests` | BFS y DFS, árboles de predecesores observados a través de las rutas, órdenes de visita, empates de recorrido, entradas inválidas y métricas. |
| `campusroute_dijkstra_tests` | 144 pares del campus contrastados con Floyd–Warshall, empates, pesos cero, entradas obsoletas, rutas, aislamiento y métricas. |
| `campusroute_generador_tests` | Cuadrículas de 100, 900 y 10 000 vértices, además de formatos rectangulares y unitarios. Comprueba topología, pesos, simetría, semilla, conectividad y dimensiones inválidas. |
| `campusroute_rangos_tests` | Distancias dentro y fuera del rango de `RouteResult` para los tres algoritmos. |
| `campusroute_benchmark_export` | Benchmark reducido, encabezados, orden, métricas, metadatos y cantidades de filas. |
| `campusroute_gui_smoke` | Arranque y cierre automático de Qt con la plataforma `offscreen`. Se incluye al compilar con Qt. |

Ejecuta `ctest --test-dir build-core --output-on-failure` o `ctest --test-dir build --output-on-failure` después de compilar. En Windows 11 con GNU 15.1.0, se validaron **6/6** pruebas sin Qt y **7/7** con Qt 6.12.1 en Release. GitHub Actions ejecuta las suites del motor y escritorio, además de la consola.

## Consultas de demostración

| Consulta | BFS | DFS | Dijkstra |
| --- | --- | --- | --- |
| A → D | A–C–D, 100 m | A–B–E–D, 350 m | A–C–D, 100 m |
| A → E | A–B–E, 300 m | A–B–E, 300 m | A–C–D–E, 150 m |
| A → L | Inalcanzable | Inalcanzable | Inalcanzable |
| A → A | A, 0 m | A, 0 m | A, 0 m |
| A → Z | Entrada inválida | Entrada inválida | Entrada inválida |

Desde A se visitan 11 vértices y se examinan 24 entradas de adyacencia, incluso si el destino no es alcanzable. Desde L solo se visita L y no se examinan adyacencias.
