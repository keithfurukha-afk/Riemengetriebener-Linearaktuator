# Speed Test

I wanted to find out how fast my linear actuator can move before it stops working properly.

## How it works

1. **Arduino sketch** (`Firmware/SpeedTest_Cyclic/SpeedTest_Cyclic.ino`): moves the carriage back and forth. It is almost the same as the motion test sketch. The max speed and the acceleration are variables at the top that I change for each test. After every move it prints the travel time to the serial port.
2. **Logger script** (`scripts/log_serial.py`): reads the serial port and saves every move in a CSV file.
3. **Analysis script** (`scripts/main.py`): reads all CSV files, calculates the mean travel time for each setting and draws one graph.

Every test runs for 20 cycles. One cycle is one move left and one move right (4840 steps each).

## Settings

The max speed and the acceleration are always set to the same value. The name of the setting shows the value in thousands:

| Name | Value |
|---|---|
| 1T | 1,000 |
| 10T | 10,000 |
| 25T | 25,000 |
| 50T | 50,000 |
| 100T | 100,000 |
| 200T | 200,000 |
| 300T | 300,000 |
| 400T | 400,000 |

The CSV files are named the same way, for example `speed_test_400.000.csv` is the 400T test.

## Results

![Speed test results](results/speed_test_plot.png)

| Setting | What happened |
|---|---|
| 1T to 100T | Runs smoothly from start to finish. |
| 200T and 300T | Chokes at the start. It runs smoothly after I help it with my hand or after it sorts itself out. |
| 400T | Chokes all the time. With some help it runs 1 to 2 cycles, then chokes again. |

My result: **100T is the highest setting that runs reliably.**

## Things to know

- The travel time comes from the timer of the ESP32. It only shows how long the code needed for the move. It does not show if the motor really kept up, so the times look very clean even when the motor chokes.
- I judged "runs smoothly" and "chokes" by watching and listening to the actuator. I did not measure it.
- The carriage only moves 4840 steps. At the high settings it never reaches the set max speed, so the acceleration decides how fast it is.
- I did not find out why it chokes at the high settings. It could be the motor torque, the 12 V supply, or the ESP32 not creating the pulses fast enough.

## How to run it

1. Upload the sketch with the Arduino IDE and close the Serial Monitor.
2. Run the logger from the `scripts/` folder (change the port and the values for each test):
   `python log_serial.py --port COM4 --test-id T100 --max-speed 100000 --accel 100000 --travel 4840 --cycles 20 --csv ../data/speed_test_100.000.csv`
3. Plug in the 12 V supply during the 10 second delay at the start.
4. When all tests are done, open a terminal in the `data/` folder and run `python ../scripts/main.py`. Move the graph (`speed_test_plot.png`) to `results/`. See the notes below.

## Folder structure

```
Tests/SpeedTest/
├── README.md
├── data/        one CSV file per setting
├── scripts/     log_serial.py, main.py
└── results/     speed_test_plot.png
```

## Notes

- The CSV files for 1T to 50T have no dot in the name: `speed_test_1000.csv`, `speed_test_10000.csv`, `speed_test_25000.csv` and `speed_test_50000.csv`. From 100T the name has a dot, for example `speed_test_100.000.csv`.
- `main.py` reads the CSV files from the folder where you run it and saves the graph in the same folder. That is why you run it from `data/` and then move the graph to `results/`.
- Some CSV files have more than 20 cycles. The script only uses cycles 1 to 20.
- The measured travel times are close to the ideal times (within about 1 to 4%). So the ESP32 seems to create the pulses fast enough, and the motor, the power supply or the mechanics are more likely the reason for the choking. I did not test this.
