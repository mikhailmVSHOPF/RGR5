import json
import matplotlib.pyplot as plt

with open('data.json', 'r') as f:
    data = json.load(f)

plt.figure(figsize=(10, 6))

plt.scatter(data["number"], data["inter_result"], label='Interpolation', marker='x', s=1, alpha=0.7)
plt.scatter(data["number"], data["Runge_result"], label='Runge-Rombert', marker='.', s=1, alpha=0.7)
plt.scatter(data["number"], data["Appr_result"], label='Approximation', marker='^', s=1, alpha=0.7)

plt.xlabel('Number of points')
plt.ylabel('Value at a = 1.0')
plt.legend()
plt.grid(True)
plt.show()