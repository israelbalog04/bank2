# Simulation Module - Équipe 3

## Mission
Développer le moteur temporel et le système d'événements de la simulation.

## À compléter

### 1. **TimeManager.cpp - Gestionnaire de temps**
- Implémenter `tick()` avec gestion de la pause
- Implémenter `getProgress()` et `getRemainingTime()`
- Ajouter validation des paramètres temporels
- Gérer les cas d'overflow et de temps négatifs

### 2. **EventScheduler.cpp - Planificateur d'événements**
- Implémenter le constructeur avec comparateur pour la priority_queue
- Implémenter `scheduleEvent()` avec validation
- Implémenter `getEventsAt()` avec extraction efficace
- Optimiser `hasEventsAt()` et `getNextEventTime()`

### 3. **SimulationEngine.cpp - Moteur principal**
- Implémenter `configure()` avec validation complète
- Implémenter les méthodes de contrôle (start, pause, resume, stop)
- Implémenter `shouldGenerateClient()` avec logique d'intervalle
- Créer les factory methods pour les événements

### 4. **SimulationModule.cpp - Interface module**
- Améliorer `update()` avec synchronisation temporelle
- Implémenter `getStateJson()` avec état complet
- Optimiser `getScheduledEvents()` pour performance
- Ajouter gestion d'erreurs et logging

## Prérequis techniques

### **Connaissances C++**
- ✅ **STL Containers** (`std::priority_queue`, `std::vector`, `std::queue`)
- ✅ **Foncteurs et lambdas** (comparateurs personnalisés)
- ✅ **Smart pointers** (`std::unique_ptr`)
- ✅ **Algorithmes STL** (`std::find_if`, `std::remove_if`)

### **APIs à maîtriser**
- `std::priority_queue` avec comparateur personnalisé
- `std::chrono` pour gestion du temps (optionnel)
- Conteneurs STL pour gestion efficace des événements
- Pattern Observer pour notification d'événements

### **Algorithmes et structures**
- File de priorité pour ordonnancement temporel
- Algorithmes de tri et recherche temporelle
- Gestion d'état de machine (running, paused, stopped)
- Pattern Command pour les événements

## Structure des fichiers
```
module/simulation/
├── include/
│   ├── SimulationModule.h    # Interface principale
│   ├── TimeManager.h         # Gestion du temps
│   ├── EventScheduler.h      # Planification événements
│   └── SimulationEngine.h    # Moteur de simulation
├── src/              # Implémentations (.cpp)
└── CMakeLists.txt    # Configuration build
```

## Logique métier

### **Gestion du temps**
- Temps discret (entiers) représentant les unités de simulation
- Progression linéaire contrôlable (pause/resume)
- Calcul de métriques temporelles (progress, remaining)

### **Système d'événements**
- Événements horodatés avec type et données JSON
- Planification future d'événements
- Extraction efficace des événements à traiter

### **Types d'événements**
- `client_arrival` : Arrivée d'un client
- `service_start` : Début de service
- `service_end` : Fin de service
- `client_leave` : Départ client impatient

## Exemple d'utilisation
```cpp
auto simModule = std::make_unique<SimulationModule>();
simModule->initialize(config);

// Planifier un événement
SimulationEvent event(125, "client_arrival", "{\"clientId\":42}");
simModule->scheduleEvent(event);

// Vérifier si des clients doivent arriver
bool shouldGenerate = simModule->shouldGenerateClient(currentTime, 5);
```