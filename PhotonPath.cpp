#include "PhotonPath.h"
#include <iostream>
#include <cmath>
/**
 * Quadratic Bezier curve
 */
Vec2 bezier(
    const Vec2 &p0,
    const Vec2 &p1,
    const Vec2 &p2,
    double t)
{
    double u = 1.0 - t;

    return {
        u * u * p0.x + 2.0 * u * t * p1.x + t * t * p2.x,
        u * u * p0.y + 2.0 * u * t * p1.y + t * t * p2.y};
}

std::vector<Vec2> buildPhotonPath(
    double impactParam,
    double deflectionAngle)
{
    if (impactParam <= 0 || deflectionAngle <= 0)
    {
        return {}; // Return empty path for invalid inputs
    }

    constexpr double L = 10.0; // Simulation / GL units

    double visualAngle = deflectionAngle;
    double d = L * std::tanh(visualAngle);
    std::cout << "visualAngle: " << visualAngle << "\n";
    std::cout << "d: " << d << "\n";
    // Define Bezier control points
    Vec2 p0{-L, impactParam};
    Vec2 p1{0.0, impactParam - d};
    Vec2 p2{L, impactParam - 2.0 * d};

    std::vector<Vec2> path;
    const int segments = 100;
    path.reserve(segments + 1);

    for (int i = 0; i <= segments; ++i)
    {
        double t = static_cast<double>(i) / segments;
        path.push_back(bezier(p0, p1, p2, t));
    }

    return path;
}
