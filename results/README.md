<!-- Generado por campusroute_benchmark -->
# Resultados del benchmark

Experimento completo en Release con **270 muestras** y **9 combinaciones** de algoritmo y tamaño. Se usaron 30 repeticiones medidas y 3 calentamientos por combinación. Semilla: `20261209`.

| Archivo | Contenido |
| --- | --- |
| [benchmark_raw.csv](benchmark_raw.csv) | Algoritmo, vértices, aristas, semilla, origen, destino, repetición, posición de ejecución, tiempo, alcanzabilidad, distancia, conexiones, visitas y adyacencias. |
| [benchmark_summary.csv](benchmark_summary.csv) | Tiempo mínimo, máximo, promedio, mediana y desviación estándar poblacional por combinación, junto a las métricas de su ruta. |
| [benchmark_environment.txt](benchmark_environment.txt) | Fecha UTC, commit evaluado, estado de las fuentes, equipo, compilador, configuración y repeticiones. |

Los CSV usan coma como separador y punto decimal. Los tiempos están en microsegundos y las distancias en metros simulados. En las muestras, `posicion` va de 1 a 3 y `alcanzable` vale 1 para una ruta encontrada y 0 para un destino inalcanzable. Cada arista no dirigida aporta dos entradas de adyacencia.

## Reproducción

Desde la raíz del repositorio, con Ninja y un compilador C++17 en el `PATH`:

```bash
cmake -S . -B build-core -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAMPUSROUTE_BUILD_GUI=OFF
cmake --build build-core --target campusroute_benchmark --parallel
./build-core/campusroute_benchmark --salida build-core/reproduccion
```

En PowerShell usa `.\build-core\campusroute_benchmark.exe --salida build-core/reproduccion`. Con un generador multiconfiguración, compila con `--config Release` y usa el ejecutable del subdirectorio `Release`. Si Git no está disponible al compilar, el entorno registra que el commit no se identificó.

El experimento completo requiere Release y escribe por defecto en `results/`. CTest usa `--rapido`, que comprueba la cuadrícula 10 × 10 con dos repeticiones por algoritmo y escribe por defecto en `results-smoke/`.

## Gráficas

Para generar los cuatro PNG a partir del resumen completo, ejecuta estos comandos opcionales después de reproducir el experimento:

```bash
python -m pip install matplotlib
python scripts/graficar_benchmark.py --resumen build-core/reproduccion/benchmark_summary.csv --salida build-core/reproduccion/charts
```

Las figuras publicadas del proyecto se encuentran en `results/charts/`. Las gráficas de barras tienen una escala vertical por tamaño. La gráfica de crecimiento usa dos ejes logarítmicos.
