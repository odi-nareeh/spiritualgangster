#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <cstdlib>

// Structure for fish and sharks
struct Fish {
    float x, y, z, speed;
    bool isShark;
};

// Structure for bubbles
struct Bubble {
    float x, y, z, speed;
};

// Lists for fish, sharks, and bubbles
std::vector<Fish> fishList;
std::vector<Bubble> bubbleList;

// Initialize fish and sharks
void initFish(int numFish, int numSharks) {
    for (int i = 0; i < numFish; i++) {
        fishList.push_back({(float)(rand() % 20 - 10), (float)(rand() % 5 - 2), (float)(rand() % 10 - 5), 0.01f + static_cast<float>(rand()) / RAND_MAX * 0.02f, false});
    }
    for (int i = 0; i < numSharks; i++) {
        fishList.push_back({(float)(rand() % 20 - 10), (float)(rand() % 5 - 2), (float)(rand() % 10 - 5), 0.02f, true});
    }
}

// Initialize bubbles
void initBubbles(int num) {
    for (int i = 0; i < num; i++) {
        bubbleList.push_back({(float)(rand() % 10 - 5), (float)(rand() % 5 - 2), (float)(rand() % 5 - 2), 0.01f + static_cast<float>(rand()) / RAND_MAX * 0.02f});
    }
}

// Draw fish with fins and tail
void drawFish(float x, float y, float z, bool isShark) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    if (isShark)
        glColor3f(0.5f, 0.5f, 0.5f);  // Gray for sharks
    else
        glColor3f(1.0f, 0.5f, 0.0f);  // Orange for fish

    glutSolidSphere(0.3, 10, 10); // Fish body

    // Tail
    glPushMatrix();
    glTranslatef(-0.3, 0, 0);
    glScalef(0.5, 1, 1);
    glutSolidSphere(0.15, 8, 8);
    glPopMatrix();

    // Fins
    glPushMatrix();
    glTranslatef(0, 0.2, 0);
    glScalef(1, 0.5, 1);
    glutSolidSphere(0.1, 6, 6);
    glPopMatrix();

    glPopMatrix();
}

// Draw bubbles
void drawBubble(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(0.7f, 0.9f, 1.0f);
    glutSolidSphere(0.1, 8, 8);
    glPopMatrix();
}

// Draw coral reef
void drawCoralReef() {
    glPushMatrix();
    glTranslatef(0, -3, -5);
    glColor3f(0.8f, 0.3f, 0.1f);

    for (float x = -5; x <= 5; x += 1) {
        for (float z = -5; z <= 0; z += 1) {
            glPushMatrix();
            glTranslatef(x, 0, z);
            glutSolidSphere(0.3, 8, 8);
            glPopMatrix();
        }
    }
    
    glPopMatrix();
}

// Draw water surface effect
void drawWaterSurface() {
    glPushMatrix();
    glColor4f(0.0f, 0.7f, 1.0f, 0.3f);
    glBegin(GL_QUADS);
    for (float x = -10; x < 10; x += 1) {
        for (float z = -10; z < 10; z += 1) {
            float wave = sin(glutGet(GLUT_ELAPSED_TIME) / 500.0 + x * z * 0.01) * 0.1;
            glVertex3f(x, 3 + wave, z);
            glVertex3f(x + 1, 3 + wave, z);
            glVertex3f(x + 1, 3 + wave, z + 1);
            glVertex3f(x, 3 + wave, z + 1);
        }
    }
    glEnd();
    glPopMatrix();
}

// Update fish movement
void updateFish() {
    for (auto &fish : fishList) {
        fish.x += fish.speed;
        fish.y = 0.5f * sin(fish.x * 0.3); // Wave-like movement
        if (fish.x > 10) fish.x = -10;
    }
}

// Update bubbles
void updateBubbles() {
    for (auto &bubble : bubbleList) {
        bubble.y += bubble.speed;
        if (bubble.y > 3) bubble.y = -2;
    }
}

// Render scene
void drawScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    gluLookAt(0.0, 0.0, 10.0,  0.0, 0.0, 0.0,  0.0, 1.0, 0.0);

    // Draw fish and sharks
    for (const auto &fish : fishList) {
        drawFish(fish.x, fish.y, fish.z, fish.isShark);
    }

    // Draw bubbles
    for (const auto &bubble : bubbleList) {
        drawBubble(bubble.x, bubble.y, bubble.z);
    }

    // Draw coral reef
    drawCoralReef();

    // Draw water surface
    drawWaterSurface();

    glutSwapBuffers();
}

// Setup scene
void setup() {
    glClearColor(0.0, 0.0, 0.4, 1.0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat lightPos[] = {0.0, 5.0, 5.0, 1.0};
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    initFish(10, 2); // 10 fish, 2 sharks
    initBubbles(10);
}

// Timer function
void timer(int) {
    updateFish();
    updateBubbles();
    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Underwater World - Enhanced");

    setup();
    glutDisplayFunc(drawScene);
    glutTimerFunc(30, timer, 0);
    glutMainLoop();
    
    return 0;
}