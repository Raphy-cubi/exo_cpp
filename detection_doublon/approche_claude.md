# Approche - Détection de doublons temporels

## Structure de données

```cpp
std::unordered_map<std::string,
    std::unordered_map<std::string, std::vector<int>>> grouped;
//   ^ deviceId       ^ code         ^ timestamps
```

Regroupement à deux niveaux : `deviceId` puis `code`. Pour chaque couple `(device, code)` on accumule la liste des timestamps, puis on la trie et on regarde les paires adjacentes.

## Algorithme

1. **Bucket** : un seul passage sur `events` pour remplir la map (O(N)).
2. **Pour chaque groupe `(device, code)`** :
   - Si le device est déjà marqué, on saute (early-exit).
   - Si la liste a moins de 2 timestamps, on saute.
   - Tri de la liste de timestamps (O(k log k)).
   - Parcours des paires adjacentes : si `t[i] - t[i-1] <= maxDelay`, le device est marqué.

## Pourquoi seulement les paires adjacentes ?

Une fois les timestamps triés, si trois timestamps `t1 <= t2 <= t3` vérifient `t3 - t1 <= maxDelay`, alors **forcément** `t2 - t1 <= maxDelay` aussi. Donc s'il existe une paire (non adjacente) dans l'intervalle, la paire adjacente la plus proche l'est aussi. **Checker les voisins suffit.**

## Complexités

| Étape | Coût |
|-------|------|
| Regroupement | O(N) |
| Tri par groupe | Σ O(k log k) ≤ O(N log N) |
| Détection | O(N) |
| **Total** | **O(N log N)** |

## Cas limites couverts par les tests

- Cas de l'énoncé.
- Borne incluse (écart == `maxDelay` → marqué).
- Codes différents pour le même device → pas marqué.
- Trois timestamps avec seulement 1↔2 et 2↔3 dans le délai (le 1↔3 hors délai).
- Événements non triés en entrée.
- Plusieurs devices instables.
- Entrée vide ou un seul événement.
- Deux événements au même timestamp (écart 0).
- `maxDelay < 0` → entrée invalide, retour vide.

## Différence avec l'approche "tri global"

On pourrait trier tout `events` une fois par `(deviceId, code, timestamp)` et faire un seul passage. Même complexité asymptotique mais :
- Le regroupement par hash map est plus naturel à lire.
- Permet l'early-exit : dès qu'un device est marqué, on saute tous ses autres codes.
- Évite le piège classique : si on trie par `(deviceId, timestamp)` sans inclure le `code`, on rate les répétitions quand les codes sont entrelacés dans le temps.
