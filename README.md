# Online Welford Regression & Residual Diagnostics

A lightweight, single-pass Ordinary Least Squares (OLS) linear regression and residual diagnostics engine written in C++, paired with a Python visualization workflow.

Instead of loading entire datasets into memory or running naive two-pass textbook formulas that suffer from floating-point catastrophic cancellation, this engine updates sample means and corrected sums of squares incrementally in $O(1)$ auxiliary memory using Welford-style online recurrences.

> **Technical Companion:** For the historical context behind B. P. Welford's 1962 method, step-by-step algebraic derivations, and proofs, see the [Technical Companion PDF](Online%20Welford%20Regression%20and%20Residual%20Diagnostics.pdf).

---

## Visual Output (Anscombe's Quartet — Dataset I)

![Regression Fit and Residuals](Anscombe_data_plot.png)

---

## Key Features

- **Numerically Stable Single-Pass Updates:** Computes running means ($\bar{x}, \bar{y}$) and corrected sums of squares/cross-products ($S_{xx}, S_{xy}, SS_{\text{tot}}$) in one pass over streaming data.
- **Residual Diagnostics:** Evaluates goodness-of-fit ($R^2$), residual standard error ($s_e$ with $n - 2$ degrees of freedom), and flags high-residual observations ($\vert{}e_i\vert{} > 2 s_e$).
- **Zero-Dependency C++ CSV Pipeline:** Parses `(x, y)` CSV files via standard `<fstream>` and `<sstream>` (automatically skipping headers and blank lines) and exports structured predictions and residuals to `results.csv`.
- **Two Implementations Included:** `regression.cpp` covers the core OLS logic, while `Anscombe_quartet_data.cpp` runs the full file-reading and diagnostic export pipeline on real dataset files.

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
Online-Welford-Regression-Residual-Diagnostics/
├── Anscombe_quartet_data.cpp                                # CSV streaming Welford OLS & diagnostics engine
├── regression.cpp                                           # Core / basic OLS implementation
├── dataset.csv                                              # Input dataset (Anscombe's Quartet, Dataset I)
├── results.csv                                              # Exported predictions, residuals, and flags
├── Anscombe_data_plot.png                                   # Side-by-side regression & residual scatter plot
├── Online Welford Regression and Residual Diagnostics.pdf   # Full math derivations, history, and proofs
├── LICENSE                                                  # MIT License
└── README.md                                                # Project documentation
```

---

## Build & Run

### Prerequisites
- A C++17 compatible compiler (`g++`, `clang++`, or MSVC)

### 1. Run the Full CSV Streaming Engine (`Anscombe_quartet_data.cpp`)
```bash
g++ -std=c++17 -O2 Anscombe_quartet_data.cpp -o anscombe_ols
./anscombe_ols dataset.csv
```
*(On Windows PowerShell, run `.\anscombe_ols.exe dataset.csv`.)*

This prints the fitted equation and summary metrics to the terminal and writes `results.csv`.

### 2. Run the Basic OLS Implementation (`regression.cpp`)
```bash
g++ -std=c++17 -O2 regression.cpp -o regression
./regression
```

---

## Future Expansion

- **Object-Oriented C++ Refactor:** Encapsulate the streaming state (`n`, means, $S_{xx}, S_{xy}, SS_{\text{tot}}$) into a reusable `StreamingRegressor` class with `.update(x, y)`, `.predict(x)`, and `.summary()` methods.
- **High-Leverage & Influence Diagnostics:** Add hat-matrix leverage ($h_i = \frac{1}{n} + \frac{(x_i - \bar{x})^2}{S_{xx}}$), studentized residuals, and Cook's distance to catch high-leverage outliers that mask their own raw residuals.
- **Full Anscombe's Quartet Benchmark:** Extend automated testing and plotting across Datasets II, III, and IV to contrast identical summary statistics against nonlinear and high-leverage residual structures.
- **Rolling-Window & Exponentially Weighted Regression:** Support sliding-window and exponentially decayed Welford updates for non-stationary time-series and financial data streams.

---

## References

- **Books**
  - *The Art of Computer Programming, Volume 2: Seminumerical Algorithms* — Donald E. Knuth (numerically stable single-pass variance / Welford's algorithm)
  - *An Introduction to Statistical Learning* — Gareth James, Daniela Witten, Trevor Hastie, and Robert Tibshirani (OLS linear regression, $R^2$, and residual diagnostics)
- **Web & Documentation**
  - [Wikipedia: Algorithms for calculating variance (Welford's online algorithm)](https://en.wikipedia.org/wiki/Algorithms_for_calculating_variance#Welford's_online_algorithm)
  - [Wikipedia: Simple linear regression](https://en.wikipedia.org/wiki/Simple_linear_regression)
  - [Wikipedia: Anscombe's quartet](https://en.wikipedia.org/wiki/Anscombe%27s_quartet)
  - [cppreference.com](https://en.cppreference.com/) (C++ `<fstream>` and `<sstream>` file handling)

---

## License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.

