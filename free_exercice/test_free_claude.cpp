/*
Pre-test Free - version optimisée
Idée: indexer les annonces par titre (unordered_map) puis trier par prix
(multiset) afin que Buy trouve l'offre la moins chère acceptable en O(log n)
au lieu de scanner toute la liste.
*/

#include <iostream>
#include <string>
#include <unordered_map>
#include <set>
#include <cassert>

struct Listing {
    int      minPrice;
    std::string seller;

    // Tri par prix croissant, puis par vendeur pour rendre l'ordre stable
    // (sinon deux Listings de même prix seraient considérés équivalents).
    bool operator<(const Listing& o) const {
        if (minPrice != o.minPrice) return minPrice < o.minPrice;
        return seller < o.seller;
    }
};

class Marketplace {
public:
    void Sell(const std::string& userLogin,
              const std::string& itemTitle,
              int minPrice)
    {
        if (userLogin.empty() || itemTitle.empty() || minPrice < 0) return;
        listings_[itemTitle].insert({minPrice, userLogin});
    }

    // Renvoie true si l'achat a réussi (et retire l'article de la vente).
    bool Buy(const std::string& userLogin,
             const std::string& itemTitle,
             int maxPrice)
    {
        if (userLogin.empty() || itemTitle.empty() || maxPrice < 0) return false;

        auto it = listings_.find(itemTitle);
        if (it == listings_.end()) return false;

        auto& offers = it->second;

        // Parcours du moins cher au plus cher; on s'arrête dès qu'on dépasse maxPrice.
        // En général on consomme au plus 1 offre (celle de l'utilisateur) avant de trouver.
        for (auto sit = offers.begin(); sit != offers.end(); ++sit) {
            if (sit->minPrice > maxPrice) return false; // trié, inutile d'aller plus loin
            if (sit->seller == userLogin) continue;     // un acheteur ne peut pas acheter ses propres articles

            offers.erase(sit);
            if (offers.empty()) listings_.erase(it);    // on garde la map propre
            return true;
        }
        return false;
    }

private:
    std::unordered_map<std::string, std::multiset<Listing>> listings_;
};


// --------- Tests ---------
int main() {
    Marketplace m;

    // 1) Cas nominal
    m.Sell("alice", "jambon", 50);
    assert(m.Buy("bob", "jambon", 60) == true);

    // 2) Plus aucun "jambon" en vente
    assert(m.Buy("bob", "jambon", 60) == false);

    // 3) Prix demandé > maxPrice
    m.Sell("alice", "velo", 100);
    assert(m.Buy("bob", "velo", 50) == false);
    assert(m.Buy("bob", "velo", 100) == true); // borne incluse

    // 4) Un acheteur ne peut pas acheter ses propres articles
    m.Sell("alice", "stylo", 5);
    assert(m.Buy("alice", "stylo", 10) == false);
    assert(m.Buy("bob",   "stylo", 10) == true);

    // 5) Sensibilité à la casse
    m.Sell("alice", "Livre", 20);
    assert(m.Buy("bob", "livre", 30) == false);
    assert(m.Buy("bob", "Livre", 30) == true);

    // 6) Plusieurs vendeurs : on doit prendre le moins cher disponible
    m.Sell("alice",   "casque", 80);
    m.Sell("charlie", "casque", 40);
    m.Sell("dave",    "casque", 60);
    assert(m.Buy("bob", "casque", 50) == true); // achète celui de charlie (40)
    assert(m.Buy("bob", "casque", 50) == false); // 60 et 80 > 50
    assert(m.Buy("bob", "casque", 70) == true); // achète celui de dave (60)

    // 7) Le seul vendeur disponible est l'acheteur lui-même
    m.Sell("bob", "console", 200);
    assert(m.Buy("bob", "console", 300) == false);
    assert(m.Buy("eve", "console", 300) == true);

    // 8) Article inexistant
    assert(m.Buy("bob", "inexistant", 1000) == false);

    // 9) Entrées invalides
    m.Sell("", "x", 10);          // login vide -> ignoré
    m.Sell("alice", "", 10);      // titre vide -> ignoré
    m.Sell("alice", "y", -1);     // prix négatif -> ignoré
    assert(m.Buy("bob", "x", 100) == false);
    assert(m.Buy("bob", "y", 100) == false);

    std::cout << "Tous les tests sont OK." << std::endl;
    return 0;
}
