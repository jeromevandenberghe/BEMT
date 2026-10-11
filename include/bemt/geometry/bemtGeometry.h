#ifndef BEMTGEOMETRY_H
#define BEMTGEOMETRY_H

#include <cstddef>
#include <vector>

namespace bemt
{

class Geometry
{
public:

    std::vector<double> radius_vect;
    std::vector<double> chords_vect;
    std::vector<double> twists_vect;

    double radius_hub = 0.0;
    double radius_tip = 0.0;
    double collective_pitch = 0.0;
    std::size_t n_elements = 0;

    double* get_radius_vect() {return radius_vect.data();}
    const double* get_radius_vect() const {return radius_vect.data();}

    double* get_chords_vect() {return chords_vect.data();}
    const double* get_chords_vect() const {return chords_vect.data();}

    double* get_twists_vect() {return twists_vect.data();}
    const double* get_twists_vect() const {return twists_vect.data();}

    double get_radius_hub() const {return radius_hub;}
    double get_radius_tip() const {return radius_tip;}
    double get_collective_pitch() const {return collective_pitch;}
    std::size_t get_n_elements() const {return n_elements;}

};

} // namespace bemt

#endif