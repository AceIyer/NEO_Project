const fs = require("fs");

async function testAPI() {
    const url = "https://ssd-api.jpl.nasa.gov/sbdb_query.api?fields=full_name,epoch,e,a,i,om,w,ma,n&sb-group=neo&sb-kind=a&limit=5000";

    try {
        const response = await fetch(url);
        const data = await response.json();

        // Save to file
        fs.writeFileSync("asteroids.json", JSON.stringify(data, null, 2));

        console.log("API data saved to asteroids.json");
    } catch (error) {
        console.error("Error:", error);
    }
}

testAPI();
