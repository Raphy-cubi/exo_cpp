# Exercice C++ - Détection de doublons temporels

## Objectif

On reçoit une liste d'événements produits par différents équipements industriels.

L'objectif est d'identifier les équipements pour lesquels un même code d'erreur apparaît au moins deux fois dans un intervalle de temps inférieur ou égal à une durée maximale donnée.

## Structure des données

Chaque événement est représenté par la structure suivante :

```cpp
struct Event {
    std::string deviceId;
    int timestamp;
    std::string code;
};
```

## Fonction à écrire

Écrire la fonction suivante :

```cpp
std::vector<std::string> detectRepeatedErrors(
    const std::vector<Event>& events,
    int maxDelay
);
```

La fonction doit retourner la liste des `deviceId` pour lesquels le même `code` d'erreur apparaît au moins deux fois avec un écart de temps inférieur ou égal à `maxDelay`.

## Contraintes

- Les événements ne sont pas forcément triés.
- Plusieurs équipements peuvent être présents.
- Un équipement peut avoir plusieurs codes d'erreur différents.
- Le résultat ne doit pas contenir de doublons.
- L'ordre du résultat n'a pas d'importance.

## Exemple

```cpp
std::vector<Event> events = {
    {"M1", 10, "E42"},
    {"M2", 5,  "E10"},
    {"M1", 18, "E42"},
    {"M1", 40, "E42"},
    {"M2", 20, "E10"},
    {"M3", 7,  "E99"}
};

auto result = detectRepeatedErrors(events, 10);
```

Résultat attendu :

```cpp
{"M1"}
```

## Explication

Pour l'équipement `M1`, le code d'erreur `"E42"` apparaît aux timestamps `10` et `18`.

L'écart est donc de `8`, ce qui est inférieur ou égal à `10`.
