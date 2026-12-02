
#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>

const int WINDOW_W = 1000;
const int WINDOW_H = 650;

float eastCarX = 80.0f;
float westCarX = 900.0f;
float carSpeed = 2.0f;

bool paused = false;
bool nightMode = false;

enum SignalState { RED, GREEN, YELLOW };

SignalState signalState = RED;
int signalTimer = 0;

// Set Color
void setColor(float r, float g, float b) {
    glColor3f(r, g, b);
}

// Draw Rectangle
void rectangle(float x1, float y1, float x2, float y2,
               float r, float g, float b) {

    setColor(r, g, b);

    glBegin(GL_QUADS);

    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);

    glEnd();
}

// Draw Circle
void circle(float cx, float cy, float radius,
            float r, float g, float b) {

    setColor(r, g, b);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(cx, cy);

    for (int i = 0; i <= 60; i++) {

        float angle = 2.0f * 3.1415926f * i / 60.0f;

        glVertex2f(
            cx + cos(angle) * radius,
            cy + sin(angle) * radius
        );
    }

    glEnd();
}

// Draw Line
void line(float x1, float y1, float x2, float y2,
          float r, float g, float b,
          float width = 1.0f) {

    setColor(r, g, b);

    glLineWidth(width);

    glBegin(GL_LINES);

    glVertex2f(x1, y1);
    glVertex2f(x2, y2);

    glEnd();

    glLineWidth(1.0f);
}

// Display Text
void text(float x, float y, const char* value,
          float r, float g, float b) {

    setColor(r, g, b);

    glRasterPos2f(x, y);

    for (const char* p = value; *p; p++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *p);
    }
}

// Sun and Moon
void drawSunOrMoon() {

    if (!nightMode) {

        circle(875, 565, 35,
               1.0f, 0.82f, 0.12f);

        for (int i = 0; i < 8; i++) {

            float a = i * 3.1415926f / 4.0f;

            line(
                875 + cos(a) * 43,
                565 + sin(a) * 43,
                875 + cos(a) * 55,
                565 + sin(a) * 55,
                1.0f, 0.82f, 0.12f, 3.0f
            );
        }
    }
    else {

        circle(875, 565, 30,
               0.95f, 0.95f, 0.82f);

        circle(888, 575, 27,
               0.08f, 0.10f, 0.20f);

        for (int i = 0; i < 18; i++) {

            float x = 70 + (i * 47) % 850;
            float y = 390 + (i * 31) % 220;

            circle(x, y, 2.0f,
                   1.0f, 1.0f, 0.85f);
        }
    }
}

// Background and Buildings
void drawBackground() {

    if (nightMode)
        rectangle(0, 0, 1000, 650,
                  0.035f, 0.055f, 0.13f);
    else
        rectangle(0, 0, 1000, 650,
                  0.48f, 0.78f, 0.96f);

    drawSunOrMoon();

    rectangle(
        0, 325, 1000, 410,
        nightMode ? 0.10f : 0.62f,
        nightMode ? 0.12f : 0.66f,
        nightMode ? 0.22f : 0.70f
    );

    float bx[5] = {35, 165, 300, 690, 820};
    float bw[5] = {95, 105, 115, 100, 130};
    float bh[5] = {205, 255, 185, 235, 200};

    for (int i = 0; i < 5; i++) {

        float baseY = 410;

        float r = nightMode ? 0.16f : 0.72f;
        float g = nightMode ? 0.19f : 0.73f;
        float b = nightMode ? 0.30f : 0.78f;

        rectangle(
            bx[i], baseY,
            bx[i] + bw[i],
            baseY + bh[i],
            r, g, b
        );

        rectangle(
            bx[i] + 7,
            baseY + bh[i] - 10,
            bx[i] + bw[i] - 7,
            baseY + bh[i] - 17,
            nightMode ? 0.30f : 0.48f,
            nightMode ? 0.34f : 0.53f,
            nightMode ? 0.48f : 0.58f
        );

        for (float wx = bx[i] + 15;
             wx < bx[i] + bw[i] - 8;
             wx += 25) {

            for (float wy = baseY + 22;
                 wy < baseY + bh[i] - 25;
                 wy += 35) {

                if (nightMode) {

                    rectangle(
                        wx, wy, wx + 11, wy + 17,
                        1.0f, 0.82f, 0.35f
                    );
                }
                else {

                    rectangle(
                        wx, wy, wx + 11, wy + 17,
                        0.25f, 0.55f, 0.72f
                    );
                }
            }
        }
    }

    rectangle(
        0, 0, 1000, 325,
        nightMode ? 0.08f : 0.30f,
        nightMode ? 0.20f : 0.52f,
        nightMode ? 0.12f : 0.28f
    );

    rectangle(0, 325, 1000, 350,
              0.62f, 0.60f, 0.55f);
}

// Draw Tree
void drawTree(float x, float y) {

    rectangle(
        x - 6, y, x + 6, y + 42,
        0.36f, 0.20f, 0.08f
    );

    circle(x, y + 58, 25,
           0.08f, 0.43f, 0.16f);

    circle(x - 16, y + 48, 17,
           0.10f, 0.50f, 0.18f);

    circle(x + 16, y + 48, 17,
           0.10f, 0.50f, 0.18f);
}

// Street Furniture
void drawStreetFurniture() {

    drawTree(125, 350);
    drawTree(610, 350);
    drawTree(945, 350);

    // Street Lamps
    int lampPositions[2] = {250, 750};

    for (int i = 0; i < 2; i++) {

        int x = lampPositions[i];

        rectangle(
            x - 3, 350, x + 3, 455,
            0.18f, 0.18f, 0.20f
        );

        line(
            x, 455, x + 18, 465,
            0.18f, 0.18f, 0.20f, 4
        );

        circle(
            x + 20, 466, 8,
            nightMode ? 1.0f : 0.92f,
            nightMode ? 0.85f : 0.92f,
            nightMode ? 0.40f : 0.75f
        );
    }
}

// Draw Road
void drawRoad() {

    rectangle(0, 75, 1000, 325,
              0.18f, 0.19f, 0.21f);

    rectangle(0, 65, 1000, 75,
              0.68f, 0.66f, 0.61f);

    rectangle(0, 325, 1000, 335,
              0.68f, 0.66f, 0.61f);

    // Road Divider
    for (int x = 10; x < 1000; x += 75) {

        rectangle(
            x, 197, x + 42, 203,
            0.95f, 0.88f, 0.35f
        );
    }

    line(0, 85, 1000, 85,
         0.95f, 0.95f, 0.95f, 2);

    line(0, 315, 1000, 315,
         0.95f, 0.95f, 0.95f, 2);

    // Zebra Crossing
    for (int i = 0; i < 6; i++) {

        rectangle(
            455 + i * 13, 85,
            463 + i * 13, 130,
            0.92f, 0.92f, 0.92f
        );
    }
}

// Draw Car
void drawCar(float x, float y, bool eastbound,
             float r, float g, float b) {

    glPushMatrix();

    glTranslatef(x, y, 0);

    if (!eastbound) {
        glScalef(-1.0f, 1.0f, 1.0f);
    }

    // Car Body
    rectangle(-42, 0, 42, 25, r, g, b);

    // Car Roof
    setColor(
        r * 0.82f,
        g * 0.82f,
        b * 0.82f
    );

    glBegin(GL_POLYGON);

    glVertex2f(-25, 25);
    glVertex2f(-14, 43);
    glVertex2f(20, 43);
    glVertex2f(32, 25);

    glEnd();

    // Windows
    rectangle(-11, 28, 1, 39,
              0.60f, 0.83f, 0.95f);

    rectangle(5, 28, 22, 39,
              0.60f, 0.83f, 0.95f);

    // Wheels
    circle(-25, 0, 10,
           0.04f, 0.04f, 0.05f);

    circle(25, 0, 10,
           0.04f, 0.04f, 0.05f);

    circle(-25, 0, 4,
           0.65f, 0.65f, 0.68f);

    circle(25, 0, 4,
           0.65f, 0.65f, 0.68f);

    // Headlight
    rectangle(38, 12, 43, 20,
              1.0f, 0.95f, 0.55f);

    glPopMatrix();
}

// Traffic Light
void drawTrafficLight() {

    rectangle(525, 335, 533, 500,
              0.16f, 0.16f, 0.17f);

    rectangle(505, 480, 553, 590,
              0.10f, 0.10f, 0.11f);

    // Red Light
    circle(
        529, 565, 13,
        signalState == RED ? 1.0f : 0.25f,
        0.05f,
        0.05f
    );

    // Yellow Light
    circle(
        529, 535, 13,
        signalState == YELLOW ? 1.0f : 0.25f,
        signalState == YELLOW ? 0.75f : 0.25f,
        0.03f
    );

    // Green Light
    circle(
        529, 505, 13,
        0.05f,
        signalState == GREEN ? 1.0f : 0.25f,
        signalState == GREEN ? 0.10f : 0.25f
    );

    const char* stateName;

    if (signalState == RED)
        stateName = "RED";
    else if (signalState == GREEN)
        stateName = "GREEN";
    else
        stateName = "YELLOW";

    text(565, 545, stateName,
         0.08f, 0.08f, 0.08f);
}

// Status Information
void drawStatus() {

    rectangle(15, 590, 355, 635,
              0.05f, 0.07f, 0.10f);

    char info[120];

    sprintf(
        info,
        "Speed: %.1fx | %s | %s",
        carSpeed,
        paused ? "PAUSED" : "RUNNING",
        nightMode ? "NIGHT" : "DAY"
    );

    text(28, 607, info,
         1.0f, 1.0f, 1.0f);

    text(
        20, 25,
        "SPACE: Pause  D: Day  N: Night  +/-: Speed  R: Reset  ESC: Exit",
        1.0f, 1.0f, 1.0f
    );
}

// Display Function
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawBackground();
    drawStreetFurniture();
    drawRoad();
    drawTrafficLight();

    // Red Car
    drawCar(
        eastCarX, 235, true,
        0.85f, 0.12f, 0.12f
    );

    // Blue Car
    drawCar(
        westCarX, 145, false,
        0.12f, 0.30f, 0.88f
    );

    drawStatus();

    glutSwapBuffers();
}

// Car Stop Conditions
bool shouldStopEastbound() {

    return signalState != GREEN &&
           eastCarX < 465.0f &&
           eastCarX > 360.0f;
}

bool shouldStopWestbound() {

    return signalState != GREEN &&
           westCarX > 570.0f &&
           westCarX < 680.0f;
}

// Animation Update
void update(int value) {

    const int dt = 16;

    if (!paused) {

        signalTimer += dt;

        // Traffic Signal Timing
        if (signalState == RED &&
            signalTimer >= 5000) {

            signalState = GREEN;
            signalTimer = 0;
        }

        else if (signalState == GREEN &&
                 signalTimer >= 5000) {

            signalState = YELLOW;
            signalTimer = 0;
        }

        else if (signalState == YELLOW &&
                 signalTimer >= 2000) {

            signalState = RED;
            signalTimer = 0;
        }

        float step = carSpeed;

        // Move Cars
        if (!shouldStopEastbound()) {
            eastCarX += step;
        }

        if (!shouldStopWestbound()) {
            westCarX -= step;
        }

        // Reset Car Position
        if (eastCarX > 1060) {
            eastCarX = -80;
        }

        if (westCarX < -80) {
            westCarX = 1080;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// Keyboard Controls
void keyboard(unsigned char key, int x, int y) {

    switch (key) {

        case 27:
            exit(0);
            break;

        case ' ':
            paused = !paused;
            break;

        case 'd':
        case 'D':
            nightMode = false;
            break;

        case 'n':
        case 'N':
            nightMode = true;
            break;

        case '+':
        case '=':
            carSpeed += 0.5f;

            if (carSpeed > 8.0f)
                carSpeed = 8.0f;

            break;

        case '-':
        case '_':
            carSpeed -= 0.5f;

            if (carSpeed < 0.5f)
                carSpeed = 0.5f;

            break;

        case 'r':
        case 'R':

            eastCarX = 80.0f;
            westCarX = 900.0f;

            carSpeed = 2.0f;

            paused = false;
            nightMode = false;

            signalState = RED;
            signalTimer = 0;

            break;
    }

    glutPostRedisplay();
}

// Reshape Function
void reshape(int width, int height) {

    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, 1000, 0, 650);

    glMatrixMode(GL_MODELVIEW);
}

// Main Function
int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(
        WINDOW_W, WINDOW_H
    );

    glutInitWindowPosition(100, 50);

    glutCreateWindow(
        "Interactive 2D City Traffic Simulation"
    );

    glClearColor(
        0.5f, 0.8f, 0.95f, 1.0f
    );

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}

