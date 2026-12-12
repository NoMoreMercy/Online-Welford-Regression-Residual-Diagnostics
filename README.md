# Online Welford Regression & Residual Diagnostics

A lightweight, single-pass Ordinary Least Squares (OLS) linear regression and residual diagnostics engine written in C++, paired with a Python visualization pipeline.

Instead of loading entire datasets into memory or running naive two-pass textbook formulas that suffer from floating-point catastrophic cancellation, this engine updates sample means and corrected sums of squares incrementally in $O(1)$ auxiliary memory using Welford-style online recurrences.

> **Technical Companion:** For the historical context behind B. P. Welford's 1962 method, step-by-step algebraic derivations, and proofs, see the [Technical Companion PDF](online_welford_regression.pdf).

---

## Visual Output (Anscombe's Quartet — Dataset I)

![Regression Fit and Residuals](regression_plot.png)

---

## Key Features

- **Numerically Stable Single-Pass Updates:** Computes running means ($\bar{x}, \bar{y}$) and corrected sums of squares/cross-products ($S_{xx}, S_{xy}, SS_{\text{tot}}$) in one pass over streaming data.
- **Residual Diagnostics:** Evaluates goodness-of-fit ($R^2$), residual standard error ($s_e$ with $n - 2$ degrees of freedom), and flags high-residual observations ($\vert{}e_i\vert{} > 2 s_e$).
- **Zero-Dependency C++ CSV Pipeline:** Parses arbitrary `(x, y)` CSV files via standard `<fstream>` and `<sstream>` (automatically skipping headers and blank lines) and exports structured predictions and residuals to `results.csv`.
- **Automated Visualization:** Includes a Python (`matplotlib`) script that generates side-by-side regression fit and residual scatter plots (`regression_plot.png`).

---

## Mathematical Formulation

For each incoming observation $(x_n, y_n)$ at step $n$, define the pre-update deviations:

$$\delta_x = x_n - \bar{x}_{n-1}, \qquad \delta_y = y_n - \bar{y}_{n-1}$$

The running means and Welford-style corrected sums update incrementally as:

$$\bar{x}_n = \bar{x}_{n-1} + \frac{\delta_x}{n}, \qquad \bar{y}_n = \bar{y}_{n-1} + \frac{\delta_y}{n}$$

$$S_{xx,n} = S_{xx,n-1} + \delta_x(x_n - \bar{x}_n)$$

$$S_{xy,n} = S_{xy,n-1} + \delta_x(y_n - \bar{y}_n)$$

$$SS_{\text{tot},n} = SS_{\text{tot},n-1} + \delta_y(y_n - \bar{y}_n)$$

From these sufficient statistics ($n \ge 2$, $S_{xx} > 0$), the OLS parameters and diagnostics are computed as:

$$b = \frac{S_{xy}}{S_{xx}}, \qquad a = \bar{y} - b\bar{x}, \qquad \hat{y}_i = a + b x_i$$

$$R^2 = 1 - \frac{SS_{\text{res}}}{SS_{\text{tot}}}, \qquad s_e = \sqrt{\frac{SS_{\text{res}}}{n - 2}} \quad (n > 2)$$

Observations satisfying $\vert{}y_i - \hat{y}_i\vert{} > 2 s_e$ are flagged as potential outliers.

---

## Benchmark Verification

Verified against **Anscombe's Quartet (Dataset I)** (`dataset.csv`, $n = 11$):

| Metric | Engine Output | Reference OLS Value |
| :--- | :--- | :--- |
| **Intercept ($a$)** | `3.0001` | `3.0001` |
| **Slope ($b$)** | `0.5001` | `0.5001` |
| **Fitted Equation** | $\hat{y} = 3.0001 + 0.5001x$ | $\hat{y} = 3.00 + 0.50x$ |
| **$R^2$** | `0.6665` | `0.6665` |
| **Flagged Outliers** | `0` (residuals in $[-1.92, +1.84]$) | None |

The residual scatter plot confirms symmetric, structure-free noise around zero, validating the linear model assumption for Dataset I.

---

## Repository Structure

```text
online-welford-regression/
├── main.cpp                       # C++ streaming Welford OLS & diagnostics CLI
├── dataset.csv                    # Input dataset (Anscombe's Quartet, Dataset I)
├── results.csv                    # Exported predictions, residuals, and flags
├── plot_results.py                # Python script to generate fit & residual plots
├── regression_plot.png            # Side-by-side regression & residual scatter plot
├── online_welford_regression.pdf  # Full math derivations, history, and proofs
├── .gitignore                     # Excludes compiled binaries and cache files
├── LICENSE                        # MIT License
└── README.md                      # Project documentation
