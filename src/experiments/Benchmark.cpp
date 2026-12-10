#include "experiments/Benchmark.h"

#include "algorithms/BFS.h"
#include "algorithms/DFS.h"
#include "algorithms/Dijkstra.h"
#include "core/GeneradorGrafos.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <locale>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__linux__) || defined(__APPLE__)
#include <sys/utsname.h>
#if defined(__APPLE__)
#include <sys/sysctl.h>
#endif
#endif

namespace campusroute {
namespace {

constexpr std::uint32_t semilla = 20261209;
constexpr std::string_view marcaGuia = "<!-- Generado por campusroute_benchmark -->";
constexpr int calentamientos = 3;
constexpr std::array<int, 3> lados{10, 30, 100};
constexpr std::array<std::string_view, 3> nombres{"BFS", "DFS", "Dijkstra"};
constexpr std::array algoritmos{bfs, dfs, dijkstra};
constexpr std::array<std::array<int, 3>, 6> ordenes{{
    {0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}, {1, 0, 2}, {0, 2, 1},
}};

struct Muestra {
    double tiempoUs;
    RouteResult ruta;
};

struct Estadisticas {
    double minimo;
    double maximo;
    double promedio;
    double mediana;
    double desviacion;
};

Muestra medir(int algoritmo, const Graph& grafo, VertexId destino)
{
    using Reloj = std::chrono::steady_clock;
    const auto inicio = Reloj::now();
    auto ruta = algoritmos[algoritmo](grafo, 0, destino);
    const auto fin = Reloj::now();
    const auto tiempo = std::chrono::duration<double, std::micro>(fin - inicio);
    return {tiempo.count(), std::move(ruta)};
}

void verificarRuta(const Graph& grafo, VertexId destino, std::size_t aristas,
                   const RouteResult& ruta)
{
    if (!ruta.reachable || ruta.path.empty() || ruta.path.front() != 0
        || ruta.path.back() != destino
        || ruta.path.size() - 1 != static_cast<std::size_t>(ruta.connections)) {
        throw std::runtime_error("Ruta experimental con extremos o conexiones incorrectos");
    }

    long long distancia = 0;
    for (std::size_t paso = 1; paso < ruta.path.size(); ++paso) {
        const auto& vecinos = grafo.neighbors(ruta.path[paso - 1]);
        const VertexId siguiente = ruta.path[paso];
        const auto arista = std::find_if(vecinos.begin(), vecinos.end(),
            [siguiente](const Edge& candidata) { return candidata.to == siguiente; });
        if (arista == vecinos.end()) {
            throw std::runtime_error("La ruta experimental contiene una conexión inexistente");
        }
        distancia += arista->weight;
    }
    if (distancia != ruta.totalDistance) {
        throw std::runtime_error("La distancia experimental difiere de la suma de pesos");
    }

    if (ruta.visitOrder.size() != grafo.size()
        || ruta.visitedVertices != static_cast<int>(grafo.size())
        || ruta.examinedEdges != 2 * aristas) {
        throw std::runtime_error("Los contadores experimentales no cubren la cuadrícula");
    }
    std::vector<bool> visitado(grafo.size(), false);
    for (VertexId vertice : ruta.visitOrder) {
        if (!grafo.contains(vertice) || visitado[vertice]) {
            throw std::runtime_error("El orden de visita contiene un ID inválido o repetido");
        }
        visitado[vertice] = true;
    }
}

bool coincide(const RouteResult& ruta, const RouteResult& referencia)
{
    return ruta.reachable == referencia.reachable
        && ruta.totalDistance == referencia.totalDistance
        && ruta.connections == referencia.connections
        && ruta.visitedVertices == referencia.visitedVertices
        && ruta.examinedEdges == referencia.examinedEdges
        && ruta.path == referencia.path && ruta.visitOrder == referencia.visitOrder;
}

Estadisticas resumir(std::vector<double>& tiempos)
{
    std::sort(tiempos.begin(), tiempos.end());
    const auto cantidad = tiempos.size();
    const double promedio = std::accumulate(tiempos.begin(), tiempos.end(), 0.0) / cantidad;
    const double mediana = (tiempos[(cantidad - 1) / 2] + tiempos[cantidad / 2]) / 2;
    double sumaCuadrados = 0;
    for (double tiempo : tiempos) {
        const double diferencia = tiempo - promedio;
        sumaCuadrados += diferencia * diferencia;
    }
    return {tiempos.front(), tiempos.back(), promedio, mediana,
            std::sqrt(sumaCuadrados / cantidad)};
}

void medirCuadricula(int lado, int repeticiones, std::ostream& crudos, std::ostream& resumen)
{
    const Graph grafo = generarCuadricula(lado, lado, semilla);
    const auto vertices = grafo.size();
    const auto aristas = 2 * static_cast<std::size_t>(lado) * (lado - 1);
    const auto destino = static_cast<VertexId>(vertices - 1);
    std::array<RouteResult, algoritmos.size()> referencia;
    std::array<std::vector<double>, algoritmos.size()> tiempos;
    for (auto& tiemposAlgoritmo : tiempos) {
        tiemposAlgoritmo.reserve(repeticiones);
    }

    for (int vuelta = 0; vuelta < calentamientos; ++vuelta) {
        for (int algoritmo : ordenes[vuelta]) {
            auto ruta = algoritmos[algoritmo](grafo, 0, destino);
            verificarRuta(grafo, destino, aristas, ruta);
            if (vuelta == 0) {
                referencia[algoritmo] = std::move(ruta);
            } else if (!coincide(ruta, referencia[algoritmo])) {
                throw std::runtime_error("El calentamiento produjo una ruta distinta");
            }
        }
    }
    if (referencia[0].connections != 2 * (lado - 1)
        || referencia[2].totalDistance > referencia[0].totalDistance
        || referencia[2].totalDistance > referencia[1].totalDistance) {
        throw std::runtime_error("Los resultados no respetan Manhattan o la distancia de Dijkstra");
    }

    for (int repeticion = 0; repeticion < repeticiones; ++repeticion) {
        const auto& orden = ordenes[repeticion % ordenes.size()];
        std::array<Muestra, algoritmos.size()> muestras;
        for (int algoritmo : orden) {
            muestras[algoritmo] = medir(algoritmo, grafo, destino);
        }

        // Validación y escritura después de completar las tres mediciones de la vuelta.
        int posicion = 0;
        for (int algoritmo : orden) {
            const auto& muestra = muestras[algoritmo];
            const auto& ruta = muestra.ruta;
            if (!coincide(ruta, referencia[algoritmo])) {
                throw std::runtime_error("Las rutas o métricas variaron entre repeticiones");
            }
            tiempos[algoritmo].push_back(muestra.tiempoUs);
            crudos << nombres[algoritmo] << ',' << vertices << ',' << aristas << ','
                   << semilla << ",0," << destino << ',' << repeticion + 1 << ','
                   << ++posicion << ',' << muestra.tiempoUs << ',' << ruta.reachable << ','
                   << ruta.totalDistance << ',' << ruta.connections << ','
                   << ruta.visitedVertices << ',' << ruta.examinedEdges << '\n';
        }
    }
    for (std::size_t algoritmo = 0; algoritmo < algoritmos.size(); ++algoritmo) {
        const auto estadisticas = resumir(tiempos[algoritmo]);
        const auto& ruta = referencia[algoritmo];
        resumen << nombres[algoritmo] << ',' << vertices << ',' << aristas << ','
                << repeticiones << ',' << estadisticas.minimo << ',' << estadisticas.maximo
                << ',' << estadisticas.promedio << ',' << estadisticas.mediana
                << ',' << estadisticas.desviacion << ',' << ruta.totalDistance << ','
                << ruta.connections << ',' << ruta.visitedVertices << ','
                << ruta.examinedEdges << '\n';
    }
}

#if defined(_WIN32)
std::string leerRegistro(const char* clave, const char* nombre)
{
    char valor[256]{};
    DWORD cantidadBytes = sizeof valor;
    if (RegGetValueA(HKEY_LOCAL_MACHINE, clave, nombre, RRF_RT_REG_SZ,
                     nullptr, valor, &cantidadBytes) == ERROR_SUCCESS) {
        return valor;
    }
    return {};
}
#endif

std::string identificarSistema()
{
#if defined(_WIN32)
    const auto compilacion = leerRegistro("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                                          "CurrentBuildNumber");
    if (compilacion.empty()) {
        return "Windows";
    }
    return "Windows (compilación " + compilacion + ")";
#elif defined(__linux__) || defined(__APPLE__)
    struct utsname sistema {};
    if (uname(&sistema) == 0) {
        return std::string(sistema.sysname) + " " + sistema.release + " (" + sistema.machine + ")";
    }
#endif
    return "No identificado";
}

std::string identificarProcesador()
{
#if defined(_WIN32)
    auto nombre = leerRegistro("HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
                               "ProcessorNameString");
    if (!nombre.empty()) {
        nombre.erase(nombre.find_last_not_of(' ') + 1);
        return nombre;
    }
#elif defined(__linux__)
    std::ifstream informacion("/proc/cpuinfo");
    std::string linea;
    while (std::getline(informacion, linea)) {
        const auto separador = linea.find(':');
        if (linea.find("model name") == 0 && separador != std::string::npos) {
            const auto inicio = linea.find_first_not_of(" \t", separador + 1);
            if (inicio != std::string::npos) {
                return linea.substr(inicio);
            }
        }
    }
#elif defined(__APPLE__)
    char nombre[256]{};
    std::size_t cantidadBytes = sizeof nombre;
    if (sysctlbyname("machdep.cpu.brand_string", nombre, &cantidadBytes, nullptr, 0) == 0) {
        return nombre;
    }
#endif
    return "No identificado";
}

std::ofstream abrirSalida(const std::filesystem::path& ruta)
{
    std::ofstream archivo(ruta);
    if (!archivo) {
        throw std::runtime_error("No se pudo abrir " + ruta.filename().u8string());
    }
    archivo.exceptions(std::ios::badbit | std::ios::failbit);
    archivo.imbue(std::locale::classic());
    archivo << std::fixed << std::setprecision(6);
    return archivo;
}

void escribirGuia(const std::filesystem::path& salida, bool rapido,
                  std::size_t tamanos, int repeticiones)
{
    const auto combinaciones = tamanos * algoritmos.size();
    auto guia = abrirSalida(salida / "README.md");
    guia << marcaGuia << "\n# Resultados del benchmark\n\n"
         << (rapido ? "Prueba rápida" : "Experimento completo en Release")
         << " con **" << combinaciones * repeticiones << " muestras** y **" << combinaciones
         << " combinaciones** de algoritmo y tamaño. Se usaron " << repeticiones
         << " repeticiones medidas y " << calentamientos << " calentamientos por combinación. "
         << "Semilla: `" << semilla << "`.\n\n"
         << R"md(| Archivo | Contenido |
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
)md";
    guia.close();
}

} // namespace

void ejecutarBenchmark(const std::filesystem::path& salida, bool rapido,
                       const EntornoBenchmark& entorno)
{
    if (!rapido && entorno.configuracion != "Release") {
        throw std::invalid_argument("El benchmark completo requiere una compilación Release");
    }
    const auto rutaGuia = salida / "README.md";
    if (std::filesystem::exists(rutaGuia)) {
        std::ifstream guiaAnterior(rutaGuia);
        std::string primeraLinea;
        if (!std::getline(guiaAnterior, primeraLinea) || primeraLinea != marcaGuia) {
            throw std::runtime_error("La salida contiene un README.md ajeno al benchmark. Usa otro directorio");
        }
    }
    const int repeticiones = rapido ? 2 : 30;
    const auto ahora = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    const std::tm* fechaUtc = std::gmtime(&ahora);
    if (!fechaUtc) {
        throw std::runtime_error("No se pudo obtener la fecha de ejecución");
    }
    const std::tm fecha = *fechaUtc;
    std::ostringstream crudos;
    std::ostringstream resumen;
    for (auto* tabla : {&crudos, &resumen}) {
        tabla->imbue(std::locale::classic());
        *tabla << std::fixed << std::setprecision(6);
    }

    crudos << "algoritmo,vertices,aristas,semilla,origen,destino,repeticion,posicion,"
              "tiempo_us,alcanzable,distancia_m,conexiones,visitados,adyacencias\n";
    resumen << "algoritmo,vertices,aristas,repeticiones,minimo_us,maximo_us,promedio_us,"
               "mediana_us,desviacion_us,distancia_m,conexiones,visitados,adyacencias\n";
    const std::size_t tamanos = rapido ? 1 : lados.size();
    for (std::size_t indice = 0; indice < tamanos; ++indice) {
        medirCuadricula(lados[indice], repeticiones, crudos, resumen);
    }
    // Una validación fallida no sobrescribe los resultados de una ejecución anterior.
    std::filesystem::create_directories(salida);
    auto archivoCrudos = abrirSalida(salida / "benchmark_raw.csv");
    archivoCrudos << crudos.str();
    archivoCrudos.close();
    auto archivoResumen = abrirSalida(salida / "benchmark_summary.csv");
    archivoResumen << resumen.str();
    archivoResumen.close();

    auto registro = abrirSalida(salida / "benchmark_environment.txt");
    registro << "Sistema operativo: " << identificarSistema()
             << "\nProcesador: " << identificarProcesador()
             << "\nCompilador: " << entorno.compilador
             << "\nConfiguración: " << entorno.configuracion
             << "\nFecha de ejecución (UTC): " << std::put_time(&fecha, "%Y-%m-%dT%H:%M:%SZ")
             << "\nCommit evaluado: " << entorno.commit
             << "\nEstado de fuentes al compilar: " << entorno.estadoFuentes
             << "\nSemilla: " << semilla
             << "\nRepeticiones por combinación: " << repeticiones
             << "\nCalentamientos por combinación: " << calentamientos
             << "\nModo: " << (rapido ? "verificación rápida" : "experimento completo")
             << "\nReloj: std::chrono::steady_clock"
             << "\nUnidad: microsegundos\n";
    registro.close();
    escribirGuia(salida, rapido, tamanos, repeticiones);
}

} // namespace campusroute
