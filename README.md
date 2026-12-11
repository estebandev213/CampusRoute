# CampusRoute v1.0

**University Pathfinding Lab** · Universidad La Salle Arequipa

Examen final de Análisis y Diseño de Algoritmos

[![Compilación y pruebas](https://github.com/estebandev213/CampusRoute/actions/workflows/build.yml/badge.svg)](https://github.com/estebandev213/CampusRoute/actions/workflows/build.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C)
![Qt Widgets](https://img.shields.io/badge/Qt_Widgets-6.5%2B-218247)

¿Cuál es la mejor ruta entre dos lugares de un campus? Depende de si se busca pasar por menos conexiones o caminar una distancia menor. CampusRoute compara ambos objetivos en un grafo no dirigido y ponderado. El proyecto permite observar el recorrido de BFS, DFS y Dijkstra en el mismo campus y medir cómo se comportan sobre redes más grandes.

![CampusRoute con la ruta de Dijkstra de A a E y la comparación de los tres algoritmos](docs/screenshots/campus-a-e.jpg)

## Funcionalidades

- Mapa interactivo del campus simulado de 12 vértices y 12 aristas. Selección de origen, destino y algoritmo, comparación de métricas y reproducción, pausa y ajuste de velocidad de las visitas.
- Consola independiente de Qt con ruta, distancia, conexiones y orden de visita.
- Benchmark en C++17 sobre tres cuadrículas reproducibles. Exporta muestras y estadísticas a CSV. La pestaña **Experimentos** abre ese resumen para comparar las nueve combinaciones.
- Pruebas CTest para el modelo, los algoritmos, el generador, la exportación y el arranque de Qt.

## Algoritmos y estructuras de datos

El grafo almacena listas de adyacencia ordenadas por ID. Los tres algoritmos registran predecesores y recorren toda la componente alcanzable. Para A → E, BFS encuentra A → B → E (2 conexiones, 300 m) y Dijkstra encuentra A → C → D → E (3 conexiones, 150 m).

| Algoritmo | Estructura | Resultado | Tiempo en un grafo conexo | Espacio auxiliar |
| --- | --- | --- | --- | --- |
| BFS | Cola FIFO | Mínimo número de conexiones | Θ(V + E) | O(V) |
| DFS | Pila de estados con índice del siguiente vecino | Una ruta según el orden de exploración | Θ(V + E) | O(V) |
| Dijkstra | Cola de prioridad mínima de pares (distancia, ID) | Mínima distancia con pesos no negativos | O((V + E) log V) en grafos simples | O(V + E) |

Dijkstra aplica la estrategia **voraz (Greedy)**. Fija el vértice pendiente de menor distancia tentativa. Con pesos no negativos, una ruta alternativa a través de otros vértices aún pendientes no puede reducir la distancia ya fijada. El menor ID desempata prioridades iguales.

## Arquitectura y tecnologías

| Ubicación | Responsabilidad |
| --- | --- |
| `src/core/` | Grafo, resultado compartido y generador de cuadrículas |
| `src/algorithms/` | BFS, DFS, Dijkstra y utilidades de reconstrucción |
| `src/ui/` y `src/main.cpp` | Aplicación de escritorio en Qt 6 Widgets |
| `src/cli.cpp` y `src/experiments/` | Consola y benchmark que reutilizan el motor C++17 y la STL |
| `tests/` y `.github/workflows/` | CTest y verificación con GitHub Actions |
| `results/`, `scripts/` y `docs/` | Datos medidos, generación opcional de gráficas y documentación |

CMake configura todos los ejecutables. El motor se compila como biblioteca estática y es compartido por la interfaz, la consola, las pruebas y el benchmark.

## Compilación y ejecución

Requisitos: CMake 3.21 o posterior, compilador con C++17 y Git. Los comandos siguientes usan Ninja. Para la aplicación, instala Qt 6.5 o posterior con Widgets y usa el compilador compatible con ese kit.

```bash
git clone https://github.com/estebandev213/CampusRoute.git
cd CampusRoute
```

En Windows con Qt 6.12.1 y MinGW instalados bajo `C:\Qt`, prepara PowerShell con estas rutas. Ajústalas a tu instalación.

```powershell
$env:Path = "C:\Qt\Tools\mingw1510_64\bin;C:\Qt\Tools\Ninja;C:\Qt\6.12.1\mingw_64\bin;$env:Path"
```

### Aplicación de escritorio

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON "-DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64"
cmake --build build --parallel
ctest --test-dir build --output-on-failure
.\build\CampusRoute.exe
```

En Linux sustituye `CMAKE_PREFIX_PATH` por la ruta del kit si CMake no localiza Qt y ejecuta `./build/CampusRoute`. En Qt Creator puedes abrir `CMakeLists.txt` y seleccionar un kit Desktop de Qt 6.

### Motor, consola y pruebas sin Qt

```bash
cmake -S . -B build-core -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAMPUSROUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON
cmake --build build-core --parallel
ctest --test-dir build-core --output-on-failure
./build-core/campusroute_cli bfs A E
./build-core/campusroute_cli dfs A D
./build-core/campusroute_cli dijkstra A L
```

En PowerShell, ejecuta `.\build-core\campusroute_cli.exe dijkstra A E`. El destino aislado `L` permite demostrar la diferencia entre explorar desde el origen y encontrar una ruta.

### Reproducir el benchmark

Usa la compilación sin Qt en modo Release descrita arriba y guarda la réplica en un directorio de compilación.

```powershell
.\build-core\campusroute_benchmark.exe --salida build-core/reproduccion
```

En Linux, usa `./build-core/campusroute_benchmark --salida build-core/reproduccion`. En **Experimentos → Abrir resumen CSV**, selecciona `build-core/reproduccion/benchmark_summary.csv`. La [documentación de resultados](results/README.md) explica los CSV, el modo rápido para CI y la regeneración opcional de gráficas.

## Mediciones en Release

Medianas de 30 ejecuciones por algoritmo y tamaño, en microsegundos. El experimento se ejecutó en Windows con AMD Ryzen 5 5600G y GNU 15.1.0 (MinGW).

| Cuadrícula | Vértices | Aristas | BFS (µs) | DFS (µs) | Dijkstra (µs) |
| --- | ---: | ---: | ---: | ---: | ---: |
| 10 × 10 | 100 | 180 | 2,10 | 3,60 | 3,40 |
| 30 × 30 | 900 | 1 740 | 7,60 | 16,60 | 20,45 |
| 100 × 100 | 10 000 | 19 800 | 151,00 | 331,00 | 1 012,55 |

BFS fue el más rápido en las tres cuadrículas de esta ejecución. Dijkstra obtuvo la menor distancia en las tres. En la mayor recorrió 4 866 m simulados mediante 206 conexiones. BFS obtuvo 198 conexiones con una distancia de 10 137 m.

## Alcance y limitaciones

El mapa y las distancias son simulados. El mapa representa el campus de 12 vértices y las cuadrículas se comparan mediante tablas y gráficas. Las mediciones corresponden a una topología dispersa, una semilla y un equipo. Los tiempos de una consulta en la interfaz corresponden a una ejecución individual.

## Integrantes

- Esteban Daniel Villagarcía Campos
- Fernando Lizarraga Barrios
- Leonardo Cuadros Loaiza

## Documentación

- [Modelo del campus](docs/campus.md) y [contrato técnico](docs/architecture.md)
- [Decisiones de implementación](docs/implementation.md) y [pruebas](tests/README.md)
- [Análisis experimental](docs/analisis-experimental.md) y [resumen para el informe](docs/resumen-tecnico-final.md)
- [Datos, metadatos y gráficas](results/README.md)
- [Capturas de demostración](docs/screenshots/README.md)
