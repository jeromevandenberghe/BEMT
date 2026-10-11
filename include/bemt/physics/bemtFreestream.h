#ifndef BEMTFREESTREAM_H
#define BEMTFREESTREAM_H

namespace bemt
{

class Freestream
{
private:

    double aoa;
    double minf;
    double Omega;

    double _ainf;
    double _rhoinf;
    double _pinf;
    double _qinf;
    double _Vinf_norm;
    double _gamma;

public:

    Freestream(double Mach, double AoA_rad,
               double Omega, double gamma = 1.4)
        : aoa(AoA_rad),
          minf(Mach),
          Omega(Omega),
          _gamma(gamma)
    {
        update();
    }

    // Getters
    double get_Mach() const {return minf;}
    double get_AoA() const {return aoa;}
    double get_Omega() const {return Omega;}
    double get_speed_of_sound() const {return _ainf;}
    double get_velocity() const {return _Vinf_norm;}
    double get_density() const {return _rhoinf;}
    double get_pressure() const {return _pinf;}
    double get_dynamic_pressure() const {return _qinf;}

    // Setters
    void set_AoA(double AoA_rad) {aoa = AoA_rad; update();}
    void set_Mach(double Mach) {minf = Mach; update();}
    void set_Omega(double omega) {Omega = omega;}

private:

    void update()
    {
        _rhoinf = 1.0;
        _ainf = 1.0;

        _Vinf_norm = minf * _ainf;

        _pinf = (_ainf * _ainf * _rhoinf) / _gamma;

        _qinf = 0.5 * _rhoinf * _Vinf_norm * _Vinf_norm;
    }

};

} // namespace bemt

#endif