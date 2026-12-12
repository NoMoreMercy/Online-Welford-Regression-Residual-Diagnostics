import csv
import matplotlib.pyplot as plt

xs = []
ys = []
y_hats = []
residuals = []
flagged = []

with open("results.csv", mode="r", newline="") as f:
    reader = csv.DictReader(f)
    for row in reader:
        xs.append(float(row["x"]))
        ys.append(float(row["y"]))
        y_hats.append(float(row["y_hat"]))
        residuals.append(float(row["residual"]))
        flagged.append(int(row["flagged"]))

# Sort by x so the regression line connects cleanly from left to right
order = sorted(range(len(xs)), key=lambda i: xs[i])
xs_s = [xs[i] for i in order]
ys_s = [ys[i] for i in order]
yhat_s = [y_hats[i] for i in order]
res_s = [residuals[i] for i in order]
flag_s = [flagged[i] for i in order]

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4.5))

# Plot 1: Actual (x, y) points + fitted line y_hat
ax1.scatter(xs_s, ys_s, color="steelblue", label="Observed (x, y)")
ax1.plot(xs_s, yhat_s, color="darkorange", linewidth=2, label="Fitted line (y_hat)")

flag_x = [xs_s[i] for i in range(len(xs_s)) if flag_s[i] == 1]
flag_y = [ys_s[i] for i in range(len(xs_s)) if flag_s[i] == 1]
if flag_x:
    ax1.scatter(flag_x, flag_y, color="crimson", s=80, zorder=5, label="Flagged outlier")

ax1.set_title("Regression Line Fit")
ax1.set_xlabel("x")
ax1.set_ylabel("y")
ax1.legend()
ax1.grid(True, alpha=0.3)

# Plot 2: Residuals vs x around zero
ax2.scatter(xs_s, res_s, color="teal", label="Residual (y - y_hat)")
ax2.axhline(0.0, color="black", linestyle="--", linewidth=1.2, label="Zero line")

flag_res = [res_s[i] for i in range(len(xs_s)) if flag_s[i] == 1]
if flag_x:
    ax2.scatter(flag_x, flag_res, color="crimson", s=80, zorder=5)

ax2.set_title("Residuals vs. x")
ax2.set_xlabel("x")
ax2.set_ylabel("Residual")
ax2.legend()
ax2.grid(True, alpha=0.3)

plt.tight_layout()
plt.savefig("regression_plot.png", dpi=150)
plt.show()