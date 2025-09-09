#!/usr/bin/env python3
import sqlite3
import math

def create_ascii_pie_chart(data, labels, title, width=40):
    """Create an ASCII pie chart"""
    if not data or sum(data) == 0:
        print("No data available for pie chart")
        return
    
    total = sum(data)
    percentages = [(value / total) * 100 for value in data]
    
    print(f"\n{title}")
    print("=" * len(title))
    
    # Create the pie chart representation
    pie_chars = ['█', '▉', '▊', '▋', '▌', '▍', '▎', '▏']
    
    # Calculate angles (360 degrees = 8 characters per full rotation)
    angles = [(p / 100) * 8 for p in percentages]
    
    # ASCII pie chart with sectors
    print("\n   ASCII Pie Chart Representation:")
    print("   " + "─" * 40)
    
    current_angle = 0
    symbols = ['●', '◆', '▲', '♦', '★']
    
    for i, (label, value, percent, angle) in enumerate(zip(labels, data, percentages, angles)):
        symbol = symbols[i % len(symbols)]
        bar_length = int((percent / 100) * 30)
        bar = '█' * bar_length + '░' * (30 - bar_length)
        
        print(f"   {symbol} {label:<15} |{bar}| {percent:5.1f}% ({value})")
        current_angle += angle
    
    print("   " + "─" * 40)
    print(f"   Total: {total}")

def generate_pie_charts():
    """Generate multiple pie charts from simulation data"""
    
    try:
        conn = sqlite3.connect('bank_simulation.db')
        cursor = conn.cursor()
        
        # Get simulation data
        cursor.execute("""
            SELECT cashier_count, served_clients, non_served_clients, 
                   client_satisfaction_rate, id
            FROM simulations ORDER BY id
        """)
        
        records = cursor.fetchall()
        
        if not records:
            print("No simulation data found")
            return
        
        print("🥧 BANK SIMULATION PIE CHARTS")
        print("=" * 45)
        
        # 1. Distribution of cashier configurations
        cashier_configs = {}
        for record in records:
            cashier_count = record[0]
            cashier_configs[cashier_count] = cashier_configs.get(cashier_count, 0) + 1
        
        config_labels = [f"{k} Cashiers" for k in cashier_configs.keys()]
        config_values = list(cashier_configs.values())
        
        create_ascii_pie_chart(config_values, config_labels, 
                             "Distribution of Cashier Configurations")
        
        # 2. Total clients served vs non-served across all simulations
        total_served = sum(record[1] for record in records)
        total_non_served = sum(record[2] for record in records)
        
        service_labels = ["Served Clients", "Non-Served Clients"]
        service_values = [total_served, total_non_served]
        
        create_ascii_pie_chart(service_values, service_labels,
                             "Overall Client Service Distribution")
        
        # 3. Performance categories based on satisfaction rates
        excellent = sum(1 for r in records if r[3] >= 95)
        good = sum(1 for r in records if 80 <= r[3] < 95)
        poor = sum(1 for r in records if r[3] < 80)
        
        performance_labels = ["Excellent (≥95%)", "Good (80-94%)", "Poor (<80%)"]
        performance_values = [excellent, good, poor]
        
        create_ascii_pie_chart(performance_values, performance_labels,
                             "Performance Categories Distribution")
        
        # 4. Detailed breakdown by simulation
        sim_labels = [f"Simulation {record[4]}" for record in records]
        sim_served = [record[1] for record in records]
        
        create_ascii_pie_chart(sim_served, sim_labels,
                             "Clients Served by Simulation")
        
        # Generate HTML pie chart with Chart.js
        generate_html_pie_chart(records)
        
        conn.close()
        
    except sqlite3.Error as e:
        print(f"Database error: {e}")
    except Exception as e:
        print(f"Error: {e}")

def generate_html_pie_chart(records):
    """Generate HTML file with interactive pie charts"""
    
    html_content = """<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Bank Simulation Pie Charts</title>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background-color: #f5f5f5; }
        h1 { color: #333; text-align: center; }
        .chart-container { 
            background: white; 
            padding: 20px; 
            border-radius: 8px; 
            box-shadow: 0 2px 4px rgba(0,0,0,0.1);
            margin: 20px 0;
            max-width: 600px;
            margin-left: auto;
            margin-right: auto;
        }
        .charts-grid {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
            max-width: 1200px;
            margin: 0 auto;
        }
    </style>
</head>
<body>
    <h1>🥧 Bank Simulation Pie Charts Dashboard</h1>
    
    <div class="charts-grid">
        <div class="chart-container">
            <h3>Client Service Distribution</h3>
            <canvas id="serviceChart"></canvas>
        </div>
        
        <div class="chart-container">
            <h3>Performance Categories</h3>
            <canvas id="performanceChart"></canvas>
        </div>
        
        <div class="chart-container">
            <h3>Cashier Configurations</h3>
            <canvas id="cashierChart"></canvas>
        </div>
        
        <div class="chart-container">
            <h3>Clients by Simulation</h3>
            <canvas id="simulationChart"></canvas>
        </div>
    </div>

    <script>
        // Chart.js configuration
        const chartOptions = {
            responsive: true,
            plugins: {
                legend: {
                    position: 'bottom',
                },
                tooltip: {
                    callbacks: {
                        label: function(context) {
                            return context.label + ': ' + context.parsed + ' (' + 
                                   Math.round(context.parsed / context.dataset.data.reduce((a, b) => a + b, 0) * 100) + '%)';
                        }
                    }
                }
            }
        };

        // Service Distribution Chart"""
    
    # Calculate data for charts
    total_served = sum(record[1] for record in records)
    total_non_served = sum(record[2] for record in records)
    
    # Performance categories
    excellent = sum(1 for r in records if r[3] >= 95)
    good = sum(1 for r in records if 80 <= r[3] < 95)
    poor = sum(1 for r in records if r[3] < 80)
    
    # Cashier configurations
    cashier_configs = {}
    for record in records:
        cashier_count = record[0]
        cashier_configs[cashier_count] = cashier_configs.get(cashier_count, 0) + 1
    
    html_content += f"""
        new Chart(document.getElementById('serviceChart'), {{
            type: 'pie',
            data: {{
                labels: ['Served Clients', 'Non-Served Clients'],
                datasets: [{{
                    data: [{total_served}, {total_non_served}],
                    backgroundColor: ['#4CAF50', '#F44336']
                }}]
            }},
            options: chartOptions
        }});

        // Performance Categories Chart
        new Chart(document.getElementById('performanceChart'), {{
            type: 'pie',
            data: {{
                labels: ['Excellent (≥95%)', 'Good (80-94%)', 'Poor (<80%)'],
                datasets: [{{
                    data: [{excellent}, {good}, {poor}],
                    backgroundColor: ['#4CAF50', '#FFC107', '#F44336']
                }}]
            }},
            options: chartOptions
        }});

        // Cashier Configuration Chart
        new Chart(document.getElementById('cashierChart'), {{
            type: 'pie',
            data: {{
                labels: {list(f'"{k} Cashiers"' for k in cashier_configs.keys())},
                datasets: [{{
                    data: {list(cashier_configs.values())},
                    backgroundColor: ['#2196F3', '#FF9800', '#9C27B0', '#00BCD4', '#795548']
                }}]
            }},
            options: chartOptions
        }});

        // Simulation Breakdown Chart
        new Chart(document.getElementById('simulationChart'), {{
            type: 'pie',
            data: {{
                labels: {[f'"Sim {record[4]}"' for record in records]},
                datasets: [{{
                    data: {[record[1] for record in records]},
                    backgroundColor: ['#FF6384', '#36A2EB', '#FFCE56', '#4BC0C0', '#9966FF']
                }}]
            }},
            options: chartOptions
        }});
    </script>
</body>
</html>"""
    
    # Save HTML file
    with open('pie_charts.html', 'w') as f:
        f.write(html_content)
    
    print(f"\n✓ Interactive pie charts saved to 'pie_charts.html'")

if __name__ == "__main__":
    generate_pie_charts()