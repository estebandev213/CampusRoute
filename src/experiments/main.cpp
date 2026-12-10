#include "experiments/Benchmark.h"

#include "BenchmarkVersion.h"

#include <iostream>
#include <stdexcept>
#include <string_view>

int main(int cantidadArgumentos, char* argumentos[])
{
    bool rapido = false;
    std::filesystem::path salida;
    try {
        for (int indice = 1; indice < cantidadArgumentos; ++indice) {
            const std::string_view opcion = argumentos[indice];
            if (opcion == "--ayuda") {
                std::cout << "Uso: campusroute_benchmark [--salida directorio] [--rapido]\n"
                             "El modo rápido mide 2 repeticiones de una cuadrícula de 10 × 10.\n";
                return 0;
            }
            if (opcion == "--rapido") {
                rapido = true;
            } else if (opcion == "--salida" && indice + 1 < cantidadArgumentos
                       && std::string_view(argumentos[indice + 1]).find("--") != 0
                       && std::string_view(argumentos[indice + 1]).size() > 0) {
                salida = argumentos[++indice];
            } else {
                throw std::invalid_argument("Opción inválida. Consulta --ayuda");
            }
        }
        if (salida.empty()) {
            salida = rapido ? "results-smoke" : "results";
        }
        campusroute::ejecutarBenchmark(salida, rapido, {
            CAMPUSROUTE_COMPILER, CAMPUSROUTE_CONFIGURATION,
            CAMPUSROUTE_COMMIT, CAMPUSROUTE_SOURCE_STATE
        });
        std::cout << "Resultados del benchmark guardados en " << salida.u8string() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
