# Pruebas previstas

Valores esperados derivados del grafo de la Actividad 9. Aún no se han ejecutado pruebas del programa C++.

| Entrada | BFS | DFS | Dijkstra |
| --- | --- | --- | --- |
| A → D | A-C-D, 100 m | A-B-E-D, 350 m | A-C-D, 100 m |
| A → L | Inalcanzable | Inalcanzable | Inalcanzable |
| A → E | A-B-E, 300 m | A-B-E, 300 m | A-C-D-E, 150 m |
| A → A | A, 0 m | A, 0 m | A, 0 m |
| A → Z | Entrada inválida | Entrada inválida | Entrada inválida |

Con vecinos en orden alfabético y recorrido completo desde A:

- BFS: A, B, C, E, D, G, F, H, J, I, K.
- DFS: A, B, E, D, C, G, H, I, J, F, K.

Agregar las pruebas automatizadas cuando existan las implementaciones. Comprobar también pesos y conexiones, predecesores, orden de visita, destino aislado e IDs inválidos.

Para la Actividad 10, registrar entradas, resultados esperados, resultados obtenidos y capturas reales de al menos dos ejecuciones.
