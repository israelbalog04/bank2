# Client Module - Équipe 2

## Mission
Gérer la hiérarchie des clients et leurs opérations bancaires.

## À compléter

### 1. **Implémentations manquantes dans les classes Client**

#### `AbstractClient.cpp`
- Implémenter le constructeur avec validation des paramètres
- Implémenter `reducePatience()` avec logique des opérations urgentes
- Implémenter `isPatient()` avec règles métier
- Implémenter `toClientData()` pour conversion
- Implémenter `toString()` avec format lisible

#### `Client.cpp` et `VIPClient.cpp`  
- Implémenter les constructeurs spécifiques
- Implémenter `toString()` avec indicateurs de priorité
- Ajouter logique spécifique aux types de clients

### 2. **Système d'opérations dans `Operations.cpp`**
- Implémenter constructeurs avec validation des temps
- Implémenter `getDescription()` pour chaque type d'opération
- Implémenter `toString()` avec détails de l'opération
- Ajouter logique métier spécifique (urgence, temps)

### 3. **Factory Pattern dans `ClientModule.cpp`**
- Améliorer `generateRandomClient()` avec factory pattern
- Optimiser la génération aléatoire (distribution uniforme)
- Ajouter validation des clients générés
- Implémenter `processEvent()` pour création à la demande

### 4. **Système de sérialisation**
- Implémenter conversion `AbstractClient` ↔ `ClientData`
- Ajouter support JSON pour persistance
- Créer des builders pour types complexes de clients
- Gérer les cas d'erreur et validation

## Prérequis techniques

### **Connaissances C++**
- ✅ **Héritage et polymorphisme** (`virtual`, `override`, classes abstraites)
- ✅ **Smart pointers** (`std::unique_ptr` pour operations)
- ✅ **Factory Pattern** (création d'objets dynamiques)
- ✅ **Générateurs aléatoires** (`std::random`, distributions)

### **APIs à maîtriser**
- `std::mt19937` pour génération aléatoire de qualité
- `std::uniform_int_distribution` et `std::uniform_real_distribution`
- `std::make_unique` pour création d'objets
- Pattern RAII pour gestion automatique de la mémoire

### **Logique métier**
- Règles de priorité des clients VIP
- Logique d'urgence des opérations (withdraw, transfer = urgent)
- Système de patience avec exceptions pour opérations urgentes
- Génération équilibrée des types de clients et opérations

## Structure des fichiers
```
module/client/
├── include/           # Headers (.h)
│   ├── ClientModule.h       # Interface principale
│   ├── AbstractClient.h     # Classe de base
│   ├── Client.h            # Client normal
│   ├── VIPClient.h         # Client prioritaire
│   ├── AbstractOperation.h # Opération de base
│   └── Operations.h        # Types d'opérations
├── src/              # Implémentations (.cpp)
└── CMakeLists.txt    # Configuration build
```

## Exemple d'utilisation
```cpp
auto clientModule = std::make_unique<ClientModule>();
clientModule->initialize(config);

// Générer un client aléatoire
auto clientData = clientModule->generateRandomClient(currentTime);

// Vérifier si c'est un VIP
bool isVIP = clientData.isPriority;
```