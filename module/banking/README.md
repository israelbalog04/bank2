# Banking Module - Équipe 1

## Mission
Gérer l'infrastructure bancaire : caissiers, files d'attente, affectation des clients.

## À compléter

### 1. **Méthodes manquantes dans `BankingModule.cpp`**
- Implémenter `processEvent()` pour traiter les événements JSON
- Améliorer `getStateJson()` pour retourner du JSON valide
- Optimiser la logique d'affectation des clients aux caissiers

### 2. **Fonctionnalités dans `Bank.cpp`**  
- Implémenter `toString()` pour retourner l'état JSON de la banque
- Ajouter la gestion des statistiques (clients servis par caissier)
- Optimiser `getCompletedServices()` pour éviter les doublons

### 3. **Améliorations dans `Queue.cpp`**
- Implémenter `toString()` avec format JSON
- Optimiser `getPriorityClient()` (actuellement O(n))
- Ajouter des méthodes pour les statistiques de file d'attente

### 4. **Système de logs dans `Cashier.cpp`**
- Implémenter `toString()` avec informations détaillées
- Ajouter tracking des temps de service par caissier
- Gérer les changements d'état (libre → occupé → libre)

## Prérequis techniques

### **Connaissances C++**
- ✅ **Pointeurs intelligents** (`std::unique_ptr`, `std::shared_ptr`)
- ✅ **Conteneurs STL** (`std::vector`, `std::deque`)
- ✅ **Héritage et polymorphisme** (interfaces virtuelles)
- ✅ **Gestion mémoire** (RAII, destructeurs)

### **APIs à maîtriser**
- `std::deque` pour la file d'attente FIFO
- `std::vector` pour la liste des caissiers
- `std::find_if` pour recherche des clients prioritaires
- Sérialisation JSON simple (ou utiliser une lib comme nlohmann/json)

### **Logique métier**
- Algorithmes de files d'attente avec priorité
- Gestion des états des caissiers (libre/occupé/service terminé)
- Système de patience des clients
- Affectation optimale clients → caissiers

## Structure des fichiers
```
module/banking/
├── include/           # Headers (.h)
├── src/              # Implémentations (.cpp)  
└── CMakeLists.txt    # Configuration build
```

## Compilation
```bash
cd module/banking
mkdir build && cd build
cmake ..
make
```