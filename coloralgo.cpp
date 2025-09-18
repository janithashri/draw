#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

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

// ------------------- Line Drawing Algorithms -------------------
void DDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1, dy = y2 - y1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;
    float x = x1, y = y1;

    for (int i = 0; i <= steps; i++) {
        setPixel(round(x), round(y), 0, 0, 0); // black boundary
        x += xInc;
        y += yInc;
    }
}

void Bresenham(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        setPixel(x1, y1, 0, 0, 0); // black boundary
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
}

// ------------------- Midpoint Circle -------------------
void drawCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1 - r;

    while (x <= y) {
        // 8 symmetric points
        setPixel(xc+x, yc+y, 0, 0, 0);
        setPixel(xc-x, yc+y, 0, 0, 0);
        setPixel(xc+x, yc-y, 0, 0, 0);
        setPixel(xc-x, yc-y, 0, 0, 0);
        setPixel(xc+y, yc+x, 0, 0, 0);
        setPixel(xc-y, yc+x, 0, 0, 0);
        setPixel(xc+y, yc-x, 0, 0, 0);
        setPixel(xc-y, yc-x, 0, 0, 0);

        x++;
        if (p < 0)
            p += 2*x + 1;
        else {
            y--;
            p += 2*(x - y) + 1;
        }
    }
}

// ------------------- Shapes -------------------
void drawShapes() {
    // Rectangle using Bresenham
    Bresenham(50, 50, 150, 50);
    Bresenham(150, 50, 150, 150);
    Bresenham(150, 150, 50, 150);
    Bresenham(50, 150, 50, 50);

    // Triangle using DDA
    DDA(200, 50, 300, 50);
    DDA(300, 50, 250, 150);
    DDA(250, 150, 200, 50);

    // Circle using midpoint
    drawCircle(400, 100, 50);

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
    glutCreateWindow("DDA, Bresenham, Midpoint Circle + Boundary Fill");

    glClearColor(1.0, 1.0, 1.0, 1.0); // white background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 500, 0, 500, -1, 1); // 2D orthographic projection

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
