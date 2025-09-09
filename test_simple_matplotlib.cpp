#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>

void createSimpleGraph() {
    // Create a simple Python script
    std::ofstream script("test_graph.py");
    script << "import matplotlib.pyplot as plt\n";
    script << "import numpy as np\n\n";
    
    script << "# Simple test data\n";
    script << "x = [1, 2, 3, 4, 5]\n";
    script << "y = [2.5, 4.8, 3.1, 5.2, 4.0]\n\n";
    
    script << "# Create pie chart\n";
    script << "plt.figure(figsize=(10, 8))\n";
    script << "plt.subplot(2, 2, 1)\n";
    script << "sizes = [30, 25, 20, 25]\n";
    script << "labels = ['Excellent', 'Good', 'Average', 'Poor']\n";
    script << "colors = ['#4CAF50', '#FFC107', '#FF9800', '#F44336']\n";
    script << "plt.pie(sizes, labels=labels, colors=colors, autopct='%1.1f%%', startangle=90)\n";
    script << "plt.title('Performance Distribution')\n\n";
    
    script << "# Create bar chart\n";
    script << "plt.subplot(2, 2, 2)\n";
    script << "categories = ['Sim 1', 'Sim 2', 'Sim 3', 'Sim 4', 'Sim 5']\n";
    script << "values = [85.5, 92.3, 100.0, 78.2, 95.1]\n";
    script << "plt.bar(categories, values, color='skyblue')\n";
    script << "plt.xlabel('Simulation')\n";
    script << "plt.ylabel('Satisfaction Rate (%)')\n";
    script << "plt.title('Client Satisfaction by Simulation')\n";
    script << "plt.xticks(rotation=45)\n\n";
    
    script << "# Create line chart\n";
    script << "plt.subplot(2, 2, 3)\n";
    script << "plt.plot(x, y, 'ro-', linewidth=2, markersize=8)\n";
    script << "plt.xlabel('Time')\n";
    script << "plt.ylabel('Value')\n";
    script << "plt.title('Trend Analysis')\n";
    script << "plt.grid(True, alpha=0.3)\n\n";
    
    script << "# Create another pie chart\n";
    script << "plt.subplot(2, 2, 4)\n";
    script << "config_sizes = [20, 60, 20]\n";
    script << "config_labels = ['2 Cashiers', '3 Cashiers', '4 Cashiers']\n";
    script << "config_colors = ['#2196F3', '#FF9800', '#9C27B0']\n";
    script << "plt.pie(config_sizes, labels=config_labels, colors=config_colors, autopct='%1.1f%%')\n";
    script << "plt.title('Cashier Configurations')\n\n";
    
    script << "plt.suptitle('Bank Simulation C++ Generated Dashboard', fontsize=16, fontweight='bold')\n";
    script << "plt.tight_layout()\n";
    script << "plt.savefig('cpp_matplotlib_test.png', dpi=300, bbox_inches='tight')\n";
    script << "print('✅ C++ Matplotlib test chart saved as cpp_matplotlib_test.png')\n";
    script << "plt.show()\n";
    
    script.close();
    
    // Execute the Python script
    std::cout << "🎨 Generating matplotlib chart from C++..." << std::endl;
    int result = std::system("python3 test_graph.py");
    
    if (result == 0) {
        std::cout << "✅ Chart generated successfully!" << std::endl;
    } else {
        std::cerr << "❌ Failed to generate chart. Make sure Python3 and matplotlib are installed." << std::endl;
    }
    
    // Clean up
    std::remove("test_graph.py");
}

int main() {
    std::cout << "=== C++ Matplotlib Integration Test ===" << std::endl;
    createSimpleGraph();
    return 0;
}