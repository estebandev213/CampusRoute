# CampusRoute

**University Pathfinding Lab**

Proyecto académico de Análisis y Diseño de Algoritmos. CampusRoute propone visualizar y comparar rutas en un campus universitario simulado, diferenciando el menor número de conexiones de la menor distancia total.

## Estado del proyecto

**v0.2 · Primer avance funcional (validación pendiente)**

- [x] Estructura del repositorio y configuración inicial de CMake.
- [x] Contratos comunes para el grafo y los resultados de búsqueda.
- [x] Interfaz Qt Widgets con mapa interactivo, comparación y reproducción de visitas (compilación gráfica pendiente de verificar).
- [x] Modelo del campus de 12 vértices y 12 aristas.
- [x] Dijkstra con Min-Heap.
- [x] BFS y DFS.
- [x] Visualización del grafo, recorridos y rutas.
- [ ] Pruebas de ejecución y evidencias.

Los tres algoritmos están implementados. Se incluye una suite CTest; consultar los resultados reales de compilación antes de afirmar que las pruebas pasan.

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

## Pruebas y consola sin Qt

```bash
cmake -S . -B build-core -DCAMPUSROUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON
cmake --build build-core --config Debug
ctest --test-dir build-core -C Debug --output-on-failure
```

Ejemplo con Ninja o Makefiles (en Visual Studio el ejecutable se encuentra en Debug/):

```bash
./build-core/campusroute_cli dijkstra A E
./build-core/campusroute_cli dijkstra A L
./build-core/campusroute_cli bfs A D
./build-core/campusroute_cli dfs A D
```

En Windows usar `campusroute_cli.exe` y la ruta del ejecutable correspondiente. Las salidas muestran la ruta, distancia, conexiones, orden de visita y métricas reales. La interfaz Qt compara los tres algoritmos, permite elegir nodos y reproducir el orden de visita.

## Arquitectura

```text
CampusRoute/
├── src/
│   ├── main.cpp
│   ├── core/          # Contratos del modelo y resultados
│   ├── algorithms/    # BFS, DFS y Dijkstra
│   ├── ui/            # Ventana y visualización interactiva
│   └── controllers/   # Integración prevista
├── resources/         # Recursos visuales
├── tests/             # Pruebas y resultados esperados
├── docs/              # Especificación y evidencias
└── CMakeLists.txt
```

El motor no depende de Qt y se compila como biblioteca estática. La consola, la interfaz y las pruebas reutilizan el mismo código.

## Equipo y flujo de trabajo

| Responsable | Rama | Entregable |
| --- | --- | --- |
| Esteban | `feature/dijkstra` | Dijkstra e integración |
| Fer | `feature/graph` | Modelo del grafo y datos del campus |
| Leo | `feature/traversals` | BFS y DFS |

Cada integrante implementa su módulo, añade pruebas y explica sus decisiones. Los cambios se integran mediante pull requests hacia `main`. La protección de rama no está configurada automáticamente.

Consultar [el contrato técnico](docs/architecture.md), [los datos del campus](docs/campus.md) y [los casos de prueba](tests/README.md). Consultar además [las decisiones de implementación](docs/implementation.md).

## Actividad 10

La prioridad es contar con Dijkstra completamente funcional, pruebas reales, capturas y documentación del avance. BFS y DFS también están implementados. La interfaz visual complementa el objetivo académico, no sustituye la implementación.

Los datos son simulados: CampusRoute no proporciona navegación real ni utiliza GPS.
