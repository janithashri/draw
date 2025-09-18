#include <GL/glut.h>
#include <stdio.h>
#include <math.h>

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);    // Clear the screen
    glColor3f(0.0, 0.0, 0.0);       // Set line color to black
    glPointSize(2.0);                // Set point size

    int x0 = 50, y0 = 50;            // Start point
    int x1 = 450, y1 = 300;          // End point

    float m = (float)(y1 - y0) / (x1 - x0); // Calculate slope

    glBegin(GL_POINTS);
    for(int x = x0; x <= x1; x++) {
        int y = round(y0 + m * (x - x0));  // Calculate y
        glVertex2i(x, y);                  // Plot the point
    }
    glEnd();

    glFlush(); // Render points
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);                         // Initialize GLUT
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);   // Single buffer, RGB
    glutInitWindowSize(500, 500);                  // Window size
    glutInitWindowPosition(100, 100);              // Window position
    glutCreateWindow("Simple Line");               // Window title

    glClearColor(1.0, 1.0, 1.0, 1.0);             // Background color white

    // Use glOrtho instead of gluOrtho2D
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 500, 0, 500, -1, 1);               // 2D coordinate system
    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(display);                      // Set display callback
    glutMainLoop();                                // Enter GLUT event loop
    return 0;
}
