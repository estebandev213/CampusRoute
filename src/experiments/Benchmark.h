#pragma once

#include <filesystem>
#include <string>

namespace campusroute {

struct EntornoBenchmark {
    std::string compilador;
    std::string configuracion;
    std::string commit;
    std::string estadoFuentes;
};

void ejecutarBenchmark(const std::filesystem::path& salida, bool rapido,
                       const EntornoBenchmark& entorno);

} // namespace campusroute
