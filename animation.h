#ifndef PHOTON_ANIMATION_H
#define PHOTON_ANIMATION_H

#include <vector>
#include "PhotonPath.h"

class PhotonAnimation {
private:
    std::vector<Vec2> photonPath;
    int currentIndex;
    bool isAnimating;
    int windowWidth;
    int windowHeight;
    float zoomLevel;

public:
    PhotonAnimation();
    
    /**
     * Initialize the animation with a photon path
     */
    void setPhotonPath(const std::vector<Vec2>& path);
    
    /**
     * Start the animation
     */
    void start();
    
    /**
     * Stop the animation
     */
    void stop();
    
    /**
     * Reset animation to the beginning
     */
    void reset();
    
    /**
     * Update animation state (called each frame)
     */
    void update();
    
    /**
     * Render the scene
     */
    void render();
    
    /**
     * Handle window resize
     */
    void reshape(int width, int height);
    
    /**
     * Handle keyboard input
     */
    void keyboard(unsigned char key, int x, int y);
    
    /**
     * Get current animation state
     */
    bool getIsAnimating() const { return isAnimating; }
    
    /**
     * Get current photon position
     */
    Vec2 getCurrentPosition() const;
};

// Global animation instance for GLUT callbacks
extern PhotonAnimation* g_animation;

// GLUT callback functions
void displayCallback();
void reshapeCallback(int width, int height);
void timerCallback(int value);
void keyboardCallback(unsigned char key, int x, int y);

/**
 * Initialize GLUT and OpenGL
 */
void initializeGLUT(int argc, char** argv);

#endif // PHOTON_ANIMATION_H
