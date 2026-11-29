# CampusRoute

**University Pathfinding Lab**

Proyecto académico de Análisis y Diseño de Algoritmos. CampusRoute propone visualizar y comparar rutas en un campus universitario simulado, diferenciando el menor número de conexiones de la menor distancia total.

## Estado del proyecto

**Setup inicial · Pre-alpha**

- [x] Estructura del repositorio y configuración inicial de CMake.
- [x] Contratos comunes para el grafo y los resultados de búsqueda.
- [x] Ventana inicial de Qt Widgets (compilación pendiente de verificar).
- [x] Modelo del campus de 12 vértices y 12 aristas.
- [ ] Dijkstra con Min-Heap (prioridad de la Actividad 10).
- [ ] BFS y DFS.
- [ ] Visualización del grafo, recorridos y rutas.
- [ ] Pruebas de ejecución y evidencias.

No se han implementado todavía los algoritmos ni se han ejecutado pruebas. La interfaz inicial es únicamente un punto de partida.

## Tecnologías

| Tecnología | Función |
| --- | --- |
| C++17 | Motor de algoritmos |
| Qt 6 Widgets | Interfaz de escritorio |
| CMake | Configuración y compilación |
| STL | Vectores, colas, pilas y colas de prioridad |
| Git / GitHub | Control de versiones |

## Comenzar

Requisitos: Qt 6.5 o posterior con Widgets, un compilador C++17 compatible con el kit de Qt, CMake 3.21 o posterior y Git.

```bash
git clone https://github.com/estebandev213/CampusRoute.git
cd CampusRoute
```

En Qt Creator, abrir `CMakeLists.txt`, seleccionar un kit Desktop de Qt 6, configurar y ejecutar.

Desde terminal, con Qt instalado y localizable por CMake:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="<ruta-al-kit-de-Qt>"
cmake --build build --config Debug
```

La ubicación del ejecutable depende del generador de CMake. Con Ninja de configuración única se encontrará habitualmente en `build/`; con Visual Studio, en `build/Debug/`.

## Arquitectura

```text
CampusRoute/
├── src/
│   ├── main.cpp
│   ├── core/          # Contratos del modelo y resultados
│   ├── algorithms/    # BFS, DFS y Dijkstra
│   ├── ui/            # Ventana inicial y futura visualización
│   └── controllers/   # Integración prevista
├── resources/         # Recursos visuales
├── tests/             # Pruebas y resultados esperados
├── docs/              # Especificación y evidencias
└── CMakeLists.txt
```

Los algoritmos no dependerán de Qt. Los archivos de implementación se incorporarán a CMake cuando estén desarrollados.

## Equipo y flujo de trabajo

| Responsable | Rama | Entregable |
| --- | --- | --- |
| Esteban | `feature/dijkstra` | Dijkstra e integración |
| Fer | `feature/graph` | Modelo del grafo y datos del campus |
| Leo | `feature/traversals` | BFS y DFS |

Cada integrante implementa su módulo, añade pruebas y explica sus decisiones. Los cambios se integran mediante pull requests hacia `main`. La protección de rama no está configurada automáticamente.

Consultar [el contrato técnico](docs/architecture.md), [los datos del campus](docs/campus.md) y [los casos de prueba](tests/README.md).

## Actividad 10

La prioridad es contar con Dijkstra completamente funcional, pruebas reales, capturas y documentación del avance. BFS y DFS pueden encontrarse en desarrollo. La interfaz visual complementa el objetivo académico, no sustituye la implementación.

Los datos son simulados: CampusRoute no proporciona navegación real ni utiliza GPS.
