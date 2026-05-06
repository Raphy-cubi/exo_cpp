
/*
Pre-test Free
Raphaël LAMY
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Item
{
public:
    Item(int userId, std::string itemTitle, int minPrice) : itemTitle_(itemTitle), minPrice_(minPrice), userId_(userId){};
    int getUserId(){
        return userId_;
    }; 
    std::string getItemTitle(){
        return itemTitle_;
    }
    int getMinPrice(){
        return minPrice_;
    }

    bool operator==(const Item& a) const
    {
    return userId_ == a.userId_
        && itemTitle_ == a.itemTitle_
        && minPrice_ == a.minPrice_;
    }

private:
    int userId_;
    std::string itemTitle_;
    int minPrice_;
};

int MyID = 0;

std::vector<Item> listOfItems;

void Sell(int userLogin, std::string itemTitle, int minPrice)
{
    if (userLogin < 0 || minPrice <= 0){
        cout << "User Login ou Prix minimum négatif" << endl;
        return;
    }
    listOfItems.push_back({userLogin, itemTitle, minPrice});
};
Item* Buy(int userLogin, std::string itemTitle, int maxPrice)
{

    for (auto &list : listOfItems)
    {
        if (userLogin < 0 || maxPrice <= 0){
            cout << "User Login ou Prix minimum négatif" << endl;

            return nullptr;
        }
        if (list.getUserId() != userLogin &&
            list.getItemTitle() == itemTitle &&
            list.getMinPrice() < maxPrice )
            {
                return &list;
            }
    }
    return nullptr;
};

int main (void) {

    listOfItems.push_back({1, "jambon", 50});
    listOfItems.push_back({0, "jambon", 50});
    listOfItems.push_back({2, "velo", 30});
    listOfItems.push_back({3, "stylo", 50});

    Item *myItem = Buy(0, "jambon", 60);


    if (myItem != nullptr){
        auto index = find(listOfItems.begin(), listOfItems.end(), *myItem);
        cout << "J'achete du " << myItem->getItemTitle() << endl;
        listOfItems.erase(index);
    }
    else {
        cout << "Pas d'achat" << endl;
    }

    Sell(0, "poulet", 20);

    cout << "Objets en vente :" << endl; 
    for (auto list : listOfItems){
        cout << list.getUserId() << " : " << list.getItemTitle() << " pour " << list.getMinPrice() << " euros" << endl;
    }
    return 0;
}

