#include <GL/glut.h>
#include <math.h>

// ------------------- Pixel Functions -------------------
void setPixel(int x, int y, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
    glFlush();
}

void getPixelColor(int x, int y, float color[3]) {
    glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, color);
}

bool isDifferent(float c1[3], float c2[3]) {
    float eps = 0.01;
    return (fabs(c1[0]-c2[0]) > eps ||
            fabs(c1[1]-c2[1]) > eps ||
            fabs(c1[2]-c2[2]) > eps);
}

// ------------------- Boundary Fill -------------------
void boundaryFill(int x, int y, float fillColor[3], float boundaryColor[3]) {
    float color[3];
    getPixelColor(x, y, color);

    if (isDifferent(color, boundaryColor) && isDifferent(color, fillColor)) {
        setPixel(x, y, fillColor[0], fillColor[1], fillColor[2]);

        boundaryFill(x+1, y, fillColor, boundaryColor);
        boundaryFill(x-1, y, fillColor, boundaryColor);
        boundaryFill(x, y+1, fillColor, boundaryColor);
        boundaryFill(x, y-1, fillColor, boundaryColor);
    }
}

// ------------------- Shapes -------------------
void drawShapes() {
    glColor3f(0, 0, 0); // black boundary

    // Rectangle
    glBegin(GL_LINE_LOOP);
    glVertex2i(50, 50);
    glVertex2i(150, 50);
    glVertex2i(150, 150);
    glVertex2i(50, 150);
    glEnd();

    // Triangle
    glBegin(GL_LINE_LOOP);
    glVertex2i(200, 50);
    glVertex2i(300, 50);
    glVertex2i(250, 150);
    glEnd();

    // Circle
    int xc = 400, yc = 100, r = 50;
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.14159 / 180;
        int x = xc + r * cos(theta);
        int y = yc + r * sin(theta);
        glVertex2i(x, y);
    }
    glEnd();

    glFlush();
}

// ------------------- Display -------------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawShapes();

    float fillColor1[3] = {1.0, 0.0, 0.0};  // red
    float fillColor2[3] = {0.0, 1.0, 0.0};  // green
    float fillColor3[3] = {0.0, 0.0, 1.0};  // blue
    float boundaryColor[3] = {0.0, 0.0, 0.0}; // black

    boundaryFill(100, 100, fillColor1, boundaryColor); // inside rectangle
    boundaryFill(250, 80, fillColor2, boundaryColor);  // inside triangle
    boundaryFill(400, 100, fillColor3, boundaryColor); // inside circle
}

// ------------------- Main -------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Boundary Fill Algorithm");

    glClearColor(1.0, 1.0, 1.0, 1.0); // white background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Replacing gluOrtho2D with glOrtho
    glOrtho(0, 500, 0, 500, -1, 1);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
