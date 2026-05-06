#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Measurement {
    std::string sensorId;
    int timestamp;
    double value;
};

std::vector<std::string> detectUnstableSensors( const std::vector<Measurement>& measurements, double threshold )
{   

    std::vector<std::string> memoryId;
    std::vector<std::string> badId;

    for (int i = 0 ; i < measurements.size() ; i++)
    {
        if(measurements[i].value > threshold)
        {
            cout << "measurement labeled " << measurements[i].sensorId << " > " << threshold << endl;

            if (memoryId.size() == 0)
            {
                memoryId.push_back(measurements[i].sensorId);
            }
            else{
                for (int j = 0 ; j < memoryId.size() ; j++)
                {
                    if (memoryId[j] == measurements[i].sensorId)
                    {
                        badId.push_back(measurements[i].sensorId);
                        break;
                    }
                    else if(j == memoryId.size()-1){
                        memoryId.push_back(measurements[i].sensorId);
                        break;
                    };
                }
            };
        };
    };
    std::sort(badId.begin(), badId.end());
    badId.erase(std::unique(badId.begin(), badId.end()));
    return badId;
    // return badId;
};

int main() {

    std::vector<Measurement> data = {
    {"A", 10, 20.0},
    {"B", 5,  12.0},
    {"A", 20, 25.5},
    {"B", 15, 12.3},
    {"A", 30, 40.0}};

    auto result = detectUnstableSensors(data, 10.0);

    cout << "Les capteurs qui ont un défaut sont : ";

    for (int i = 0 ; i < result.size() ; i++)
    {
        cout << result[i] << " "; 
    };
};
