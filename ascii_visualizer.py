#!/usr/bin/env python3
import sqlite3
import sys

def create_ascii_bar(value, max_value, width=40):
    """Create an ASCII bar chart"""
    if max_value == 0:
        bar_length = 0
    else:
        bar_length = int((value / max_value) * width)
    
    bar = '█' * bar_length + '░' * (width - bar_length)
    return f"|{bar}| {value:.2f}"

def print_chart(title, data, labels, unit=""):
    """Print an ASCII chart"""
    print(f"\n{title}")
    print("=" * len(title))
    
    if not data:
        print("No data available")
        return
    
    max_val = max(data)
    
    for i, (label, value) in enumerate(zip(labels, data)):
        bar = create_ascii_bar(value, max_val)
        print(f"{label:15} {bar} {unit}")
    
    print(f"\nAverage: {sum(data)/len(data):.2f} {unit}")
    print(f"Range: {min(data):.2f} - {max(data):.2f} {unit}")

def visualize_bank_stats():
    """Create ASCII visualization of bank simulation statistics"""
    
    # Connect to database
    try:
        conn = sqlite3.connect('bank_simulation.db')
        cursor = conn.cursor()
        
        # Get simulation data
        cursor.execute("""
            SELECT id, timestamp, duration, cashier_count, served_clients, 
                   average_waiting_time, cashier_occupation_rate, client_satisfaction_rate
            FROM simulations ORDER BY id
        """)
        
        records = cursor.fetchall()
        
        if not records:
            print("No simulation data found in database")
            return
        
        print("🏦 BANK SIMULATION ANALYSIS DASHBOARD")
        print("=" * 50)
        
        # Extract data
        sim_ids = [f"Sim {r[0]}" for r in records]
        durations = [r[2] for r in records]
        cashier_counts = [r[3] for r in records]
        served_clients = [r[4] for r in records]
        waiting_times = [r[5] for r in records]
        occupation_rates = [r[6] for r in records]
        satisfaction_rates = [r[7] for r in records]
        
        # Print summary table
        print("\nSIMULATION SUMMARY")
        print("-" * 80)
        print(f"{'ID':<3} {'Duration':<8} {'Cashiers':<8} {'Clients':<8} {'Wait Time':<10} {'Occupation':<11} {'Satisfaction':<12}")
        print("-" * 80)
        
        for i, record in enumerate(records):
            print(f"{record[0]:<3} {record[2]:<8} {record[3]:<8} {record[4]:<8} "
                  f"{record[5]:<10.2f} {record[6]:<11.1f}% {record[7]:<12.1f}%")
        
        # Create charts
        print_chart("AVERAGE WAITING TIME", waiting_times, sim_ids, "time units")
        print_chart("CASHIER OCCUPATION RATE", occupation_rates, sim_ids, "%")
        print_chart("CLIENT SATISFACTION RATE", satisfaction_rates, sim_ids, "%")
        print_chart("CLIENTS SERVED", served_clients, sim_ids, "clients")
        
        # Performance insights
        print("\n🔍 PERFORMANCE INSIGHTS")
        print("=" * 25)
        
        best_satisfaction = max(satisfaction_rates)
        best_sim = sim_ids[satisfaction_rates.index(best_satisfaction)]
        print(f"• Best satisfaction rate: {best_satisfaction:.1f}% ({best_sim})")
        
        lowest_wait = min(waiting_times)
        fastest_sim = sim_ids[waiting_times.index(lowest_wait)]
        print(f"• Lowest wait time: {lowest_wait:.2f} time units ({fastest_sim})")
        
        highest_occupation = max(occupation_rates)
        busiest_sim = sim_ids[occupation_rates.index(highest_occupation)]
        print(f"• Highest occupation: {highest_occupation:.1f}% ({busiest_sim})")
        
        # Recommendations
        print("\n💡 RECOMMENDATIONS")
        print("=" * 18)
        
        avg_satisfaction = sum(satisfaction_rates) / len(satisfaction_rates)
        if avg_satisfaction < 85:
            print("• Consider adding more cashiers to improve satisfaction")
        elif avg_satisfaction > 98:
            print("• Current configuration provides excellent service")
        
        avg_occupation = sum(occupation_rates) / len(occupation_rates)
        if avg_occupation > 95:
            print("• High cashier utilization - consider peak hour staffing")
        elif avg_occupation < 70:
            print("• Cashiers may be underutilized during some periods")
        
        conn.close()
        
    except sqlite3.Error as e:
        print(f"Database error: {e}")
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    visualize_bank_stats()