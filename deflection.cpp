#include "Photon.h"
#include <iostream>
#include <cmath>

PhotonDeflection::PhotonDeflection()
    : mass(0.0), impactParam(0.0) {}

void PhotonDeflection::promptUserInput()
{
    std::cout << "Enter mass of the star (kg): ";
    std::cin >> mass;

    std::cout << "Enter closest distance of approach (m): ";

    std::cin >> impactParam;
}
double PhotonDeflection::calculateDeflectionAngle() const
{
    if (impactParam <= 0 || mass <= 0)
    {
        std::cerr << "Invalid input values.\n";
        return 0.0;
    }

    return (4.0 * G * mass) / (c * c * impactParam);
}

void PhotonDeflection::displayResult() const
{
    double actualAngle = calculateDeflectionAngle();
    double scaledAngle = actualAngle;
    double visualAngle = actualAngle;

    std::cout << "Photon deflection angle (actual): "
              << actualAngle << " radians\n";

    std::cout << "Photon deflection angle (scaled 2:10 for demo): "
              << scaledAngle << " radians\n";
    std::cout << "Photon deflection angle (visual exaggeration): "
              << visualAngle << " radians\n";
}
