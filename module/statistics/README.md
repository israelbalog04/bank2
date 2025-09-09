# Statistics Module - Équipe 4

## Mission
Collecter, calculer et rapporter les statistiques de performance de la simulation bancaire.

## À compléter

### 1. **StatisticManager.cpp - Gestionnaire de statistiques**
- Implémenter `addServedClient()` avec validation et calcul des temps
- Implémenter `recordOccupation()` avec accumulation temporelle
- Implémenter les méthodes de calcul statistique (moyennes, taux)
- Optimiser `calculateCurrentStatistics()` pour performance

### 2. **Metrics.cpp - Système de métriques**
- Implémenter toutes les méthodes statistiques (moyenne, médiane, écart-type)
- Implémenter les constructeurs des classes spécialisées
- Ajouter validation des données et gestion d'erreurs
- Optimiser les calculs avec mise en cache

### 3. **Reporter.cpp - Générateur de rapports**
- Implémenter tous les formats de rapport (Console, JSON, CSV, HTML)
- Implémenter `saveReport()` avec gestion des fichiers
- Créer les méthodes de formatage (pourcentages, temps, nombres)
- Ajouter templates de rapports attractifs

### 4. **StatisticsModule.cpp - Interface principale**
- Améliorer `processEvent()` pour traiter les événements statistiques
- Enrichir `getStateJson()` avec statistiques en temps réel
- Optimiser la collecte de données pour éviter les doublons
- Ajouter système de seuils et d'alertes

## Prérequis techniques

### **Connaissances C++**
- ✅ **Algorithmes statistiques** (moyenne, médiane, écart-type, percentiles)
- ✅ **Manipulation de fichiers** (`std::fstream`, `std::ofstream`)
- ✅ **Formatage de chaînes** (`std::ostringstream`, `std::setprecision`)
- ✅ **Containers STL** (`std::vector`, `std::accumulate`)

### **Mathématiques**
- Statistiques descriptives (moyenne, variance, écart-type)
- Calcul de pourcentages et de taux
- Gestion des données temporelles cumulatives
- Métriques de performance (temps d'attente, taux d'occupation)

### **APIs à maîtriser**
- `<algorithm>` : `std::accumulate`, `std::min_element`, `std::max_element`
- `<numeric>` : calculs mathématiques
- `<iomanip>` : formatage de sortie (précision, largeur)
- `<fstream>` : écriture de fichiers pour rapports

## Structure des fichiers
```
module/statistics/
├── include/
│   ├── StatisticsModule.h    # Interface principale
│   ├── StatisticManager.h    # Collecteur de données
│   ├── Metrics.h            # Calculs statistiques
│   └── Reporter.h           # Génération de rapports
├── src/              # Implémentations (.cpp)
└── CMakeLists.txt    # Configuration build
```

## Métriques clés à calculer

### **Métriques client**
- Temps d'attente moyen/médian/max
- Temps de service moyen/médian/max
- Taux de satisfaction (servis/total)
- Distribution des types de clients (VIP vs normal)

### **Métriques caissier**
- Taux d'occupation moyen par caissier
- Temps d'inactivité total
- Nombre de clients servis par caissier
- Efficacité relative des caissiers

### **Métriques système**
- Longueur moyenne/max de la file d'attente
- Débit de clients (clients/heure)
- Utilisation globale du système
- Pics de charge et périodes creuses

## Formats de rapport

### **Console (par défaut)**
```
########## Simulation Results ###########
Simulation Duration : 1000
Served clients      : 141 (70.5%)
Average waiting time: 5.26 units
Average service time: 14.72 units
Cashier occupation  : 69.47%
```

### **JSON (pour intégration)**
```json
{
  "duration": 1000,
  "clients": {
    "total": 200,
    "served": 141,
    "satisfaction": 70.5
  },
  "times": {
    "avgWaiting": 5.26,
    "avgService": 14.72
  }
}
```

### **CSV (pour analyse)**
```csv
Metric,Value,Unit
Duration,1000,time_units
Served,141,clients
Satisfaction,70.5,percent
```

## Exemple d'utilisation
```cpp
auto statsModule = std::make_unique<StatisticsModule>();
statsModule->initialize(config);

// Enregistrer un client servi
statsModule->recordClientServed(client, waitTime, serviceTime);

// Générer rapport final
std::string report = statsModule->generateReport();
```