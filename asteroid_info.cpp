#include <iostream>
#include <fstream>
#include <iomanip>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;


int main(){

    int count = 0;

    std::ifstream file("asteroids.json");
    json j;
    file >> j;

    auto fields = j["fields"];
    auto data = j["data"];

    int epoch_idx = -1;
    for(int i = 0; i < fields.size(); i++){
        if(fields[i] == "epoch"){
            epoch_idx = i;
            
        }
   }
   for(int j = 0; j < data.size(); j++){
        
        if (epoch_idx != -1){
        std::string epoch_str = data[j][epoch_idx];
        double epoch = std::stod(epoch_str);
        cout << "Epoch >> " << fixed << setprecision(1)<< epoch << endl;
        count++;
        }
   }

   cout << "Total asteroids" << count << endl;
};