#include <GL/glut.h>
#include <stdio.h>
#include <math.h>

// DDA Line Drawing Function
void drawDDA(int x0, int y0, int x1, int y1) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;
    float x = x0, y = y0;

    glBegin(GL_POINTS);
    for(int i = 0; i <= steps; i++) {
        glVertex2i(round(x), round(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}

// Bresenham Line Drawing Function
void drawBresenham(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;

    int x = x0, y = y0;

    glBegin(GL_POINTS);
    while (true) {
        glVertex2i(x, y);
        if (x == x1 && y == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x += sx; }
        if (e2 < dx) { err += dx; y += sy; }
    }
    glEnd();
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(2.0);

    // DDA line in red
    glColor3f(1.0, 0.0, 0.0);
    drawDDA(50, 50, 450, 300);

    // Bresenham line in blue
    glColor3f(0.0, 0.0, 1.0);
    drawBresenham(50, 300, 450, 50);

    glFlush();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("DDA vs Bresenham Line Drawing");

    glClearColor(1.0,1.0,1.0,1.0);  // White background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0,500,0,500,-1,1);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
