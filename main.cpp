#include "Photon.h"
#include "PhotonPath.h"
#include "animation.h"
#include <iostream>
#include <GL/glut.h>

int main(int argc, char** argv)
{
    PhotonDeflection deflection;
    deflection.promptUserInput();

    // Calculate deflection angle from user input
    double deflectionAngle = deflection.calculateDeflectionAngle();
    
    // Build photon path
    double impactParam = 1.0; // GL units
    auto path = buildPhotonPath(impactParam, deflectionAngle);
    
    std::cout << "\nPhoton path coordinates:\n";
    for (const auto &p : path)
    {
        std::cout << p.x << ", " << p.y << '\n';
    }
    
    std::cout << "\nDeflection analysis:\n";
    deflection.displayResult();
    
    std::cout << "\n=== Starting animation ===\n";
    std::cout << "Controls:\n";
    std::cout << "  SPACE - Start/Pause animation\n";
    std::cout << "  R     - Reset animation\n";
    std::cout << "  Q/ESC - Quit\n\n";
    
    // Initialize animation
    g_animation = new PhotonAnimation();
    g_animation->setPhotonPath(path);
    g_animation->start();
    
    // Initialize GLUT
    initializeGLUT(argc, argv);
    
    // Start animation loop
    glutMainLoop();
    
    delete g_animation;
    return 0;
}
