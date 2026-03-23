#include <iostream>
#include <ctime>
#include <iomanip>
#include <fstream>
#include "json.hpp"
using namespace std;
using json = nlohmann::json;


class get_Current_Julian_Date{
private:
    // setting all the date variables so i can use them to get JD
    //This allows data to be held so an function in the clas can hold them 
    double year, month, day, hour, min, sec;

public:
        
    int get_Current_Date(){
    std::time_t t = std::time(nullptr);
    std::tm* now = std::gmtime(&t);

    year = now->tm_year + 1900;
    month = now->tm_mon + 1;
    day = now->tm_mday;
    hour = now->tm_hour; 
    min = now->tm_min;
    sec = now->tm_sec;
    
    return 0;
    
    }
    double calculate_Julian_Date(){
        if(month <= 2){
            year = year - 1;
            month = month + 12;

            int A = (int)year/100;
            double B = 2-A*(int)(A/4);

            double JD = (int)(365.25* (year + 4716)) + (int)(30.6001 * (month + 1)) + day + B - 1524.5;
            //double JD = day + ((153*month + 2)/5) + 365*year + (year/4) - (year/100) + (year/400) - 32045;
            JD += (hour/24.0) + (min/1440.0) + (sec/86400.0);
            return JD;
        }
        else{
            int A = (int)year/100;
            double B = 2-A+(A/4);

            double JD = (int)(365.25* (year + 4716)) + (int)(30.6001 * (month + 1)) + day + B - 1524.5;
            //double JD = day + ((153*month + 2)/5) + 365*year + (year/4) - (year/100) + (year/400) - 32045;
            JD += (hour/24.0) + (min/1440.0) + (sec/86400.0);
             cout << "Current Julian Date =  " << JD << endl;
             return JD;
        }
    }
    double get_Epoch(){
        std::ifstream file("asteroids.json");
        json j;
        file >> j;

        auto fields = j["fields"];
        auto data = j["data"];

        int epoch_idx = -1;
        for(int i = 0; i < fields.size(); i++){
            if(fields[i] == "epoch"){
                epoch_idx = i;
                break;
            }
    }
        if (epoch_idx == -1) {
        throw std::runtime_error("Epoch field not found");
    }
        
        for(int j = 0; j < data.size(); j++){
            if (epoch_idx != -1){
            std::string epoch_str = data[j][epoch_idx];
            double epoch = std::stod(epoch_str);
            cout << "Epoch >> " << fixed << setprecision(1)<< epoch << endl;
            return epoch;
            }
        }
        // get this if theres no data
        throw std::runtime_error("No asteroid data found");
   }

   double get_Change_in_Time(){
    // This function should calulate the difference between today and the epoch in JD

    double currentDate = calculate_Julian_Date();
    double get_epoch = get_Epoch();
    double delta_time = currentDate - get_epoch;

    return delta_time;
   }
   
};


int main(){

    get_Current_Julian_Date now;
    now.get_Current_Date();
    double change = now.get_Change_in_Time();
    cout << "Change in time  is : " << fixed << setprecision(1) << change << endl;
    return 0;
};