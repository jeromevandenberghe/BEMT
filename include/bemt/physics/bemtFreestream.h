#ifndef BEMTFREESTREAM_H
#define BEMTFREESTREAM_H

#include <cmath>

namespace bemt
{

class Freestream
{
private:

    double aoa;
    double vinf;
    double altitude;
    double Omega;

    double _ainf;
    double _rhoinf;
    double _muinf;
    double _pinf;
    double _qinf;
    double _Vinf_norm;
    double _gamma;

public:

    Freestream(double AoA_rad,
               double vinf,
               double altitude,
               double Omega, 
               double gamma = 1.4)
        : aoa(AoA_rad),
          vinf(vinf),
          altitude(altitude),
          Omega(Omega),
          _gamma(gamma)
    {
        update();
    }

    // Getters
    double get_vinf() const {return vinf;}
    double get_AoA() const {return aoa;}
    double get_vinf_axial() const {return vinf * std::cos(aoa);}
    double get_vinf_transverse() const {return vinf * std::sin(aoa);}
    double get_Omega() const {return Omega;}
    double get_speed_of_sound() const {return _ainf;}
    double get_density() const {return _rhoinf;}
    double get_dynamic_viscosity() const {return _muinf;}
    // double get_pressure() const {return _pinf;}
    // double get_dynamic_pressure() const {return _qinf;}

    // Setters
    void set_AoA(double AoA_rad) {aoa = AoA_rad; update();}
    void set_Omega(double omega) {Omega = omega;}

private:

    void update()
    {
        // Computation of the density and dynamic viscosity from altitude
        double T_0 = 288.15;
        double P_0 = 101325;
        double rho_0 = 1.225;
        double a_0 = 340.3;
        double R = 287.05;
        double g = 9.81;
        double gamma = 1.4;
        double L = 0.0065; // Temperature gradient
        double mu_0 = 1.789 * 0.00001;
        double c = 110.4; // Sunderland constant
        double T = T_0 - L * altitude;
        double P = P_0 * pow((T / T_0), g / (L * R));
        _ainf = sqrt(_gamma * R * T);
        _rhoinf = P / (R * T);
        _muinf = mu_0 * (pow((T / T_0), 3.0 / 2.0) * ((T_0 + c) / (T + c)));
        

        // _qinf = 0.5 * _rhoinf * _Vinf_norm * _Vinf_norm;
    }

};

} // namespace bemt

#endif