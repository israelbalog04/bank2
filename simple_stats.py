#!/usr/bin/env python3
import sqlite3
import json

def export_to_json():
    """Export simulation data to JSON for external visualization"""
    
    conn = sqlite3.connect('bank_simulation.db')
    cursor = conn.cursor()
    
    # Get all simulation data
    cursor.execute("""
        SELECT * FROM simulations ORDER BY id
    """)
    
    columns = [desc[0] for desc in cursor.description]
    simulations = []
    
    for row in cursor.fetchall():
        sim_data = dict(zip(columns, row))
        simulations.append(sim_data)
    
    # Create JSON structure for visualization
    export_data = {
        "title": "Bank Simulation Analysis",
        "simulations": simulations,
        "charts": {
            "waiting_times": [s['average_waiting_time'] for s in simulations],
            "occupation_rates": [s['cashier_occupation_rate'] for s in simulations],
            "satisfaction_rates": [s['client_satisfaction_rate'] for s in simulations],
            "served_clients": [s['served_clients'] for s in simulations]
        },
        "summary": {
            "total_simulations": len(simulations),
            "avg_satisfaction": sum(s['client_satisfaction_rate'] for s in simulations) / len(simulations),
            "avg_waiting_time": sum(s['average_waiting_time'] for s in simulations) / len(simulations),
            "avg_occupation": sum(s['cashier_occupation_rate'] for s in simulations) / len(simulations)
        }
    }
    
    # Save to JSON file
    with open('simulation_data.json', 'w') as f:
        json.dump(export_data, f, indent=2)
    
    print("✓ Data exported to simulation_data.json")
    
    # Print summary
    print(f"\n📊 ANALYSIS SUMMARY")
    print(f"{'='*30}")
    print(f"Total simulations: {export_data['summary']['total_simulations']}")
    print(f"Average satisfaction: {export_data['summary']['avg_satisfaction']:.1f}%")
    print(f"Average waiting time: {export_data['summary']['avg_waiting_time']:.2f} units")
    print(f"Average occupation: {export_data['summary']['avg_occupation']:.1f}%")
    
    # Configuration analysis
    print(f"\n🔧 CONFIGURATION ANALYSIS")
    print(f"{'='*30}")
    
    for i, sim in enumerate(simulations, 1):
        cashiers = sim['cashier_count']
        satisfaction = sim['client_satisfaction_rate']
        wait_time = sim['average_waiting_time']
        
        if satisfaction >= 95 and wait_time < 5:
            status = "🟢 EXCELLENT"
        elif satisfaction >= 85 and wait_time < 10:
            status = "🟡 GOOD"
        else:
            status = "🔴 NEEDS IMPROVEMENT"
            
        print(f"Simulation {i}: {cashiers} cashiers → {satisfaction:.1f}% satisfaction → {status}")
    
    conn.close()
    return export_data

if __name__ == "__main__":
    export_to_json()