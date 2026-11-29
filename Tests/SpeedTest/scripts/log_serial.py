
import serial
import csv
from datetime import datetime

PORT = "COM4"
BAUD_RATE = 115200

filename = datetime.now().strftime(
    "speed_test_%Y%m%d_%H%M%S.csv"
)

with serial.Serial(PORT, BAUD_RATE, timeout=1) as ser:
    with open(filename, "w", newline="") as file:

        writer = csv.writer(file)

        writer.writerow([
            "max_speed_steps_s",
            "acceleration_steps_s2",
            "cycle",
            "direction",
            "travel_steps",
            "travel_time_s",
            "average_step_rate_steps_s"
        ])

        print("Recording data...")
        print("Press Ctrl+C to stop.")

        try:
            while True:
                line = ser.readline().decode(
                    "utf-8", errors="ignore"
                ).strip()

                data = line.split(",")

                if len(data) == 7 and data[3] in ("Left", "Right"):
                    writer.writerow(data)
                    file.flush()
                    print(line)

        except KeyboardInterrupt:
            print(f"\nData saved to {filename}")
