#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <string>

using namespace std;

struct Event {
    std::string deviceId;
    int timestamp;
    std::string code;
};

std::vector<std::string> detectRepeatedErrors( const std::vector<Event>& events, int maxDelay)
{
    std::vector<Event> sortedErrors = events;

    std::sort(sortedErrors.begin(), sortedErrors.end(), [](const Event& a, const Event& b){
                    if (a.deviceId == b.deviceId)
                    {
                        return a.timestamp < b.timestamp;
                    }
                    return a.deviceId < b.deviceId;
                }
         );

    std::unordered_set<string> errors;

    for ( int i = 0; i < sortedErrors.size() - 1 ; i++ ){
        if (sortedErrors[i].deviceId == sortedErrors[i+1].deviceId &&
            sortedErrors[i].code == sortedErrors[i+1].code &&
                                        (abs(sortedErrors[i].timestamp - sortedErrors[i+1].timestamp) <= maxDelay))
        {
            errors.insert(sortedErrors[i].deviceId);
        }
    }

    return std::vector<std::string>(
        errors.begin(),
        errors.end());
};

int main()
{
    cout << "Start Programm" << endl;
    std::vector<Event> events = {   {"M1", 10, "E42"},
                                    {"M2", 5,  "E10"},
                                    {"M1", 18, "E42"},
                                    {"M1", 40, "E42"},
                                    {"M2", 20, "E10"},
                                    {"M3", 7,  "E99"}};

auto result = detectRepeatedErrors(events, 10);

for (const std::string& deviceId : result)
{
    cout << deviceId << endl;
}

}
