execute_process(COMMAND "${BENCHMARK}" --rapido --salida "${SALIDA}"
    RESULT_VARIABLE resultado
)
if(NOT resultado EQUAL 0)
    message(FATAL_ERROR "Falló el benchmark reducido: ${resultado}")
endif()

file(STRINGS "${SALIDA}/benchmark_raw.csv" crudos ENCODING UTF-8)
file(STRINGS "${SALIDA}/benchmark_summary.csv" resumen ENCODING UTF-8)
file(READ "${SALIDA}/benchmark_environment.txt" entorno)
list(LENGTH crudos cantidad_crudos)
list(LENGTH resumen cantidad_resumen)
if(NOT cantidad_crudos EQUAL 7 OR NOT cantidad_resumen EQUAL 4)
    message(FATAL_ERROR "Cantidad incorrecta de muestras o combinaciones")
endif()
list(POP_FRONT crudos encabezado_crudos)
list(POP_FRONT resumen encabezado_resumen)
if(NOT encabezado_crudos STREQUAL "algoritmo,vertices,aristas,semilla,origen,destino,repeticion,posicion,tiempo_us,alcanzable,distancia_m,conexiones,visitados,adyacencias"
    OR NOT encabezado_resumen STREQUAL "algoritmo,vertices,aristas,repeticiones,minimo_us,maximo_us,promedio_us,mediana_us,desviacion_us,distancia_m,conexiones,visitados,adyacencias")
    message(FATAL_ERROR "Encabezados CSV incorrectos")
endif()

set(tiempo "[0-9]+[.][0-9]+")
set(orden_esperado "BFS;DFS;Dijkstra;DFS;Dijkstra;BFS")
set(fila 0)
foreach(muestra IN LISTS crudos)
    list(GET orden_esperado ${fila} algoritmo)
    math(EXPR repeticion "${fila} / 3 + 1")
    math(EXPR posicion "${fila} % 3 + 1")
    if(NOT muestra MATCHES "^${algoritmo},100,180,20261209,0,99,${repeticion},${posicion},${tiempo},1,[0-9]+,[0-9]+,100,360$")
        message(FATAL_ERROR "Muestra inválida: ${muestra}")
    endif()
    math(EXPR fila "${fila} + 1")
endforeach()

foreach(algoritmo IN ITEMS BFS DFS Dijkstra)
    list(POP_FRONT resumen registro)
    if(NOT registro MATCHES "^${algoritmo},100,180,2,${tiempo},${tiempo},${tiempo},${tiempo},${tiempo},[0-9]+,[0-9]+,100,360$")
        message(FATAL_ERROR "Resumen inválido: ${registro}")
    endif()
endforeach()
if(NOT entorno MATCHES "Repeticiones por combinación: 2"
    OR NOT entorno MATCHES "Calentamientos por combinación: 3"
    OR NOT entorno MATCHES "Semilla: 20261209"
    OR NOT entorno MATCHES "Commit evaluado: [^\n]+")
    message(FATAL_ERROR "Metadatos de ejecución inválidos")
endif()
