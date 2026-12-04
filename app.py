
from flask import Flask, request, jsonify
from flask_cors import CORS
import pandas as pd
import os
import joblib
from datetime import datetime

app = Flask(__name__)
CORS(app)

CSV_FILE = "sensor_data.csv"
MODEL_FILE = "model.pkl"

# Store recent readings
history = []

# Load previous readings from CSV
if os.path.exists(CSV_FILE):
    try:
        df = pd.read_csv(CSV_FILE)
        history = df.tail(100).to_dict(orient="records")
    except Exception:
        history = []

# Load AI model if it exists
model = None

if os.path.exists(MODEL_FILE):
    model = joblib.load(MODEL_FILE)
    print("AI model loaded successfully.")
else:
    print("AI model not trained yet.")


@app.route("/")
def home():
    return "Ammonia Monitoring Backend is Running!"


# Receive readings from ESP32
@app.route("/data", methods=["POST"])
def receive_data():
    global history

    data = request.get_json(silent=True)

    if not data or "sensor_value" not in data:
        return jsonify({"error": "Invalid sensor data"}), 400

    try:
        sensor_value = int(data["sensor_value"])
    except (TypeError, ValueError):
        return jsonify({"error": "Sensor value must be a number"}), 400

    timestamp = data.get("timestamp") or datetime.now().isoformat()
    device_warning = bool(data.get("warning", False))

    # AI prediction
    if model is not None:
        prediction = model.predict([[sensor_value]])[0]
        ai_status = "ANOMALY" if prediction == -1 else "NORMAL"
    else:
        ai_status = "MODEL NOT TRAINED"

    reading = {
        "timestamp": timestamp,
        "sensor_value": sensor_value,
        "device_warning": device_warning,
        "ai_status": ai_status
    }

    history.append(reading)
    history = history[-100:]

    # Save reading to CSV
    new_row = pd.DataFrame([reading])

    if os.path.exists(CSV_FILE):
        new_row.to_csv(CSV_FILE, mode="a", header=False, index=False)
    else:
        new_row.to_csv(CSV_FILE, index=False)

    print("Received:", reading)

    return jsonify({
        "message": "Data received successfully",
        "reading": reading
    })


# Send latest reading to website
@app.route("/latest", methods=["GET"])
def latest():
    if not history:
        return jsonify({"message": "Waiting for device data"})

    return jsonify(history[-1])


# Send previous readings to website
@app.route("/history", methods=["GET"])
def get_history():
    return jsonify(history)


if __name__ == "__main__":
       app.run(host="0.0.0.0", port=5000, debug=False)
