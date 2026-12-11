"""Genera las cuatro gráficas del resumen CSV de CampusRoute."""

import argparse
import csv
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter, NullFormatter


ALGORITMOS = ("BFS", "DFS", "Dijkstra")
TAMANOS = (100, 900, 10000)
COLORES = {"BFS": "#0072B2", "DFS": "#8957A1", "Dijkstra": "#008463"}
MARCADORES = {"BFS": "o", "DFS": "s", "Dijkstra": "^"}
CUADRICULAS = {100: "10 × 10", 900: "30 × 30", 10000: "100 × 100"}


def formato(valor, decimales=0):
    return f"{valor:,.{decimales}f}".replace(",", " ").replace(".", ",")


def leer_resumen(ruta):
    with ruta.open(encoding="utf-8", newline="") as archivo:
        filas = list(csv.DictReader(archivo))
    datos = {(int(fila["vertices"]), fila["algoritmo"]): fila for fila in filas}
    if len(filas) != 9 or datos.keys() != {(v, a) for v in TAMANOS for a in ALGORITMOS}:
        raise ValueError("Se requiere el resumen completo de los tres tamaños.")
    return datos


def graficar_barras(datos, salida, metrica, titulo, unidad, decimales=0):
    figura, ejes = plt.subplots(1, 3, figsize=(11, 4.1), layout="constrained")
    figura.suptitle(titulo, fontsize=17, fontweight="bold")
    for eje, vertices in zip(ejes, TAMANOS):
        valores = [float(datos[vertices, algoritmo][metrica]) for algoritmo in ALGORITMOS]
        barras = eje.bar(ALGORITMOS, valores, color=list(COLORES.values()), width=0.58)
        eje.bar_label(barras, labels=[formato(v, decimales) for v in valores], padding=5)
        eje.set_title(f"{CUADRICULAS[vertices]} · {formato(vertices)} vértices", pad=11)
        eje.set_ylabel(unidad)
        eje.set_ylim(0, max(valores) * 1.24)
        eje.yaxis.set_major_formatter(FuncFormatter(lambda valor, _: formato(valor, decimales)))
        eje.grid(axis="y", alpha=0.5)
        eje.set_axisbelow(True)
    figura.savefig(salida, dpi=180)
    plt.close(figura)


def graficar_crecimiento(datos, salida):
    figura, eje = plt.subplots(figsize=(9, 4.9), layout="constrained")
    eje.set_title("Crecimiento del tiempo mediano", fontsize=17, fontweight="bold", pad=13)
    for algoritmo in ALGORITMOS:
        medianas = [float(datos[vertices, algoritmo]["mediana_us"]) for vertices in TAMANOS]
        eje.plot(TAMANOS, medianas, marker=MARCADORES[algoritmo], color=COLORES[algoritmo],
                 linewidth=2.2, markersize=7, label=algoritmo)
    eje.set_xscale("log")
    eje.set_yscale("log")
    eje.set_xticks(TAMANOS, [formato(v) for v in TAMANOS])
    eje.xaxis.set_minor_formatter(NullFormatter())
    eje.set_xlabel("Vértices (escala logarítmica)")
    eje.set_ylabel("Tiempo mediano (µs, escala logarítmica)")
    eje.grid(which="major", alpha=0.55)
    eje.grid(which="minor", axis="y", alpha=0.25)
    eje.legend(frameon=False)
    figura.savefig(salida, dpi=180)
    plt.close(figura)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--resumen", type=Path, default=Path("results/benchmark_summary.csv"))
    parser.add_argument("--salida", type=Path, default=Path("results/charts"))
    args = parser.parse_args()
    datos = leer_resumen(args.resumen)
    args.salida.mkdir(parents=True, exist_ok=True)
    plt.rcParams.update({
        "font.family": "DejaVu Sans", "font.size": 10, "text.color": "#17253b",
        "axes.labelcolor": "#334155", "axes.spines.top": False, "axes.spines.right": False,
        "axes.edgecolor": "#adbace", "grid.color": "#cbd5e1",
        "xtick.color": "#334155", "ytick.color": "#334155",
    })
    graficar_barras(datos, args.salida / "tiempo-mediano.png", "mediana_us",
                    "Tiempo mediano por tamaño y algoritmo", "Tiempo (µs)", 2)
    graficar_crecimiento(datos, args.salida / "crecimiento.png")
    graficar_barras(datos, args.salida / "distancias.png", "distancia_m",
                    "Distancia acumulada de las rutas", "Distancia simulada (m)")
    graficar_barras(datos, args.salida / "conexiones.png", "conexiones",
                    "Conexiones en las rutas", "Número de conexiones")


if __name__ == "__main__":
    main()
