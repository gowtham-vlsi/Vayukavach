
import pandas as pd
import joblib
from sklearn.ensemble import IsolationForest

CSV_FILE = "sensor_data.csv"
MODEL_FILE = "model.pkl"

# Read collected sensor data
data = pd.read_csv(CSV_FILE)

if "sensor_value" not in data.columns:
    raise ValueError("sensor_value column not found in CSV")

values = data[["sensor_value"]].dropna()

if len(values) < 30:
    raise ValueError(
        "Collect at least 30 normal sensor readings before training."
    )

# Train anomaly detection model
model = IsolationForest(
    contamination=0.05,
    random_state=42
)

model.fit(values)

# Save trained model
joblib.dump(model, MODEL_FILE)

print("AI model trained successfully!")
print("Model saved as model.pkl")
