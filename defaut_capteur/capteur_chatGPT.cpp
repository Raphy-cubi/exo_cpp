#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <cmath>

struct Measurement {
    std::string sensorId;
    int timestamp;
    double value;
};

std::vector<std::string> detectUnstableSensors(
    const std::vector<Measurement>& measurements,
    double threshold
) {
    std::vector<Measurement> sortedMeasurements = measurements;

    std::sort(sortedMeasurements.begin(), sortedMeasurements.end(),
        [](const Measurement& a, const Measurement& b) {
            if (a.sensorId == b.sensorId) {
                return a.timestamp < b.timestamp;
            }
            return a.sensorId < b.sensorId;
        });

    std::unordered_set<std::string> unstableSensors;

    for (size_t i = 1; i < sortedMeasurements.size(); ++i) {
        const Measurement& previous = sortedMeasurements[i - 1];
        const Measurement& current = sortedMeasurements[i];

        if (previous.sensorId == current.sensorId) {
            double diff = std::abs(current.value - previous.value);

            if (diff > threshold) {
                unstableSensors.insert(current.sensorId);
            }
        }
    }

    return std::vector<std::string>(
        unstableSensors.begin(),
        unstableSensors.end()
    );
}