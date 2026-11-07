#ifndef BEMTGEOMETRYOPERATOR_H
#define BEMTGEOMETRYOPERATOR_H

#include "bemt/bemt.h"
#include "bemt/geometry/bemtGeometry.h"

#include <vector>
#include <cstddef>

namespace bemt
{

class GeometryOperator
{
protected:
    std::vector<double> radius_vect;
    std::vector<double> chords_vect;
    std::vector<double> twists_vect;
    double radius_hub;
    double radius_tip;
    double collective_pitch;
    double airfoil_thickness_ratio;
    size_t n_elements;
    size_t n_blades;

public:
    GeometryOperator(std::vector<double> radius_vect, std::vector<double> chords_vect, std::vector<double> twists_vect, double radius_hub, double radius_tip, double collective_pitch, double airfoil_thickness_ratio, size_t n_elements, size_t n_blades);

    Geometry compute_geometry() const;

};

}

#endif