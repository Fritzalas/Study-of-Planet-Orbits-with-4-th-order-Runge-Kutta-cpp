#ifndef RKFORCE2_H
#define RKFORCE2_H

#include <vector>

class RKForce2 {
public:
    static const int NEQ = 4;

    double k1, k2, k3, k4;
    double r; // internal use

    // Constructor
    RKForce2(double k1_val = 0.0, double k2_val = 0.0);

    // Derivative function (dX/dt)
    std::vector<double> f(double t, const std::vector<double>& X);

    // Energy function
    double energy(double t, const std::vector<double>& X);

    // Single RK4 step (updates both t and X exactly like Fortran)
    void rkstep(double &t, std::vector<double>& X, double dt);
};

#endif // RKFORCE2_H
