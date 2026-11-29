import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.patches import Patch

files = [
    "speed_test_1000.csv",
    "speed_test_10000.csv",
    "speed_test_25000.csv",
    "speed_test_50000.csv",
    "speed_test_100.000.csv",
    "speed_test_200.000.csv",
    "speed_test_300.000.csv",
    "speed_test_400.000.csv",
]
settings = np.array([1000, 10000, 25000, 50000, 100000, 200000, 300000, 400000])
labels = ["1T", "10T", "25T", "50T", "100T", "200T", "300T", "400T"]
colors = ["green", "green", "green", "green", "green", "orange", "orange", "red"]
steps = 4840

means = []
stds = []
for f in files:
    df = pd.read_csv(f)
    df = df[df["cycle"] <= 20]
    means.append(np.mean(df["travel_time_s"]))
    stds.append(np.std(df["travel_time_s"]))

ideal = np.where(settings < steps, steps / settings + 1, 2 * np.sqrt(steps / settings))

plt.bar(labels, means, color=colors, yerr=stds, capsize=3)
plt.plot(labels, ideal, "ko--")
plt.yscale("log")
plt.xlabel("Max speed = acceleration setting (steps/s and steps/s^2)")
plt.ylabel("Travel time for 4840 steps (s)")
plt.title("Measured travel time vs ideal motion")
plt.legend(handles=[
    Patch(color="green", label="Reliable"),
    Patch(color="orange", label="Chokes, then smooths out"),
    Patch(color="red", label="Unreliable"),
    plt.Line2D([0], [0], color="black", marker="o", linestyle="--", label="Ideal (theory)"),
])
plt.savefig("speed_test_plot.png", dpi=150)
plt.show()