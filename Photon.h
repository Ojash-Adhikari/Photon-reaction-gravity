#ifndef PHOTON_DEFLECTION_H
#define PHOTON_DEFLECTION_H

class PhotonDeflection
{
    static constexpr double DEMO_SCALE = 0.2;
    static constexpr double VISUAL_GAIN = 1e9;

private:
    // Physical constants (SI units)
    // static constexpr double G = 6.674e-11; // m^3 kg^-1 s^-2
    // static constexpr double c = 3.0e8;     // m/s

    static constexpr double G = 1;         // scaled
    static constexpr double c = 1;         // scaled

    double mass;        // Mass of the star (kg)
    double impactParam; // Closest approach distance (m)

public:
    /**
     * This calculation assumes that the mass of the object can
     * increase in a linear fashion without the object collapsing
     * into itself at any point (i.e., no black hole formation).
     */
    PhotonDeflection();

    void promptUserInput();
    double calculateDeflectionAngle() const;
    void displayResult() const;
};

#endif // PHOTON_DEFLECTION_H
