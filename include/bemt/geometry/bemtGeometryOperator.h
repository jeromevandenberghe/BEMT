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
    size_t n_elements;

public:
    GeometryOperator(std::vector<double> radius_vect, std::vector<double> chords_vect, std::vector<double> twists_vect, double radius_hub, double radius_tip, double collective_pitch, size_t n_elements);

    Geometry compute_geometry() const;

};

}

#endif