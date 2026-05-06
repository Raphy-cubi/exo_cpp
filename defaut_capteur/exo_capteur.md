Exercice C++ de trente minutes, pré test pour filtrer les candidats :

Exercice C++ — Gestion de capteurs

On souhaite traiter une liste de mesures issues de capteurs industriels.

Chaque mesure est représentée par :

struct Measurement {
    std::string sensorId;
    int timestamp;
    double value;
};

Écrire une fonction :

std::vector<std::string> detectUnstableSensors(
    const std::vector<Measurement>& measurements,
    double threshold
);

La fonction doit retourner la liste des sensorId considérés comme instables.

Un capteur est instable si, pour au moins deux mesures consécutives de ce même capteur dans l’ordre chronologique, l’écart absolu entre les deux valeurs est strictement supérieur à threshold.

Contraintes :

Les mesures ne sont pas forcément triées.
Plusieurs capteurs peuvent être présents.
Un même capteur peut avoir une seule mesure.
Le résultat ne doit pas contenir de doublons.
L’ordre du résultat n’a pas d’importance.

Exemple :

std::vector<Measurement> data = {
    {"A", 10, 20.0},
    {"B", 5,  12.0},
    {"A", 20, 25.5},
    {"B", 15, 12.3},
    {"A", 30, 40.0}
};

auto result = detectUnstableSensors(data, 10.0);

Résultat attendu :

{"A"}

Car pour le capteur A, l’écart entre 25.5 et 40.0 vaut 14.5, ce qui est supérieur à 10.0.