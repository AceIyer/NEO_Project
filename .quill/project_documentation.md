# Poject Documentation


---
## 2026-03-23 10:57:59
Dev Notes:
 the Julian_dates.cpp is important as it finds the [**get_Change_in_Time**](../Julian_dates.cpp#L87) that i then calculate using the epoch ([**get_Epoch**](../Julian_dates.cpp#L56)) function 

Then i need to make sure that all of this is in julian date format


### `Julian_dates.cpp`
- Classes: get_Current_Julian_Date
- Functions: get_Current_Date, calculate_Julian_Date, get_Epoch, get_Change_in_Time, main

### `asteroid_info.cpp`
- Functions: main

### `main.js`

### `test_comet.js`

### `testing_asteroids.js`


---
## 2026-03-29 22:12:32
Dev Notes:
 Well this was defintely a major accomplishment

I used the [**CalcAsteroidPositions**](../positions.cpp#L122) and the [**updateAstPositions**](../positions.cpp#L177) as the main math heavy functions defintley need to pay attention to them 

Also its pretty cool that i used the quill tool to help me document.



I used in the [**CalcAsteroidPositions**](../positions.cpp#L122) I used the Newton Raphson method of solving for the E ()[DEccentric ANomaly now [C now the major thing i need to see is if it works

The main handiling is now complied using the emscripten complier not the gcc complier 


### `asteroid_info.cpp`
- Functions: main

### `positions.cpp`
- Classes: get_Current_Julian_Date
- Functions: get_Current_Date, calculate_Julian_Date, Deg_to_Rad, currentMeanAnomaly, EccentricAnomaly, CalcAsteroidPositions, initSim, updateAstPositions, getCurrentJD, getArrayPtr, EMSCRIPTEN_BINDINGS

### `testcode.cpp`
- Functions: main

