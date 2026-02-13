#include "animation.h"
#include <GL/glut.h>
#include <iostream>
#include <cmath>

PhotonAnimation *g_animation = nullptr;

PhotonAnimation::PhotonAnimation()
    : currentIndex(0),
      isAnimating(false),
      windowWidth(800),
      windowHeight(600),
      zoomLevel(1.0f) {}

void PhotonAnimation::setPhotonPath(const std::vector<Vec2> &path)
{
    photonPath = path;
    currentIndex = 0;
}

void PhotonAnimation::start()
{
    isAnimating = true;
    currentIndex = 0;
}

void PhotonAnimation::stop()
{
    isAnimating = false;
}

void PhotonAnimation::reset()
{
    currentIndex = 0;
    isAnimating = false;
}

void PhotonAnimation::update()
{
    if (!isAnimating || photonPath.empty())
    {
        return;
    }

    // Advance to next point
    currentIndex++;
    if (currentIndex >= static_cast<int>(photonPath.size()))
    {
        currentIndex = 0; // Loop animation
    }
}

void PhotonAnimation::render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Set up camera to view the path
    gluLookAt(0, 0, 15, // camera position
              0, 0, 0,  // look at
              0, 1, 0); // up vector

    // Draw the complete photon path in light blue
    glColor3f(0.3f, 0.7f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    for (const auto &p : photonPath)
    {
        glVertex3f(p.x, p.y, 0.0f);
    }
    glEnd();

    // Draw path points as small dots
    glPointSize(3.0f);
    glColor3f(0.2f, 0.5f, 0.8f);
    glBegin(GL_POINTS);
    for (const auto &p : photonPath)
    {
        glVertex3f(p.x, p.y, 0.0f);
    }
    glEnd();

    // Draw the animated photon
    if (!photonPath.empty())
    {
        Vec2 current = getCurrentPosition();

        // Draw red sphere for photon
        glColor3f(1.0f, 0.0f, 0.0f);
        glPushMatrix();
        glTranslatef(current.x, current.y, 0.0f);
        glutSolidSphere(0.15, 16, 16);
        glPopMatrix();

        // Draw star at origin (source)
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        
        // Yellow core star
        glColor3f(1.0f, 0.9f, 0.2f);
        glutSolidSphere(0.8, 32, 32);
        
        // Glow effect around star
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glColor4f(1.0f, 0.8f, 0.0f, 0.4f);
        glutSolidSphere(1.2, 24, 24);
        glDisable(GL_BLEND);
        
        glPopMatrix();

        // Draw observer at destination (right side)
        glPushMatrix();
        glTranslatef(10.5f, photonPath.back().y, 0.0f);
        
        // Green cube for observer
        glColor3f(0.2f, 1.0f, 0.2f);
        glutSolidCube(0.6);
        
        // Draw antenna on observer
        glColor3f(0.8f, 0.8f, 0.8f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex3f(0.0f, 0.4f, 0.0f);
        glVertex3f(0.0f, 0.9f, 0.0f);
        glEnd();
        
        glPopMatrix();
    }

    // Draw coordinate axes
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    // X axis (red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-12.0f, 0.0f, 0.0f);
    glVertex3f(12.0f, 0.0f, 0.0f);
    // Y axis (green)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, -2.0f, 0.0f);
    glVertex3f(0.0f, 2.0f, 0.0f);
    glEnd();

    // Draw labels/info text
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos3f(-11.0f, 1.5f, 0.0f);
    std::string status = isAnimating ? "ANIMATING" : "PAUSED";
    for (char c : status)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    glRasterPos3f(-11.0f, -1.8f, 0.0f);
    std::string progress = "Progress: " + std::to_string(currentIndex) + "/" + std::to_string(photonPath.size());
    for (char c : progress)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }

    glutSwapBuffers();
}

void PhotonAnimation::reshape(int width, int height)
{
    windowWidth = width;
    windowHeight = height;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = static_cast<float>(width) / static_cast<float>(height);
    gluPerspective(45.0f, aspect, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

void PhotonAnimation::keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case ' ': // Space to toggle animation
        isAnimating = !isAnimating;
        break;
    case 'r': // Reset
        reset();
        break;
    case 'q': // Quit
        exit(0);
        break;
    case 27: // Escape
        exit(0);
        break;
    }
}

Vec2 PhotonAnimation::getCurrentPosition() const
{
    if (photonPath.empty())
    {
        return {0.0, 0.0};
    }
    return photonPath[currentIndex];
}

// GLUT Callback implementations
void displayCallback()
{
    if (g_animation)
    {
        g_animation->render();
    }
}

void reshapeCallback(int width, int height)
{
    if (g_animation)
    {
        g_animation->reshape(width, height);
    }
}

void timerCallback(int value)
{
    if (g_animation)
    {
        g_animation->update();
        glutPostRedisplay();
    }
    glutTimerFunc(50, timerCallback, 0); // 50ms ~ 20 FPS
}

void keyboardCallback(unsigned char key, int x, int y)
{
    if (g_animation)
    {
        g_animation->keyboard(key, x, y);
    }
}

void initializeGLUT(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Photon Deflection Animation");

    // Set OpenGL properties
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    // Set lighting
    GLfloat light_position[] = {5.0f, 5.0f, 10.0f, 0.0f};
    GLfloat light_ambient[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat light_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);

    // Register callbacks
    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);
    glutTimerFunc(50, timerCallback, 0);
}
