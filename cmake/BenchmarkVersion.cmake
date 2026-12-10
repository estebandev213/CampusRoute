set(commit "No disponible")
set(estado "No disponible")
if(GIT)
    execute_process(COMMAND "${GIT}" rev-parse HEAD
        WORKING_DIRECTORY "${FUENTES}"
        RESULT_VARIABLE resultado OUTPUT_VARIABLE revision
        OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(resultado EQUAL 0)
        set(commit "${revision}")
        execute_process(COMMAND "${GIT}" status --porcelain --untracked-files=normal
            WORKING_DIRECTORY "${FUENTES}"
            RESULT_VARIABLE resultado OUTPUT_VARIABLE cambios ERROR_QUIET)
        if(resultado EQUAL 0)
            if(cambios STREQUAL "")
                set(estado "Limpio")
            else()
                set(estado "Con cambios locales")
            endif()
        endif()
    endif()
endif()
configure_file("${FUENTES}/cmake/BenchmarkVersion.h.in" "${CABECERA}" @ONLY)
