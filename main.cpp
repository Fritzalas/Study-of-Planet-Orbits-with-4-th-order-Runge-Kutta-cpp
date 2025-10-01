#include <iostream>
#include <fstream>
#include <vector>
#include "RKForce2.h"

using namespace std;

// RK integration (mirrors Fortran "rk" subroutine)
void rk(RKForce2 &rkf, double ti, double tf, int Nt, vector<double> &t, vector< vector<double> > &x, const vector<double>& x0) {
    double dt = (tf - ti)/(Nt-1);
    double ts = ti;
    vector<double> xs = x0;

    t[0] = ti;
    x[0] = x0;

    for(int i=1; i<Nt; i++){
        rkf.rkstep(ts, xs, dt);
        t[i] = ts;
        x[i] = xs;
    }
}

int main() {
    RKForce2 rkf;

    int Nt;
    double ti, tf;
    vector<double> x0(RKForce2::NEQ);

    // User input
    cout << "Enter k1 and k2: ";
    cin >> rkf.k1 >> rkf.k2;

    cout << "Enter Nt: ";
    cin >> Nt;

    cout << "Enter ti and tf: ";
    cin >> ti >> tf;

    cout << "Enter initial values (x0[4]): ";
    for(int i=0;i<RKForce2::NEQ;i++) cin >> x0[i];

    // Allocate arrays
    vector<double> t(Nt);
    vector< vector<double> > x(Nt, vector<double>(RKForce2::NEQ));

    // Run RK4 integration
    rk(rkf, ti, tf, Nt, t, x, x0);

    // Write output to voli.dat
    ofstream file("voli.dat");
    for(int i=0;i<Nt;i++){
        file << t[i] << " ";
        for(int j=0;j<RKForce2::NEQ;j++) file << x[i][j] << " ";
        file << rkf.energy(t[i], x[i]) << "\n";
    }
    file.close();

    cout << "Simulation complete. Data saved to voli.dat\n";
    return 0;
}
