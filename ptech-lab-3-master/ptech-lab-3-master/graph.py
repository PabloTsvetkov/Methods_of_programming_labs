import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('generate_times.csv')

fig, (ax1) = plt.subplots(1, 1, figsize=(10, 8))

display_names = ['CMWC', 'MSLCGM', 'RX', 'Std']
actual_columns = display_names
colors = ['blue', 'red', 'green', 'purple']

for display, col, color in zip(display_names, actual_columns, colors):
    ax1.plot(df['Size'], df[col],
             label=display, marker='o', linestyle=('--' if display == 'Std' else '-'), color=color, linewidth=2)

ax1.set_title('Compute vs Calls amount (Linear Scale)', fontsize=14)
ax1.set_xlabel('Calls (n)', fontsize=12)
ax1.set_ylabel('Generation Time (ms)', fontsize=12)
ax1.grid(True, linestyle='--', linewidth=0.5)
ax1.legend(fontsize=11)

plt.tight_layout()
plt.savefig('generate_times_comparison.png', dpi=300)
plt.show()
