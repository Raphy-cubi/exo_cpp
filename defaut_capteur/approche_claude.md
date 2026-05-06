# Approche - Détection de capteurs instables

## Lecture de l'énoncé

Un capteur est instable si **deux mesures consécutives en ordre chronologique** présentent un écart **absolu strictement supérieur** à `threshold`. Le mot important est **écart** : on compare `|v[i+1] - v[i]|` à `threshold`, **pas** la valeur brute `v[i]` à `threshold`.

## Structure de données

```cpp
std::unordered_map<std::string, std::vector<std::pair<int, double>>> grouped;
//   ^ sensorId               ^ liste de (timestamp, value)
```

## Algorithme

1. **Bucket** : un passage sur `measurements` pour remplir la map (O(N)).
2. **Pour chaque capteur** :
   - Si moins de 2 mesures, on saute (pas d'écart possible).
   - Tri par timestamp (l'énoncé précise "ordre chronologique" et les mesures ne sont pas forcément triées).
   - Parcours des paires adjacentes : si `|v[i] - v[i-1]| > threshold`, on ajoute le capteur au résultat et on `break` (pas de doublon dans le résultat).

## Complexités

| Étape | Coût |
|-------|------|
| Regroupement | O(N) |
| Tri par capteur | Σ O(k log k) ≤ O(N log N) |
| Détection | O(N) |
| **Total** | **O(N log N)** |

## Cas limites couverts par les tests

- Cas de l'énoncé.
- Borne stricte : écart **exactement** égal à `threshold` → stable (l'énoncé dit "strictement supérieur").
- Mesures non triées en entrée → on doit trier par timestamp avant de comparer.
- Capteur avec une seule mesure → jamais instable.
- Plusieurs capteurs instables, pas de doublons dans le résultat.
- Valeur qui chute (écart négatif) → `std::abs` indispensable.
- Liste vide.
- `threshold = 0` → la moindre variation rend instable.

## Pièges à éviter

- **Comparer la valeur brute au threshold** au lieu de l'écart entre mesures consécutives. C'est un contresens complet par rapport à l'énoncé.
- **Oublier le tri par timestamp** : "consécutives en ordre chronologique" ≠ "consécutives dans le tableau d'entrée".
- **Oublier `std::abs`** : un capteur qui chute brusquement (ex. 100 → 0) doit aussi être marqué.
- **Mauvais usage de `std::unique`** : `unique` ne supprime pas les doublons, il les déplace en fin et renvoie un itérateur. Il faut faire `v.erase(std::unique(v.begin(), v.end()), v.end())` (avec les **deux** itérateurs). Mais ici, le `break` après détection suffit : pas besoin de dédoublonner après coup.
