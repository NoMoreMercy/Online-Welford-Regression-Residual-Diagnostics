#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    string filename = (argc > 1) ? argv[1] : "dataset.csv";
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Error: Could not open file '" << filename << "'.\n";
        return 1;
    }

    vector<double> xs;
    vector<double> ys;

    int n = 0;
    double xmean = 0.0;
    double ymean = 0.0;
    double sxx = 0.0;
    double sxy = 0.0;
    double sstot = 0.0;

    string line;
    while (getline(in, line)) {
        // Turn commas into spaces so istringstream can read x and y
        replace(line.begin(), line.end(), ',', ' ');
        istringstream ss(line);

        double x = 0.0;
        double y = 0.0;
        if (!(ss >> x >> y)) {
            // Skips headers like "x,y" or blank lines automatically
            continue;
        }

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
    }

    if (n < 2 || sxx == 0.0) {
        cerr << "Error: Need at least 2 points with distinct x values.\n";
        return 1;
    }

    double b = sxy / sxx;
    double a = ymean - b * xmean;

    double ssres = 0.0;
    for (int i = 0; i < n; ++i) {
        double res = ys[i] - (a + b * xs[i]);
        ssres += res * res;
    }

    double r_squared = (sstot > 0.0) ? (1.0 - ssres / sstot) : 0.0;
    double se = (n > 2) ? sqrt(ssres / static_cast<double>(n - 2)) : 0.0;

    cout << "File: " << filename << " (n = " << n << ")\n";
    cout << "Equation: y_hat = " << a << " + " << b << " * x\n";
    cout << "R^2: " << r_squared << "\n";
    cout << "Residual std error (s_e): " << se << "\n\n";

    ofstream out("results.csv");
    if (!out.is_open()) {
        cerr << "Error: Could not write results.csv.\n";
        return 1;
    }

    out << "x,y,y_hat,residual,flagged\n";
    for (int i = 0; i < n; ++i) {
        double y_hat = a + b * xs[i];
        double res = ys[i] - y_hat;
        bool flagged = (n > 2 && se > 1e-12 && abs(res) > 2.0 * se);

        out << xs[i] << "," << ys[i] << "," << y_hat << "," << res << ","
            << (flagged ? 1 : 0) << "\n";

        if (flagged) {
            cout << "[FLAG] i=" << i << " (" << xs[i] << ", " << ys[i]
                 << ") residual=" << res << "\n";
        }
    }

    cout << "Exported predictions and residuals to results.csv\n";
    return 0;
}