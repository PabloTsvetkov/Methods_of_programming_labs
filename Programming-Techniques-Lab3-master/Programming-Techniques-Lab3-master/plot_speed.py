import pandas as pd
import matplotlib.pyplot as plt


def plot_speed_comparison(csv_file='speed_results.csv', output_file='speed_comparison.png'):
    try:
        df = pd.read_csv(csv_file)
    except FileNotFoundError:
        print(f"Файл {csv_file} не найден. Сначала запустите main.cpp")
        return
    
    # Создание графика
    plt.figure(figsize=(12, 8))
    
    # Цвета для разных генераторов
    colors = {
        'XORShift-128': 'blue',
        'Multiplicative LCG': 'green',
        'Lagged Fibonacci': 'orange',
        'Mersenne Twister': 'red'
    }
    
    markers = {
        'XORShift-128': 'o',
        'Multiplicative LCG': 's',
        'Lagged Fibonacci': '^',
        'Mersenne Twister': 'd'
    }
    
    # Построение линий для каждого генератора
    for generator in df['generator'].unique():
        gen_data = df[df['generator'] == generator]
        gen_data = gen_data.sort_values('size')
        
        plt.plot(gen_data['size'], gen_data['time_ms'],
                label=generator,
                color=colors.get(generator, 'gray'),
                marker=markers.get(generator, '.'),
                linewidth=2,
                markersize=8)
    
    # Настройка осей (логарифмический масштаб)
    plt.xscale('log')
    plt.yscale('log')
    
    # Подписи
    plt.xlabel('Размер выборки (N)', fontsize=14)
    plt.ylabel('Время генерации (мс)', fontsize=14)
    plt.title('Сравнение скорости генерации псевдослучайных чисел', fontsize=16, fontweight='bold')
    
    # Сетка
    plt.grid(True, alpha=0.3, linestyle='--', which='both')
    
    # Легенда
    plt.legend(loc='upper left', fontsize=12)
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=150, bbox_inches='tight')
    plt.show()
    
    print(f"График сохранён в {output_file}")
    
    print("СТАТИСТИКА ПО СКОРОСТИ ГЕНЕРАЦИИ")
    
    for generator in df['generator'].unique():
        gen_data = df[df['generator'] == generator]
        avg_time = gen_data['time_ms'].mean()
        max_time = gen_data['time_ms'].max()
        min_time = gen_data['time_ms'].min()
        print(f"\n{generator}:")
        print(f"  Среднее время: {avg_time:.2f} мс")
        print(f"  Минимум: {min_time:.2f} мс")
        print(f"  Максимум: {max_time:.2f} мс")
    
    print("\nОЦЕНКА ВРЕМЕННОЙ СЛОЖНОСТИ")
    
    for generator in df['generator'].unique():
        gen_data = df[df['generator'] == generator].sort_values('size')
        if len(gen_data) >= 2:
            times = gen_data['time_ms'].values
            sizes = gen_data['size'].values
            avg_ns_per_element = (times[-1] / sizes[-1])  # мс
            print(f"{generator}: ~{avg_ns_per_element:.3f} мс на элемент")

if __name__ == "__main__":
    plot_speed_comparison()