# Assignments pour équipes de développement C++

## 🏦 Équipe 1: Banking Module
**Branche**: `module/banking`
**Répertoire**: `module/banking/`

### Mission
Gérer l'infrastructure bancaire : caissiers, files d'attente, affectation des clients.

### Fichiers fournis (PRÊTS)
- ✅ `include/` : Tous les headers (.h)
- ✅ `src/BankingModule.cpp` : Interface complète
- ✅ `CMakeLists.txt` : Configuration build
- ✅ `README.md` : Instructions détaillées

### À IMPLÉMENTER
- `src/Bank.cpp` : Méthode `toString()` JSON
- `src/Cashier.cpp` : Méthode `toString()` et logs
- `src/Queue.cpp` : Méthode `toString()` et optimisations

---

## 👥 Équipe 2: Client Module  
**Branche**: `module/client`
**Répertoire**: `module/client/`

### Mission
Gérer la hiérarchie des clients et leurs opérations bancaires.

### Fichiers fournis (PRÊTS)
- ✅ `include/` : Tous les headers (.h)
- ✅ `src/ClientModule.cpp` : Interface complète  
- ✅ `CMakeLists.txt` : Configuration build
- ✅ `README.md` : Instructions détaillées

### À IMPLÉMENTER
- `src/AbstractClient.cpp` : Classe de base complète
- `src/Client.cpp` et `src/VIPClient.cpp` : Implémentations spécialisées
- `src/AbstractOperation.cpp` et `src/Operations.cpp` : Système d'opérations

---

## ⚙️ Équipe 3: Simulation Module
**Branche**: `module/simulation`  
**Répertoire**: `module/simulation/`

### Mission
Développer le moteur temporel et le système d'événements.

### Fichiers fournis (PRÊTS)
- ✅ `include/` : Tous les headers (.h)
- ✅ `src/SimulationModule.cpp` : Interface complète
- ✅ `CMakeLists.txt` : Configuration build  
- ✅ `README.md` : Instructions détaillées

### À IMPLÉMENTER
- `src/TimeManager.cpp` : Gestionnaire de temps
- `src/EventScheduler.cpp` : Planificateur d'événements
- `src/SimulationEngine.cpp` : Moteur principal

---

## 📊 Équipe 4: Statistics Module
**Branche**: `module/statistics`
**Répertoire**: `module/statistics/`  

### Mission
Collecter, calculer et rapporter les statistiques de performance.

### Fichiers fournis (PRÊTS)
- ✅ `include/` : Tous les headers (.h)
- ✅ `src/StatisticsModule.cpp` : Interface complète
- ✅ `CMakeLists.txt` : Configuration build
- ✅ `README.md` : Instructions détaillées

### À IMPLÉMENTER
- `src/StatisticManager.cpp` : Collecteur de statistiques
- `src/Metrics.cpp` : Calculs mathématiques
- `src/Reporter.cpp` : Générateur de rapports

---

## 🚀 Instructions de démarrage

### 1. Cloner et créer sa branche
```bash
git clone <repo-url>
cd cpp-bank
git checkout -b module/[nom-module]  # banking, client, simulation, ou statistics
```

### 2. Naviguer vers son module
```bash
cd module/[nom-module]
ls -la  # Vérifier les fichiers fournis
```

### 3. Lire la documentation
```bash
cat README.md  # Instructions spécifiques à votre équipe
```

### 4. Compiler et tester
```bash
mkdir build && cd build
cmake ..
make
```

### 5. Développer les fichiers manquants
- Consultez `README.md` de votre module
- Implémentez les méthodes marquées `// TODO`
- Respectez les interfaces définies dans `common/`

---

## 📁 Structure complète du projet

```
cpp-bank/
├── common/                    # PARTAGÉ - Interfaces communes
│   ├── DataStructures.h       ✅ FOURNI
│   └── ModuleInterface.h      ✅ FOURNI
├── module/banking/            # ÉQUIPE 1
├── module/client/             # ÉQUIPE 2  
├── module/simulation/         # ÉQUIPE 3
├── module/statistics/         # ÉQUIPE 4
├── main.cpp                   ✅ FOURNI - Point d'entrée
├── CMakeLists.txt            ✅ FOURNI - Build principal
└── README.md                 ✅ FOURNI - Doc générale
```

## 🎯 Objectifs

- **Aucune dépendance** entre équipes
- **Développement parallèle** immédiat  
- **Interfaces standardisées** dans `common/`
- **Tests individuels** par module
- **Intégration finale** via `main.cpp`

Chaque équipe peut **commencer immédiatement** le développement de son module !