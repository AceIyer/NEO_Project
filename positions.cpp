// This should be the page that 
//1. Extracts data from the asteroids.json
//2. Calulates the XYZ coordinates
//3. Uses WASM to created an array for three.js to read those positions

#include <iostream>
#include <iomanip>
#include <fstream>
#include "json.hpp"
#include <string>
#include <ctime>
#include <cmath>
#include <emscripten/bind.h>
#include <vector>
#include <tuple>
#include <cstdint>

using namespace std;
using namespace emscripten;
using json = nlohmann::json;



//Calculating the current Julian Date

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
        get_Current_Date();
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
};

//Struct for asteroids
struct AsteroidData {
    std::string name;
    double epoch;
    double e;
    double a;
    double i;
    double om;
    double w;
    double ma;
    double n;
};

double Deg_to_Rad(double deg_val){
    //main values to change from deg to rad is ma, M current, n, a , i
    double PI = 3.141592654;
    double rad_val = deg_val * (PI/180);
    return rad_val;
}


double currentMeanAnomaly(double deltatime, double Mepoch, double n){
    // Get the current mean anomaly 
    double Mcurrent = Mepoch + (n * deltatime);
    return Mcurrent;
}

double EccentricAnomaly(double M, double e){
    // Remember to always use the curretn Mean Anomaly 
    const double tolerance = 1e-9;
    const int  MaxIteraions = 100;

    // from example , initial guess E = M is usualyy a good starting point
    double E = M;
    double deltaE = 1.0;
    int iterations = 0;

    while(std::abs(deltaE) > tolerance && iterations < MaxIteraions){
        double fE = E - e * sin(E) - M;
        double dfE = 1 - e * cos(E);

        deltaE = fE/dfE;
        E = E -deltaE;
        iterations++;
    }
    return E;
}

std:: tuple<double, double, double> CalcAsteroidPositions(double a, double E, double e, double w, double om, double i){
    //1. Calculate the X and Y orbit of the NEO
    //2. Calculate the X,Y,Z positions on a 3D plane 
    
    double Xorb = a * (cos(E) - e);
    double Yorb = a * (std::sqrt(1-std::pow(e, 2.0))) * sin(E);

    // Finding the xyz positions

    double X = Xorb * (cos(w) * cos(om) - sin(w) * sin(om) * cos(i)) - Yorb * (sin(w) * cos(om) + cos(w) * sin(om) * cos(i));
    double Y = Xorb * (cos(w) * sin(om) + sin(w) * cos(om) * cos(i)) + Yorb * (cos(w) * cos(om) * cos(i) + sin(w) * sin(om));
    double Z = Xorb * (sin(w) * sin(i)) + Yorb * (cos(w) * sin(i));

    return {X, Y , Z};

}

//setting up vector
// Global
vector<AsteroidData> asteroid;
vector<double> asteroidPositions;

void initSim(){
    // This acts as the main loop now 
    // had to restructure everything to allow WASm and emscripten to work

    std::ifstream file("asteroids.json");
    json j;
    file >> j;

    auto fields = j["fields"];
    auto data = j["data"];
    
    asteroid.clear();
    asteroid.reserve(data.size());

     for(auto &row : data){
        AsteroidData ast;

        ast.name = row[0].get<string>();
        ast.epoch = stod(row[1].get<string>());
        ast.e = stod(row[2].get<string>());
        ast.a = stod(row[3].get<string>());
        ast.i = stod(row[4].get<string>());
        ast.om = stod(row[5].get<string>());
        ast.w = stod(row[6].get<string>());
        ast.ma = stod(row[7].get<string>());
        ast.n = stod(row[8].get<string>());

        asteroid.push_back(ast);
    }
    asteroidPositions.assign(asteroid.size() * 3, 0.0);

}

void updateAstPositions(double currentJD){
    
     // main calculations
     
    for (size_t i = 0; i < asteroid.size(); i++){
        const auto &ast = asteroid[i];
        double Epoch = ast.epoch;
        double e = ast.e;
        double semiMajor = ast.a;   // in AU
        double incl = Deg_to_Rad(ast.i);
        double AscNode = Deg_to_Rad(ast.om);
        double AoP = Deg_to_Rad(ast.w);
        double M = Deg_to_Rad(ast.ma); 
        double n = Deg_to_Rad(ast.n);

        // get delta time
        double time_scale = 1000000.0;;  // this should now make the sim a lot slower
        double deltaT = (currentJD - Epoch) * time_scale;

        // getting the current mean anomaly 
        double Mcurr = currentMeanAnomaly(deltaT, M, n);
        //getting Eccentric Anomaly
        double EccAnom = EccentricAnomaly(Mcurr, e);

        auto [X, Y, Z] = CalcAsteroidPositions(semiMajor, EccAnom, e, AoP, AscNode, incl);
        
        size_t idx = i *3;
        asteroidPositions[idx] = X;
        asteroidPositions[idx + 1] = Y;
        asteroidPositions[idx + 2] = Z;

        
    }
}

// Now this is all the function i going to use in the JS side for the Visualization

double getCurrentJD(){
    get_Current_Julian_Date now;
    return now.calculate_Julian_Date();
}

// Very important
// this returns the memory address so that JS can see where all the asteroid positons are
uintptr_t getArrayPtr() {
    return reinterpret_cast<uintptr_t>(asteroidPositions.data());
}

EMSCRIPTEN_BINDINGS(my_module){
    emscripten::function("getCurrentJD", &getCurrentJD);
    emscripten::function("initSim", &initSim);
    emscripten::function("updateAstPositions", &updateAstPositions);
    emscripten::function("getArrayPtr", &getArrayPtr);
}
