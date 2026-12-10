# Resultados del benchmark

La ejecución completa contiene 270 muestras y nueve combinaciones de algoritmo y tamaño. Se registró en Release con semilla `20261209`.

| Archivo | Contenido |
| --- | --- |
| [benchmark_raw.csv](benchmark_raw.csv) | Algoritmo, V, E, semilla, IDs de origen y destino, repetición, posición de ejecución (1 a 3), tiempo en µs, alcanzabilidad (1/0), distancia simulada en m, conexiones, visitas y adyacencias. |
| [benchmark_summary.csv](benchmark_summary.csv) | Mínimo, máximo, promedio, mediana y desviación estándar poblacional por combinación, junto a las métricas de su ruta. |
| [benchmark_environment.txt](benchmark_environment.txt) | Fecha UTC, commit evaluado, estado de las fuentes al compilar, equipo, compilador, configuración y repeticiones. |
| [charts/](charts/) | Cuatro PNG derivados del resumen. Las gráficas de barras usan una escala vertical por tamaño. |

Los dos CSV usan comas como separador y punto decimal. El [análisis experimental](../docs/analisis-experimental.md) explica la metodología, las verificaciones y las diferencias observadas.

## Reproducción

Desde la raíz del repositorio, con Ninja y un compilador C++17 en el `PATH`:

```bash
cmake -S . -B build-core -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAMPUSROUTE_BUILD_GUI=OFF
cmake --build build-core --target campusroute_benchmark --parallel
./build-core/campusroute_benchmark --salida build-core/reproduccion
```

En PowerShell, usa `.\build-core\campusroute_benchmark.exe --salida build-core/reproduccion`. Con un generador multiconfiguración, compila con `--config Release` y ejecuta el binario del subdirectorio `Release`. Cuando se compila desde una copia sin Git, se registra que no se pudo identificar el commit. La exportación completa requiere Release y sin `--salida` escribe en `results/`.

La opción `--rapido` verifica el motor y la exportación con dos repeticiones por algoritmo y la cuadrícula 10 × 10. Es el modo que CTest ejecuta en GitHub Actions. Su salida predeterminada es `results-smoke/`.

Las gráficas se pueden regenerar con Python y Matplotlib. El benchmark y sus pruebas funcionan con C++17 y CMake.

```bash
python -m pip install matplotlib
python scripts/graficar_benchmark.py --resumen build-core/reproduccion/benchmark_summary.csv --salida build-core/reproduccion/charts
```
