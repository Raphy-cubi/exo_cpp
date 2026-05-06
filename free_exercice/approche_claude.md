# Approche - Mini-plateforme de revente (Sell / Buy)

## Structure de données

```cpp
std::unordered_map<std::string, std::multiset<Listing>> listings_;
//   ^ titre              ^ offres triées par prix croissant
```

- **`unordered_map` indexée par titre** → lookup en O(1) amorti.
- **`multiset` trié par prix** pour chaque titre → trouver l'offre la moins chère acceptable se fait en O(log n), et on s'arrête dès qu'on dépasse `maxPrice`.
- Le `multiset` est ordonné par `(minPrice, seller)` pour rester stable quand deux vendeurs proposent le même prix.

## Complexités

| Opération | Complexité |
|-----------|------------|
| `Sell` | O(log k), k = nombre d'offres pour ce titre |
| `Buy` (cas typique) | O(log k) |
| `Buy` (pire cas, toutes les offres appartiennent au buyer) | O(k) |

## Algorithme de `Buy`

1. Lookup O(1) du titre dans la map.
2. Itération du moins cher au plus cher dans le multiset.
3. Arrêt anticipé dès que `minPrice > maxPrice` (le multiset est trié → inutile d'aller plus loin).
4. On saute les offres dont le vendeur est le buyer lui-même.
5. À la première offre valide : `erase`, et nettoyage de l'entrée map si vide.

## Cas limites couverts par les tests

- Borne incluse (`maxPrice == minPrice` → achat OK).
- Buyer = seller → refus.
- Sensibilité à la casse (`"Livre"` ≠ `"livre"`).
- Plusieurs vendeurs : la moins chère gagne.
- Seul vendeur dispo = buyer lui-même → refus.
- Article inexistant.
- Entrées invalides (chaînes vides, prix négatifs) → ignorées silencieusement.

## Choix de design

- **Encapsulation dans une classe** plutôt qu'avec des globales : testable, pas de risque de pollution entre tests, prêt à devenir thread-safe (un mutex suffirait).
- **`Buy` retourne `bool` et consomme l'article** plutôt que de retourner un pointeur que l'appelant doit lui-même retirer. Évite deux pièges :
  - L'article reste en vente si l'appelant oublie le `erase`.
  - Le pointeur peut être invalidé par un `Sell` ultérieur (réallocation).
- **`int` pour les prix** : pour de l'argent réel on utiliserait des centimes (entiers) plutôt qu'un `double` pour éviter les imprécisions flottantes.
