#include <cmath>
#include <iostream>
#include <numeric>
#include <vector>
#include<fstream>
using namespace std;

int main() {
    vector<double> xs = {1.0, 2.0, 3.0, 4.0, 5.0};
    vector<double> ys = {2.0, 4.0, 6.0, 8.0, 10.0};

    int n = static_cast<int>(xs.size());
    if (n == 0 || static_cast<int>(ys.size()) != n) {
        cerr << "Invalid or mismatched input vectors.\n";
        return 1;
    }

    double nd = static_cast<double>(n);
    double xmean = accumulate(xs.begin(), xs.end(), 0.0) / nd;
    double ymean = accumulate(ys.begin(), ys.end(), 0.0) / nd;

    double sstot = 0.0;
    double sxy = 0.0;
    double sxx = 0.0;
    for (int i = 0; i < n; ++i) {
        double dx = xs[i] - xmean;
        double dy = ys[i] - ymean;
        sstot += dy * dy;
        sxy += dx * dy;
        sxx += dx * dx;
    }

    if (sxx == 0.0) {
        cerr << "Cannot fit regression line: all x values are identical.\n";
        return 1;
    }

    double b = sxy / sxx;
    double a = ymean - b * xmean;
    cout << "Initial -> n: " << n << ", a: " << a << ", b: " << b << "\n";

    double ssres1 = 0.0;
    for (int i = 0; i < n; ++i) {
        double y_hat = a + b * xs[i];
        double residual = ys[i] - y_hat;
        ssres1 += residual * residual;
    }

    if (n > 1 && sstot > 0.0) {
        double r_squared1 = 1.0 - (ssres1 / sstot);
        cout << "Initial R^2: " << r_squared1 << "\n";
    } else {
        cout << "Initial R^2: undefined\n";
    }

    if (n > 2) {
        double se1 = sqrt(ssres1 / static_cast<double>(n - 2));
        cout << "Initial Residual std error (s_e): " << se1 << "\n";
        for (int i = 0; i < n; ++i) {
            double y_hat = a + b * xs[i];
            double res = ys[i] - y_hat;
            if (se1 > 1e-12 && abs(res) > 2.0 * se1) {
                cout << "  [FLAG] i=" << i
                     << " (" << xs[i] << ", " << ys[i] << ")"
                     << " residual=" << res << "\n";
            }
        }
    }

    double x = 0.0;
    double y = 0.0;
    while (cin >> x >> y) {
        xs.push_back(x);
        ys.push_back(y);
        ++n;

        double dx = x - xmean;
        double dy = y - ymean;

        xmean += dx / static_cast<double>(n);
        ymean += dy / static_cast<double>(n);

        double dx1 = x - xmean;
        double dy1 = y - ymean;

        sxx += dx * dx1;
        sxy += dx * dy1;
        sstot += dy * dy1;

        if (sxx == 0.0) {
            cout << "n: " << n << " -> slope undefined (all x identical)\n";
            continue;
        }

        b = sxy / sxx;
        a = ymean - b * xmean;
        cout << "n: " << n << ", a: " << a << ", b: " << b << "\n";
    }

    cout << "\nFinal predicted values and residuals:\n";
    double ssres = 0.0;
    for (int i = 0; i < n; ++i) {
        double y_hat = a + b * xs[i];
        double residual = ys[i] - y_hat;
        ssres += residual * residual;
        cout << "x=" << xs[i] << ", y=" << ys[i]
             << " -> y_hat=" << y_hat << ", residual=" << residual << "\n";
    }

    cout << "\n--- Final Residual Diagnostics ---\n";
    cout << "SS_res: " << ssres << "\n";
    cout << "SS_tot: " << sstot << "\n";

    if (n > 1 && sstot > 0.0) {
        double r_squared = 1.0 - (ssres / sstot);
        cout << "R^2: " << r_squared << "\n";
    } else {
        cout << "R^2: undefined (need n > 1 and non-constant y)\n";
    }

    if (n > 2) {
        double se = sqrt(ssres / static_cast<double>(n - 2));
        cout << "Residual std error (s_e): " << se << "\n";
        for (int i = 0; i < n; ++i) {
            double y_hat = a + b * xs[i];
            double res = ys[i] - y_hat;
            if (se > 1e-12 && abs(res) > 2.0 * se) {
                cout << "  [FLAG] i=" << i
                     << " (" << xs[i] << ", " << ys[i] << ")"
                     << " residual=" << res << "\n";
            }
        }
    } else {
        cout << "Residual std error / outlier check: undefined (need n > 2)\n";
    }

    return 0;
}