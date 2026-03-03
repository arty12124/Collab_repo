#include "include/glut.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <sstream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const float GRAVITY = 9.8f;
const float SPRING_CONSTANT = 20.0f;
const float MASS = 1.0f;
const float REST_LENGTH = 250.0f;

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const float VIEWPORT_MARGIN = 50.0f;

float positionR = REST_LENGTH + 70.0f;
float angle = 0.5f;
float velocityR = 0.0f;
float angularVelocity = 0.0f;
float timeStep = 0.016f;
bool isRunning = true;

std::vector<std::pair<float, float>> trajectory;
const int MAX_TRAJECTORY_POINTS = 500;

const float pivotX = WINDOW_WIDTH / 2;
const float pivotY = 10;

const float SPRING_COLOR[3] = { 0.5f, 0.5f, 0.5f };
const float MASS_COLOR[3] = { 1.0f, 0.0f, 0.0f };
const float TRAJECTORY_COLOR[3] = { 0.0f, 0.0f, 1.0f };
const float AXIS_COLOR[3] = { 0.0f, 0.0f, 0.0f };
const float GRID_COLOR[3] = { 0.8f, 0.8f, 0.8f };

void updatePhysics() {
    float x = positionR * sin(angle);
    float y = -positionR * cos(angle);

    trajectory.push_back({ pivotX + x, pivotY - y });
    if (trajectory.size() > MAX_TRAJECTORY_POINTS) {
        trajectory.erase(trajectory.begin());
    }

    float springForce = -SPRING_CONSTANT * (positionR - REST_LENGTH);
    float gravityTangential = -MASS * GRAVITY * sin(angle);
    float gravityRadial = MASS * GRAVITY * cos(angle);

    float radialAcceleration = (springForce + gravityRadial) / MASS -
        positionR * angularVelocity * angularVelocity;
    float angularAcceleration = (gravityTangential - 2 * velocityR * angularVelocity) / positionR;

    velocityR += radialAcceleration * timeStep;
    angularVelocity += angularAcceleration * timeStep;

    positionR += velocityR * timeStep;
    angle += angularVelocity * timeStep;

    velocityR *= 0.999f;
    angularVelocity *= 0.99f;

    if (positionR < REST_LENGTH * 0.1f) {
        positionR = REST_LENGTH * 0.1f;
        velocityR = 0.0f;
    }
}

void drawSpring(float startX, float startY, float endX, float endY, int coils = 10) {
    float dx = endX - startX;
    float dy = endY - startY;
    float length = sqrt(dx * dx + dy * dy);

    if (length < 0.001f) return;

    dx /= length;
    dy /= length;

    const float amplitude = 8.0f;

    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 50; i++) {
        float t = i / 50.0f;
        float along = t * length;
        float perpendicular = sin(t * coils * 2 * M_PI) * amplitude;

        float px = startX + dx * along - dy * perpendicular;
        float py = startY + dy * along + dx * perpendicular;

        glVertex2f(px, py);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3fv(GRID_COLOR);
    const int gridStep = 50;
    for (int x = 0; x <= WINDOW_WIDTH; x += gridStep) {
        glBegin(GL_LINES);
        glVertex2f(x, 0);
        glVertex2f(x, WINDOW_HEIGHT);
        glEnd();
    }
    for (int y = 0; y <= WINDOW_HEIGHT; y += gridStep) {
        glBegin(GL_LINES);
        glVertex2f(0, y);
        glVertex2f(WINDOW_WIDTH, y);
        glEnd();
    }

    glColor3fv(AXIS_COLOR);
    glBegin(GL_LINES);
    glVertex2f(0, WINDOW_HEIGHT / 2);
    glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT / 2);
    glVertex2f(WINDOW_WIDTH / 2, 0);
    glVertex2f(WINDOW_WIDTH / 2, WINDOW_HEIGHT);
    glEnd();

    glColor3fv(TRAJECTORY_COLOR);
    glBegin(GL_LINE_STRIP);
    for (const auto& point : trajectory) {
        glVertex2f(point.first, point.second);
    }
    glEnd();

    float massX = positionR * sin(angle);
    float massY = -positionR * cos(angle);

    float massScreenX = pivotX + massX;
    float massScreenY = pivotY - massY;

    glColor3fv(SPRING_COLOR);
    drawSpring(pivotX, pivotY, massScreenX, massScreenY, 10);

    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(10.0f);
    glBegin(GL_POINTS);
    glVertex2f(pivotX, pivotY);
    glEnd();

    glColor3fv(MASS_COLOR);
    glPointSize(20.0f);
    glBegin(GL_POINTS);
    glVertex2f(massScreenX, massScreenY);
    glEnd();

    glColor3f(1.0f, 0.5f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(massScreenX, massScreenY);
    glVertex2f(massScreenX + 15 * sin(angle), massScreenY - 15 * cos(angle));
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2f(20, 20);

    std::ostringstream oss;
    oss << "Spring length: " << positionR << " Angle: " << (angle * 180 / M_PI) << "°";
    std::string info = oss.str();

    for (char c : info) {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, c);
    }

    glRasterPos2f(20, WINDOW_HEIGHT - 20);
    std::string controls = "Controls: SPACE - pause/resume, R - reset, ESC - exit";
    for (char c : controls) {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, c);
    }

    glFlush();
}

void timer(int value) {
    if (isRunning) {
        updatePhysics();
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case ' ':
        isRunning = !isRunning;
        break;
    case 'r':
        positionR = REST_LENGTH + 70.0f;
        angle = 0.5f;
        velocityR = 0.0f;
        angularVelocity = 0.0f;
        trajectory.clear();
        break;
    case 27:
        exit(0);
        break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Spring Pendulum - Mass Oscillations");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, WINDOW_HEIGHT, 0);

    glViewport(VIEWPORT_MARGIN, VIEWPORT_MARGIN,
        WINDOW_WIDTH - 2 * VIEWPORT_MARGIN,
        WINDOW_HEIGHT - 2 * VIEWPORT_MARGIN);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, timer, 0);

    float initialX = positionR * sin(angle);
    float initialY = -positionR * cos(angle);
    trajectory.push_back({ pivotX + initialX, pivotY - initialY });

    std::cout << "Controls:\n";
    std::cout << "Space - pause/resume\n";
    std::cout << "R - reset system\n";
    std::cout << "ESC - exit\n";

    glutMainLoop();
    return 0;
}