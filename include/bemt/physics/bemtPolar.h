#ifndef BEMTPOLAR_H
#define BEMTPOLAR_H

#include <vector>
#include <utility>

namespace bemt
{

class Polar
{
private:

    std::vector<double> _Re_vect;
    std::vector<double> _alpha_vect;
    std::vector<double> _cl_matrix;
    std::vector<double> _cd_matrix;

public:

    Polar(const std::vector<double>& Re_vect,
          const std::vector<double>& alpha_vect,
          const std::vector<double>& cl_matrix,
          const std::vector<double>& cd_matrix);

    std::pair<double, double> interpolate(double Re, double alpha) const;

};

} // namespace bemt

#endif