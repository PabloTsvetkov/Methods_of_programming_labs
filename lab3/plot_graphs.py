import csv
from pathlib import Path

import matplotlib.pyplot as plt


ROOT = Path(__file__).resolve().parent
OUT = ROOT / "out"
GRAPHS = OUT / "graphs"
GRAPHS.mkdir(parents=True, exist_ok=True)


def read_csv(name):
    with open(OUT / name, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def save_perf_graph():
    rows = read_csv("performance.csv")
    names = sorted({r["generator_id"] for r in rows})

    plt.figure(figsize=(9, 5))
    for name in names:
        part = [r for r in rows if r["generator_id"] == name]
        part.sort(key=lambda r: int(r["n"]))
        x = [int(r["n"]) for r in part]
        y = [float(r["time_ms"]) for r in part]
        plt.plot(x, y, marker="o", linewidth=2, label=name)

    plt.title("Скорость генерации")
    plt.xlabel("Количество чисел")
    plt.ylabel("Время, мс")
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(GRAPHS / "performance.png", dpi=160)
    plt.close()


def save_perf_fast_graph():
    rows = [r for r in read_csv("performance.csv") if r["generator_id"] != "Quadratic_congruential"]
    names = sorted({r["generator_id"] for r in rows})

    plt.figure(figsize=(9, 5))
    for name in names:
        part = [r for r in rows if r["generator_id"] == name]
        part.sort(key=lambda r: int(r["n"]))
        x = [int(r["n"]) for r in part]
        y = [float(r["time_ms"]) for r in part]
        plt.plot(x, y, marker="o", linewidth=2, label=name)

    plt.title("Скорость генерации без медленного квадратичного метода")
    plt.xlabel("Количество чисел")
    plt.ylabel("Время, мс")
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(GRAPHS / "performance_fast_generators.png", dpi=160)
    plt.close()


def save_summary_graphs():
    rows = read_csv("summary_results.csv")
    names = [r["generator_id"] for r in rows]

    chi_passed = [int(r["chi2_passed"]) for r in rows]
    nist_passed = [int(r["nist_passed"]) for r in rows]
    span = [int(r["min_observed_span"]) for r in rows]

    plt.figure(figsize=(8, 5))
    plt.bar(names, chi_passed)
    plt.title("Сколько выборок прошло критерий Пирсона")
    plt.xlabel("Генератор")
    plt.ylabel("Пройдено из 20")
    plt.ylim(0, 20)
    plt.xticks(rotation=15, ha="right")
    plt.tight_layout()
    plt.savefig(GRAPHS / "chi2_passed.png", dpi=160)
    plt.close()

    plt.figure(figsize=(8, 5))
    plt.bar(names, nist_passed)
    plt.title("Сколько NIST-like тестов пройдено")
    plt.xlabel("Генератор")
    plt.ylabel("Пройдено тестов")
    plt.ylim(0, max(nist_passed) + 1)
    plt.xticks(rotation=15, ha="right")
    plt.tight_layout()
    plt.savefig(GRAPHS / "nist_passed.png", dpi=160)
    plt.close()

    plt.figure(figsize=(8, 5))
    plt.bar(names, span)
    plt.axhline(5000, color="red", linestyle="--", linewidth=2, label="Минимум по заданию")
    plt.title("Минимальный фактический размах")
    plt.xlabel("Генератор")
    plt.ylabel("Фактический размах")
    plt.ylim(0, 6200)
    plt.xticks(rotation=15, ha="right")
    plt.legend()
    plt.tight_layout()
    plt.savefig(GRAPHS / "observed_span.png", dpi=160)
    plt.close()


def main():
    save_perf_graph()
    save_perf_fast_graph()
    save_summary_graphs()
    print(f"Graphs saved to {GRAPHS}")


if __name__ == "__main__":
    main()
