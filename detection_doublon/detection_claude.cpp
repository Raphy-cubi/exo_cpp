/*
Détection de doublons temporels.

Idée: regrouper les événements par (deviceId, code), puis pour chaque groupe
trier les timestamps et regarder uniquement les paires adjacentes.
Justification: si timestamps triés t1 <= t2 <= t3 et t3 - t1 <= maxDelay,
alors t2 - t1 <= maxDelay aussi → checker les voisins suffit.

Complexité: O(N log N) dans le pire cas (le tri par groupe domine),
au lieu de O(N log N) global + un parcours qui rate certains cas si on
ne trie pas par code (bug présent dans la version précédente qui ne triait
que par (deviceId, timestamp)).
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <cassert>

struct Event {
    std::string deviceId;
    int         timestamp;
    std::string code;
};

std::vector<std::string> detectRepeatedErrors(
    const std::vector<Event>& events,
    int maxDelay)
{
    if (events.size() < 2 || maxDelay < 0) return {};

    // deviceId -> code -> liste de timestamps
    std::unordered_map<std::string,
        std::unordered_map<std::string, std::vector<int>>> grouped;

    for (const auto& e : events) {
        grouped[e.deviceId][e.code].push_back(e.timestamp);
    }

    std::unordered_set<std::string> flagged;

    for (auto& [deviceId, codes] : grouped) {
        // Si déjà marqué, on peut sauter les autres codes de ce device.
        for (auto& [code, timestamps] : codes) {
            if (flagged.count(deviceId)) break;
            if (timestamps.size() < 2) continue;

            std::sort(timestamps.begin(), timestamps.end());
            for (size_t i = 1; i < timestamps.size(); ++i) {
                if (timestamps[i] - timestamps[i - 1] <= maxDelay) {
                    flagged.insert(deviceId);
                    break;
                }
            }
        }
    }

    return std::vector<std::string>(flagged.begin(), flagged.end());
}


// --------- Tests ---------
static bool contains(const std::vector<std::string>& v, const std::string& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}

int main() {
    // 1) Cas de l'énoncé
    {
        std::vector<Event> events = {
            {"M1", 10, "E42"},
            {"M2",  5, "E10"},
            {"M1", 18, "E42"},
            {"M1", 40, "E42"},
            {"M2", 20, "E10"},
            {"M3",  7, "E99"},
        };
        auto r = detectRepeatedErrors(events, 10);
        assert(r.size() == 1 && r[0] == "M1");
    }

    // 2) Égalité stricte sur la borne (écart == maxDelay)
    {
        std::vector<Event> events = {
            {"X", 0, "A"},
            {"X", 10, "A"},
        };
        assert(detectRepeatedErrors(events, 10).size() == 1); // <= maxDelay
        assert(detectRepeatedErrors(events,  9).empty());     // > maxDelay
    }

    // 3) Codes différents pour le même device → ne doit PAS déclencher
    {
        std::vector<Event> events = {
            {"X", 0, "A"},
            {"X", 1, "B"},
        };
        assert(detectRepeatedErrors(events, 100).empty());
    }

    // 4) Trois timestamps pour un même (device, code), seul le 1er et 3e sont proches
    //    Avec un tri par timestamp puis un check des voisins, on doit tout de même détecter.
    //    Ici écart 1↔2 = 50, 2↔3 = 50, 1↔3 = 100. maxDelay = 60 → seul un voisinage compte.
    {
        std::vector<Event> events = {
            {"X",   0, "A"},
            {"X",  50, "A"},
            {"X", 100, "A"},
        };
        assert(detectRepeatedErrors(events, 60).size() == 1);
        assert(detectRepeatedErrors(events, 40).empty());
    }

    // 5) Événements non triés en entrée
    {
        std::vector<Event> events = {
            {"M1", 100, "E"},
            {"M1",   5, "E"},
            {"M1",  12, "E"},
        };
        // après tri: 5,12,100 → 12-5=7 ≤ 10 → instable
        assert(detectRepeatedErrors(events, 10).size() == 1);
    }

    // 6) Plusieurs devices instables
    {
        std::vector<Event> events = {
            {"A", 0, "E"}, {"A", 1, "E"},
            {"B", 0, "E"}, {"B", 2, "E"},
            {"C", 0, "E"}, {"C", 100, "E"},
        };
        auto r = detectRepeatedErrors(events, 5);
        assert(r.size() == 2);
        assert(contains(r, "A"));
        assert(contains(r, "B"));
        assert(!contains(r, "C"));
    }

    // 7) Cas vide / un seul événement
    assert(detectRepeatedErrors({}, 10).empty());
    assert(detectRepeatedErrors({{"M", 0, "E"}}, 10).empty());

    // 8) Deux événements même timestamp même code → écart 0 ≤ maxDelay
    {
        std::vector<Event> events = {{"M", 5, "E"}, {"M", 5, "E"}};
        assert(detectRepeatedErrors(events, 0).size() == 1);
    }

    // 9) maxDelay négatif → entrée invalide, rien
    {
        std::vector<Event> events = {{"M", 0, "E"}, {"M", 1, "E"}};
        assert(detectRepeatedErrors(events, -1).empty());
    }

    std::cout << "Tous les tests sont OK." << std::endl;
    return 0;
}
