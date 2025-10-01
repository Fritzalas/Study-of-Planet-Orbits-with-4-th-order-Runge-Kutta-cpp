#include "RKForce2.h"
#include <cmath>

using namespace std;

// Constructor
RKForce2::RKForce2(double k1_val, double k2_val) : k1(k1_val), k2(k2_val), k3(0), k4(0), r(0) {}

// Derivatives
vector<double> RKForce2::f(double t, const vector<double>& X) {
    double x1 = X[0], x2 = X[1], v1 = X[2], v2 = X[3];
    r = 1.0 / pow(x1*x1 + x2*x2, 1.5); // matches Fortran's (x1^2+x2^2)**(-1.5_dp)
    double a1 = k1 * x1 * r;
    double a2 = k1 * x2 * r;
    return {v1, v2, a1, a2};
}

// Energy
double RKForce2::energy(double t, const vector<double>& X) {
    double x1 = X[0], x2 = X[1], v1 = X[2], v2 = X[3];
    double r = sqrt(x1*x1 + x2*x2);
    return 0.5*(v1*v1 + v2*v2) + k1/r;
}

// RK4 step (matches Fortran exactly)
void RKForce2::rkstep(double &t, vector<double>& X, double dt) {
    vector<double> k1v = f(t, X);
    vector<double> X_temp(NEQ);

    // k2
    for(int i=0; i<NEQ; i++) X_temp[i] = X[i] + 0.5*dt*k1v[i];
    vector<double> k2v = f(t + 0.5*dt, X_temp);

    // k3
    for(int i=0; i<NEQ; i++) X_temp[i] = X[i] + 0.5*dt*k2v[i];
    vector<double> k3v = f(t + 0.5*dt, X_temp);

    // k4
    for(int i=0; i<NEQ; i++) X_temp[i] = X[i] + dt*k3v[i];
    vector<double> k4v = f(t + dt, X_temp);

    // Update X
    for(int i=0; i<NEQ; i++)
        X[i] += (dt/6.0)*(k1v[i] + 2*k2v[i] + 2*k3v[i] + k4v[i]);

    // Update t exactly like Fortran
    t = t + dt;
}
