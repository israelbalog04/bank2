# Bank Simulation C++ Project

## Team Structure

This project is divided into 4 independent modules that can be developed in parallel:

- **Team 1**: Banking Module (`module/banking`)
- **Team 2**: Client Module (`module/client`) 
- **Team 3**: Simulation Module (`module/simulation`)
- **Team 4**: Statistics Module (`module/statistics`)

## Getting Started

Each team should:
1. Create their branch: `git checkout -b module/[module-name]`
2. Navigate to their module directory
3. Start developing using the provided base structure
4. Run tests with: `mkdir build && cd build && cmake .. && make && ./test_[module]`

## Development Workflow

1. **Phase 1**: Individual module development with unit tests
2. **Phase 2**: Integration testing
3. **Phase 3**: Final assembly and demo

## Building the Project

```bash
# Build all modules
mkdir build && cd build
cmake ..
make

# Run complete simulation
./bank_simulation
```

## Common Interface

All modules communicate using standardized JSON events and data structures defined in `common/`.

## Module Descriptions

### Banking Module (Team 1)
Handles bank infrastructure: cashiers, queues, service management.

### Client Module (Team 2) 
Manages client hierarchy: regular clients, VIP clients, operations.

### Simulation Module (Team 3)
Time-based simulation engine with event scheduling.

### Statistics Module (Team 4)
Data collection, metrics calculation, and report generation.