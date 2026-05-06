/*
Détection de capteurs instables.

Un capteur est instable si, pour deux mesures consécutives en ordre
chronologique, |v[i+1] - v[i]| > threshold.

Idée: regrouper les mesures par sensorId, trier chaque groupe par
timestamp, et parcourir les paires adjacentes. Dès qu'on trouve un
écart > threshold, on marque le capteur et on passe au suivant.

Complexité: O(N log N) dominée par les tris par groupe.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <cmath>
#include <string>
#include <cassert>

struct Measurement {
    std::string sensorId;
    int         timestamp;
    double      value;
};

std::vector<std::string> detectUnstableSensors(
    const std::vector<Measurement>& measurements,
    double threshold)
{
    if (measurements.size() < 2) return {};

    // sensorId -> liste de (timestamp, value)
    std::unordered_map<std::string, std::vector<std::pair<int, double>>> grouped;
    for (const auto& m : measurements) {
        grouped[m.sensorId].emplace_back(m.timestamp, m.value);
    }

    std::vector<std::string> result;
    for (auto& [sensorId, samples] : grouped) {
        if (samples.size() < 2) continue; // un seul point => pas d'écart possible

        std::sort(samples.begin(), samples.end(),
                  [](const auto& a, const auto& b) { return a.first < b.first; });

        for (size_t i = 1; i < samples.size(); ++i) {
            if (std::abs(samples[i].second - samples[i - 1].second) > threshold) {
                result.push_back(sensorId);
                break; // pas de doublon dans le résultat
            }
        }
    }

    return result;
}


// --------- Tests ---------
static bool contains(const std::vector<std::string>& v, const std::string& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}

int main() {
    // 1) Cas de l'énoncé
    {
        std::vector<Measurement> data = {
            {"A", 10, 20.0},
            {"B",  5, 12.0},
            {"A", 20, 25.5},
            {"B", 15, 12.3},
            {"A", 30, 40.0},
        };
        auto r = detectUnstableSensors(data, 10.0);
        assert(r.size() == 1 && r[0] == "A");
    }

    // 2) Borne stricte: écart EXACTEMENT égal à threshold => stable
    {
        std::vector<Measurement> data = {
            {"X", 0, 0.0},
            {"X", 1, 10.0},
        };
        assert(detectUnstableSensors(data, 10.0).empty());
        assert(detectUnstableSensors(data,  9.999).size() == 1);
    }

    // 3) Mesures non triées en entrée → on doit trier par timestamp
    {
        std::vector<Measurement> data = {
            {"X", 30, 100.0},
            {"X", 10,   0.0},
            {"X", 20,   1.0},
        };
        // après tri: (10,0), (20,1), (30,100) → écart 1 puis 99 > 5
        assert(detectUnstableSensors(data, 5.0).size() == 1);
    }

    // 4) Capteur avec une seule mesure → jamais instable
    {
        std::vector<Measurement> data = {{"A", 0, 1000.0}};
        assert(detectUnstableSensors(data, 0.1).empty());
    }

    // 5) Plusieurs capteurs instables, pas de doublons dans le résultat
    {
        std::vector<Measurement> data = {
            {"A", 0, 0.0}, {"A", 1, 100.0}, {"A", 2, 200.0},
            {"B", 0, 0.0}, {"B", 1, 0.5},
            {"C", 0, 0.0}, {"C", 1, 50.0},
        };
        auto r = detectUnstableSensors(data, 10.0);
        assert(r.size() == 2);
        assert(contains(r, "A"));
        assert(contains(r, "C"));
        assert(!contains(r, "B"));
    }

    // 6) Écart négatif (valeur qui chute) → on prend la valeur absolue
    {
        std::vector<Measurement> data = {
            {"X", 0, 100.0},
            {"X", 1,   0.0},
        };
        assert(detectUnstableSensors(data, 10.0).size() == 1);
    }

    // 7) Vide
    assert(detectUnstableSensors({}, 1.0).empty());

    // 8) Threshold = 0 → la moindre variation est instable
    {
        std::vector<Measurement> data = {{"X", 0, 1.0}, {"X", 1, 1.0001}};
        assert(detectUnstableSensors(data, 0.0).size() == 1);
    }

    std::cout << "Tous les tests sont OK." << std::endl;
    return 0;
}
