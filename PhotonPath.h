#ifndef PHOTON_PATH_H
#define PHOTON_PATH_H

#include <vector>

// Visual exaggeration factor (must match PhotonDeflection::VISUAL_GAIN)
static constexpr double VISUAL_GAIN = 1e9; // scale for demonstration

/**
 * Simple 2D vector for photon path visualization
 */
struct Vec2 {
    double x;
    double y;
};

/**
 * Quadratic Bezier interpolation
 *
 * @param p0 Start point
 * @param p1 Control point
 * @param p2 End point
 * @param t  Parameter [0,1]
 */
Vec2 bezier(
    const Vec2& p0,
    const Vec2& p1,
    const Vec2& p2,
    double t
);

/**
 * Builds a GL-friendly curved photon path using
 * exaggerated gravitational deflection.
 *
 * @param impactParam      Closest approach distance (simulation units)
 * @param deflectionAngle  True GR deflection angle (radians)
 *
 * @return Vector of points suitable for GL_LINE_STRIP
 */
std::vector<Vec2> buildPhotonPath(
    double impactParam,
    double deflectionAngle
);

#endif // PHOTON_PATH_H
