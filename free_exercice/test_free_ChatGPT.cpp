#include <cassert>
#include <iostream>
#include <map>
#include <set>
#include <string>

struct Offer {
    int sellerLogin;
    std::string itemTitle;
    int minPrice;
    int offerId;
};

struct OfferOrder {
    bool operator()(const Offer& left, const Offer& right) const {
        if (left.minPrice != right.minPrice) {
            return left.minPrice < right.minPrice;
        }
        return left.offerId < right.offerId;
    }
};

std::map<std::string, std::set<Offer, OfferOrder>> offersByTitle;
int nextOfferId = 1;

void Sell(int userLogin, const std::string& itemTitle, int minPrice) {
    offersByTitle[itemTitle].insert({
        userLogin,
        itemTitle,
        minPrice,
        nextOfferId++
    });
}

bool Buy(int userLogin, const std::string& itemTitle, int maxPrice) {
    auto titleIt = offersByTitle.find(itemTitle);

    if (titleIt == offersByTitle.end()) {
        return false;
    }

    auto& offers = titleIt->second;

    for (auto offerIt = offers.begin();
         offerIt != offers.end() && offerIt->minPrice <= maxPrice;
         ++offerIt) {
        if (offerIt->sellerLogin == userLogin) {
            continue;
        }

        offers.erase(offerIt);

        if (offers.empty()) {
            offersByTitle.erase(titleIt);
        }

        return true;
    }

    return false;
}

int main() {
    Sell(1, "velo", 100);
    Sell(2, "velo", 80);
    Sell(1, "stylo", 5);
    Sell(3, "Velo", 50);

    assert(Buy(4, "velo", 80) == true);
    assert(Buy(1, "velo", 120) == false);
    assert(Buy(4, "velo", 120) == true);
    assert(Buy(4, "velo", 120) == false);
    assert(Buy(4, "Velo", 50) == true);
    assert(Buy(1, "stylo", 5) == false);

    std::cout << "Tous les tests sont passes." << std::endl;
    return 0;
}
