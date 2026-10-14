#include "bemt/physics/bemtPolar.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace bemt
{

Polar::Polar(const std::vector<double>& Re_vect,
             const std::vector<double>& alpha_vect,
             const std::vector<double>& cl_matrix,
             const std::vector<double>& cd_matrix)
    : _Re_vect(Re_vect),
      _alpha_vect(alpha_vect),
      _cl_matrix(cl_matrix),
      _cd_matrix(cd_matrix)
{
    if (_Re_vect.size() < 2 || _alpha_vect.size() < 2 ||
        _cl_matrix.size() != _Re_vect.size() * _alpha_vect.size() ||
        _cd_matrix.size() != _cl_matrix.size())
        throw std::runtime_error("BEMT Polar: invalid polar dimensions");

    for (std::size_t i = 1; i < _Re_vect.size(); i++)
        if (!std::isfinite(_Re_vect[i - 1]) || !std::isfinite(_Re_vect[i]) ||
            _Re_vect[i] <= _Re_vect[i - 1])
            throw std::runtime_error("BEMT Polar: invalid Reynolds grid");

    for (std::size_t i = 1; i < _alpha_vect.size(); i++)
        if (!std::isfinite(_alpha_vect[i - 1]) || !std::isfinite(_alpha_vect[i]) ||
            _alpha_vect[i] <= _alpha_vect[i - 1])
            throw std::runtime_error("BEMT Polar: invalid angle grid");

    for (std::size_t i = 0; i < _cl_matrix.size(); i++)
        if (!std::isfinite(_cl_matrix[i]) || !std::isfinite(_cd_matrix[i]))
            throw std::runtime_error("BEMT Polar: invalid polar coefficients");
}

std::pair<double, double> Polar::interpolate(double Re, double alpha) const
{
    if (!std::isfinite(Re) || !std::isfinite(alpha))
        throw std::runtime_error("BEMT Polar: invalid interpolation coordinates");

    alpha = std::atan2(std::sin(alpha), std::cos(alpha));

    auto Re_it = std::upper_bound(_Re_vect.begin(), _Re_vect.end(), Re);
    auto alpha_it = std::upper_bound(_alpha_vect.begin(), _alpha_vect.end(), alpha);

    std::size_t i = std::clamp(static_cast<std::size_t>(Re_it - _Re_vect.begin()),
                               std::size_t(1), _Re_vect.size() - 1) - 1;
    std::size_t j = std::clamp(static_cast<std::size_t>(alpha_it - _alpha_vect.begin()),
                               std::size_t(1), _alpha_vect.size() - 1) - 1;

    double t = (Re - _Re_vect[i]) / (_Re_vect[i + 1] - _Re_vect[i]);
    double u = (alpha - _alpha_vect[j]) / (_alpha_vect[j + 1] - _alpha_vect[j]);

    std::size_t n_alpha = _alpha_vect.size();
    std::size_t k = i * n_alpha + j;

    double cl = (1.0 - t) * ((1.0 - u) * _cl_matrix[k] + u * _cl_matrix[k + 1]) +
                t * ((1.0 - u) * _cl_matrix[k + n_alpha] + u * _cl_matrix[k + n_alpha + 1]);

    double cd = (1.0 - t) * ((1.0 - u) * _cd_matrix[k] + u * _cd_matrix[k + 1]) +
                t * ((1.0 - u) * _cd_matrix[k + n_alpha] + u * _cd_matrix[k + n_alpha + 1]);

    return {cl, cd};
}

} // namespace bemt