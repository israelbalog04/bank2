#pragma once
#include <vector>
#include <string>
#include <map>
#include <iostream>
#include <fstream>
#include <cstdlib>

namespace plt {

class MatplotlibCpp {
private:
    std::vector<std::string> python_commands;
    static int plot_counter;
    
public:
    MatplotlibCpp() {
        // Initialize matplotlib
        python_commands.push_back("import matplotlib.pyplot as plt");
        python_commands.push_back("import numpy as np");
        python_commands.push_back("plt.style.use('default')");
    }
    
    // Line plot
    void plot(const std::vector<double>& x, const std::vector<double>& y, const std::string& format = "") {
        std::string cmd = "plt.plot([";
        for (size_t i = 0; i < x.size(); ++i) {
            if (i > 0) cmd += ", ";
            cmd += std::to_string(x[i]);
        }
        cmd += "], [";
        for (size_t i = 0; i < y.size(); ++i) {
            if (i > 0) cmd += ", ";
            cmd += std::to_string(y[i]);
        }
        cmd += "]";
        if (!format.empty()) {
            cmd += ", '" + format + "'";
        }
        cmd += ")";
        python_commands.push_back(cmd);
    }
    
    // Simple plot with just y values
    void plot(const std::vector<double>& y, const std::string& format = "") {
        std::vector<double> x;
        for (size_t i = 0; i < y.size(); ++i) {
            x.push_back(static_cast<double>(i));
        }
        plot(x, y, format);
    }
    
    // Bar chart
    void bar(const std::vector<std::string>& labels, const std::vector<double>& values, const std::string& color = "") {
        std::string cmd = "plt.bar([";
        for (size_t i = 0; i < labels.size(); ++i) {
            if (i > 0) cmd += ", ";
            cmd += "'" + labels[i] + "'";
        }
        cmd += "], [";
        for (size_t i = 0; i < values.size(); ++i) {
            if (i > 0) cmd += ", ";
            cmd += std::to_string(values[i]);
        }
        cmd += "]";
        if (!color.empty()) {
            cmd += ", color='" + color + "'";
        }
        cmd += ")";
        python_commands.push_back(cmd);
    }
    
    // Pie chart
    void pie(const std::vector<double>& values, const std::vector<std::string>& labels = {}) {
        std::string cmd = "plt.pie([";
        for (size_t i = 0; i < values.size(); ++i) {
            if (i > 0) cmd += ", ";
            cmd += std::to_string(values[i]);
        }
        cmd += "]";
        
        if (!labels.empty()) {
            cmd += ", labels=[";
            for (size_t i = 0; i < labels.size(); ++i) {
                if (i > 0) cmd += ", ";
                cmd += "'" + labels[i] + "'";
            }
            cmd += "]";
        }
        cmd += ", autopct='%1.1f%%', startangle=90)";
        python_commands.push_back(cmd);
    }
    
    // Subplot
    void subplot(int rows, int cols, int index) {
        python_commands.push_back("plt.subplot(" + std::to_string(rows) + ", " + 
                                 std::to_string(cols) + ", " + std::to_string(index) + ")");
    }
    
    // Labels and titles
    void xlabel(const std::string& label) {
        python_commands.push_back("plt.xlabel('" + label + "')");
    }
    
    void ylabel(const std::string& label) {
        python_commands.push_back("plt.ylabel('" + label + "')");
    }
    
    void title(const std::string& title) {
        python_commands.push_back("plt.title('" + title + "')");
    }
    
    void suptitle(const std::string& title) {
        python_commands.push_back("plt.suptitle('" + title + "', fontsize=16, fontweight='bold')");
    }
    
    // Grid and layout
    void grid(bool enable = true) {
        python_commands.push_back("plt.grid(" + std::string(enable ? "True" : "False") + ")");
    }
    
    void tight_layout() {
        python_commands.push_back("plt.tight_layout()");
    }
    
    void legend() {
        python_commands.push_back("plt.legend()");
    }
    
    // Figure size
    void figure(double width = 10, double height = 6) {
        python_commands.push_back("plt.figure(figsize=(" + std::to_string(width) + ", " + std::to_string(height) + "))");
    }
    
    // Show and save
    void show() {
        execute_commands();
        python_commands.push_back("plt.show()");
        execute_python();
    }
    
    void save(const std::string& filename, int dpi = 300) {
        execute_commands();
        python_commands.push_back("plt.savefig('" + filename + "', dpi=" + std::to_string(dpi) + ", bbox_inches='tight')");
        execute_python();
    }
    
    void clf() {
        python_commands.push_back("plt.clf()");
    }
    
private:
    void execute_commands() {
        // Add any pending commands
    }
    
    void execute_python() {
        // Write Python script
        std::string script_name = "plot_script_" + std::to_string(plot_counter++) + ".py";
        std::ofstream file(script_name);
        
        for (const auto& cmd : python_commands) {
            file << cmd << "\n";
        }
        file.close();
        
        // Execute Python script
        std::string command = "python3 " + script_name;
        int result = std::system(command.c_str());
        
        if (result != 0) {
            std::cerr << "Failed to execute Python script: " << script_name << std::endl;
        }
        
        // Clean up
        std::remove(script_name.c_str());
        python_commands.clear();
        
        // Reinitialize
        python_commands.push_back("import matplotlib.pyplot as plt");
        python_commands.push_back("import numpy as np");
    }
};

int MatplotlibCpp::plot_counter = 0;

// Global functions for convenience
static MatplotlibCpp plt_instance;

void plot(const std::vector<double>& x, const std::vector<double>& y, const std::string& format = "") {
    plt_instance.plot(x, y, format);
}

void plot(const std::vector<double>& y, const std::string& format = "") {
    plt_instance.plot(y, format);
}

void bar(const std::vector<std::string>& labels, const std::vector<double>& values, const std::string& color = "") {
    plt_instance.bar(labels, values, color);
}

void pie(const std::vector<double>& values, const std::vector<std::string>& labels = {}) {
    plt_instance.pie(values, labels);
}

void subplot(int rows, int cols, int index) {
    plt_instance.subplot(rows, cols, index);
}

void xlabel(const std::string& label) {
    plt_instance.xlabel(label);
}

void ylabel(const std::string& label) {
    plt_instance.ylabel(label);
}

void title(const std::string& title) {
    plt_instance.title(title);
}

void suptitle(const std::string& title) {
    plt_instance.suptitle(title);
}

void grid(bool enable = true) {
    plt_instance.grid(enable);
}

void tight_layout() {
    plt_instance.tight_layout();
}

void legend() {
    plt_instance.legend();
}

void figure(double width = 10, double height = 6) {
    plt_instance.figure(width, height);
}

void show() {
    plt_instance.show();
}

void save(const std::string& filename, int dpi = 300) {
    plt_instance.save(filename, dpi);
}

void clf() {
    plt_instance.clf();
}

} // namespace plt