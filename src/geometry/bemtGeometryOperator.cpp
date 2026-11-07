#include "bemt/geometry/bemtGeometryOperator.h"

namespace bemt
{

GeometryOperator::GeometryOperator(
    std::vector<double> radius_vect,
    std::vector<double> chords_vect,
    std::vector<double> twists_vect,
    double radius_hub,
    double radius_tip,
    double collective_pitch,
    double airfoil_thickness_ratio,
    size_t n_elements,
    size_t n_blades
)
    : radius_vect(radius_vect),
      chords_vect(chords_vect),
      twists_vect(twists_vect),
      radius_hub(radius_hub),
      radius_tip(radius_tip),
      collective_pitch(collective_pitch),
      airfoil_thickness_ratio(airfoil_thickness_ratio),
      n_elements(n_elements),
      n_blades(n_blades)
{
}

Geometry GeometryOperator::compute_geometry() const
{
    Geometry geometry;
    geometry.radius_vect = radius_vect;
    geometry.chords_vect = chords_vect;
    geometry.twists_vect = twists_vect;
    geometry.radius_hub = radius_hub;
    geometry.radius_tip = radius_tip;
    geometry.collective_pitch = collective_pitch;
    geometry.airfoil_thickness_ratio = airfoil_thickness_ratio;
    geometry.n_elements = n_elements;
    geometry.n_blades = n_blades;

    return geometry;
}

} // namespace bemt