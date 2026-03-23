// Testing if the Nasa apis work 

const fs = require("fs");

async function testAPI() {
    const url = "https://ssd-api.jpl.nasa.gov/sbdb_query.api?fields=full_name,epoch,e,a,i,om,w,ma,n&sb-group=neo&sb-kind=c&limit=2000";

    try {
        const response = await fetch(url);
        const data = await response.json();

        // Save to file
        fs.writeFileSync("comets.json", JSON.stringify(data, null, 2));

        console.log("API data saved to comets.json");
    } catch (error) {
        console.error("Error:", error);
    }
}

testAPI();
