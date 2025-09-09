#!/usr/bin/env python3
import matplotlib.pyplot as plt
import numpy as np

# Bank Simulation Statistics Visualization
# Generated automatically from C++ simulation data

# Simulation data
simulation_runs = list(range(1, 6))
waiting_times = [14.95, 2.64, 0.00, 10.29, 0.24]
occupation_rates = [99.65, 95.90, 76.92, 99.75, 82.89]
satisfaction_rates = [69.74, 98.48, 100.00, 79.84, 100.00]

# Create figure with subplots
fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(15, 10))
fig.suptitle('Bank Simulation Statistics Dashboard', fontsize=16, fontweight='bold')

# Average Waiting Times
ax1.plot(simulation_runs, waiting_times, 'b-o', linewidth=2, markersize=4)
ax1.set_title('Average Client Waiting Time')
ax1.set_xlabel('Simulation Run')
ax1.set_ylabel('Time (units)')
ax1.grid(True, alpha=0.3)
ax1.set_ylim(bottom=0)

# Cashier Occupation Rates
ax2.plot(simulation_runs, occupation_rates, 'g-s', linewidth=2, markersize=4)
ax2.set_title('Cashier Occupation Rate')
ax2.set_xlabel('Simulation Run')
ax2.set_ylabel('Occupation Rate (%)')
ax2.grid(True, alpha=0.3)
ax2.set_ylim(0, 100)

# Client Satisfaction Rates
ax3.plot(simulation_runs, satisfaction_rates, 'r-^', linewidth=2, markersize=4)
ax3.set_title('Client Satisfaction Rate')
ax3.set_xlabel('Simulation Run')
ax3.set_ylabel('Satisfaction Rate (%)')
ax3.grid(True, alpha=0.3)
ax3.set_ylim(0, 100)

# Summary Statistics
metrics = ['Avg Waiting\nTime', 'Cashier\nOccupation', 'Client\nSatisfaction']
values = [np.mean(waiting_times), np.mean(occupation_rates), np.mean(satisfaction_rates)]
colors = ['skyblue', 'lightgreen', 'lightcoral']
bars = ax4.bar(metrics, values, color=colors, alpha=0.7, edgecolor='black')
ax4.set_title('Average Performance Metrics')
ax4.set_ylabel('Value')
# Add value labels on bars
for bar, value in zip(bars, values):
    height = bar.get_height()
    ax4.text(bar.get_x() + bar.get_width()/2., height + 0.5,
             f'{value:.2f}', ha='center', va='bottom', fontweight='bold')

plt.tight_layout()
plt.savefig('bank_simulation_dashboard.png', dpi=300, bbox_inches='tight')
plt.show()

print('Dashboard saved as bank_simulation_dashboard.png')
print(f'Total simulations analyzed: {len(simulation_runs)}')
print(f'Average waiting time: {np.mean(waiting_times):.2f} time units')
print(f'Average cashier occupation: {np.mean(occupation_rates):.2f}%')
print(f'Average client satisfaction: {np.mean(satisfaction_rates):.2f}%')
