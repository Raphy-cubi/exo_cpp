#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Event {
    std::string deviceId;
    int timestamp;
    std::string code;
};

std::vector<std::string> detectRepeatedErrors(
    const std::vector<Event>& events,
    int maxDelay
) {
    std::map<std::pair<std::string, std::string>, std::vector<int>> timestampsByError;

    for (const Event& event : events) {
        timestampsByError[{event.deviceId, event.code}].push_back(event.timestamp);
    }

    std::set<std::string> repeatedDevices;

    for (auto& [deviceAndCode, timestamps] : timestampsByError) {
        std::sort(timestamps.begin(), timestamps.end());

        for (std::size_t i = 1; i < timestamps.size(); ++i) {
            if (timestamps[i] - timestamps[i - 1] <= maxDelay) {
                repeatedDevices.insert(deviceAndCode.first);
                break;
            }
        }
    }

    return {
        repeatedDevices.begin(),
        repeatedDevices.end()
    };
}

bool sameResult(std::vector<std::string> result, std::vector<std::string> expected) {
    std::sort(result.begin(), result.end());
    std::sort(expected.begin(), expected.end());
    return result == expected;
}

int main() {
    std::vector<Event> events = {
        {"M1", 10, "E42"},
        {"M2", 5,  "E10"},
        {"M1", 18, "E42"},
        {"M1", 40, "E42"},
        {"M2", 20, "E10"},
        {"M3", 7,  "E99"}
    };

    assert(sameResult(detectRepeatedErrors(events, 10), {"M1"}));

    std::vector<Event> unsortedEvents = {
        {"A", 30, "X"},
        {"A", 10, "X"},
        {"A", 15, "Y"},
        {"A", 20, "X"},
        {"B", 100, "Z"},
        {"B", 106, "Z"},
        {"C", 1, "K"}
    };

    assert(sameResult(detectRepeatedErrors(unsortedEvents, 10), {"A", "B"}));
    assert(sameResult(detectRepeatedErrors(unsortedEvents, 5), {}));
    assert(sameResult(detectRepeatedErrors({}, 10), {}));

    std::cout << "Tous les tests sont passes." << std::endl;
    return 0;
}
