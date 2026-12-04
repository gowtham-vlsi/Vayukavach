
// =====================================
// 1. BACKEND CONNECTION
// =====================================

// Use the same laptop IP as the ESP32 backend URL.

const API = "http://127.0.0.1:5000";


// =====================================
// 2. CHART CONFIGURATION
// =====================================

const ctx = document
    .getElementById("sensorChart")
    .getContext("2d");


const sensorChart = new Chart(ctx, {

    type: "line",

    data: {

        labels: [],

        datasets: [{

            label: "MQ-135 Sensor Reading",

            data: [],

            borderColor: "#2474b5",

            backgroundColor: "rgba(36,116,181,0.1)",

            borderWidth: 2,

            tension: 0.3,

            fill: true

        }]

    },

    options: {

        responsive: true,

        maintainAspectRatio: false,

        animation: false,

        scales: {

            y: {

                beginAtZero: true,

                max: 4095,

                title: {

                    display: true,

                    text: "Raw Sensor Value"

                }

            },

            x: {

                title: {

                    display: true,

                    text: "Time"

                }

            }

        }

    }

});


// =====================================
// 3. CONNECTION STATUS
// =====================================

function setConnection(connected) {

    const dot = document.getElementById(
        "connectionDot"
    );

    const status = document.getElementById(
        "connectionStatus"
    );

    if (connected) {

        dot.style.background = "#16a34a";

        status.textContent = "Connected";

    } else {

        dot.style.background = "#dc2626";

        status.textContent = "Disconnected";

    }

}


// =====================================
// 4. UPDATE SENSOR INFORMATION
// =====================================

async function updateDashboard() {

    try {

        const response = await fetch(
            API + "/latest"
        );

        if (!response.ok) {

            throw new Error("Backend unavailable");

        }

        const data = await response.json();

        if (data.sensor_value === undefined) {

            throw new Error("Waiting for ESP32 data");

        }

        setConnection(true);


        // Sensor reading

        document.getElementById(
            "sensorValue"
        ).textContent = data.sensor_value;


        // AI classification

        document.getElementById(
            "aiStatus"
        ).textContent = data.ai_status;


        // ESP32 warning indicator

        document.getElementById(
            "deviceWarning"
        ).textContent =
            data.device_warning ? "ON" : "OFF";


        // RTC timestamp

        document.getElementById(
            "timestamp"
        ).textContent = data.timestamp;


        // Alert information

        const alertBox = document.getElementById(
            "alertBox"
        );

        if (data.ai_status === "ANOMALY") {

            alertBox.textContent =
                "Unusual sensor pattern detected. Further investigation is required.";

        } else if (data.ai_status === "NORMAL") {

            alertBox.textContent =
                "No unusual sensor pattern detected in the current reading.";

        } else {

            alertBox.textContent =
                "AI model is not trained yet.";

        }


        // Update graph

        const historyResponse = await fetch(
            API + "/history"
        );

        if (!historyResponse.ok) {

            throw new Error("History unavailable");

        }

        const history = await historyResponse.json();


        sensorChart.data.labels = history.map(
            item => item.timestamp
                ? item.timestamp.split(" ").pop()
                : ""
        );


        sensorChart.data.datasets[0].data =
            history.map(item => item.sensor_value);


        sensorChart.update();


    } catch (error) {

        console.log(error);

        setConnection(false);

    }

}


// =====================================
// 5. AUTOMATIC DASHBOARD REFRESH
// =====================================

updateDashboard();

setInterval(updateDashboard, 2000);
