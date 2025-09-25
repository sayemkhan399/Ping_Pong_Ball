#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#include <cstdio>
#include <cstdlib>
#include <cmath>

float paddleW = 0.02f, paddleH = 0.50f;
float leftY = 0.0f, rightY = 0.0f;


float ballX = 0.0f, ballY = 0.0f;
float ballSize = 0.04f;
float ballVelX = 0.01f, ballVelY = 0.007f;


int leftScore = 0, rightScore = 0;
int gameTime = 30;
bool gameOver = false;


const int CIRCLE_SEGMENTS = 50;
const float PI_F = 3.14159265359f;

void drawText(float x, float y, const char* str) {
    glRasterPos2f(x, y);
    for (int i = 0; str[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);
    }
}

void drawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawCircle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= CIRCLE_SEGMENTS; ++i) {
        float a = (i / (float)CIRCLE_SEGMENTS) * (2.0f * PI_F);
        glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (gameOver) {
        glColor3f(1, 1, 1);
        if (leftScore > rightScore) drawText(-0.2f, 0.0f, "Left Player Wins!");
        else if (rightScore > leftScore) drawText(-0.2f, 0.0f, "Right Player Wins!");
        else drawText(-0.1f, 0.0f, "It's a Draw!");
        glutSwapBuffers();
        return;
    }

    glColor3f(0, 0, 1);
    drawRect(-0.95f, leftY, paddleW, paddleH);

    glColor3f(0, 1, 0);
    drawRect(0.95f - paddleW, rightY, paddleW, paddleH);

    glColor3f(1.0f, 0.5f, 0.0f);
    float cx = ballX + ballSize * 0.5f;
    float cy = ballY + ballSize * 0.5f;
    float radius = ballSize * 0.5f;
    drawCircle(cx, cy, radius);

    glColor3f(1, 1, 1);
    char buf[50];
    sprintf(buf, "Left: %d   Right: %d   Time: %d", leftScore, rightScore, gameTime);
    drawText(-0.2f, 0.9f, buf);

    glutSwapBuffers();
}

void update(int value) {
    if (!gameOver) {
        ballX += ballVelX;
        ballY += ballVelY;

        if (ballY <= -1.0f || ballY + ballSize >= 1.0f) ballVelY = -ballVelY;

        if (ballX <= -0.95f + paddleW &&
            ballY + ballSize >= leftY && ballY <= leftY + paddleH) {
            float hitPos = (ballY - leftY) / paddleH;
            ballVelX = fabs(ballVelX);

            if (hitPos < 0.25f || hitPos > 0.75f) {
                ballVelX *= 1.5f; ballVelY *= 1.5f;
            } else {
                ballVelX *= 1.02f; ballVelY *= 1.02f;
            }
        }


        if (ballX + ballSize >= 0.95f - paddleW &&
            ballY + ballSize >= rightY && ballY <= rightY + paddleH) {
            float hitPos = (ballY - rightY) / paddleH;
            ballVelX = -fabs(ballVelX);

            if (hitPos < 0.25f || hitPos > 0.75f) {
                ballVelX *= 1.5f; ballVelY *= 1.5f;
            } else {
                ballVelX *= 1.02f; ballVelY *= 1.02f;
            }
        }

        if (ballX < -1.0f) {
            rightScore++;
            ballX = 0; ballY = 0; ballVelX = 0.01f; ballVelY = 0.007f;
        }
        if (ballX > 1.0f) {
            leftScore++;
            ballX = 0; ballY = 0; ballVelX = -0.01f; ballVelY = 0.007f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void handleKey(unsigned char key, int, int) {
    if (key == ' ' ) {
        if (gameOver) {
            leftScore = 0;
            rightScore = 0;
            gameTime = 30;
            gameOver = false;
            leftY = 0.0f;
            rightY = 0.0f;
            ballX = 0.0f; ballY = 0.0f;
            ballVelX = 0.01f; ballVelY = 0.007f;
            glutPostRedisplay();
        }
        return;
    }
    if (gameOver) return;
    if (key == 'w' && leftY + paddleH < 1.0f) leftY += 0.05f;
    if (key == 's' && leftY > -1.0f) leftY -= 0.05f;
}

void handleSpecial(int key, int, int) {
    if (gameOver) return;

    if (key == GLUT_KEY_UP && rightY + paddleH < 1.0f) rightY += 0.05f;
    if (key == GLUT_KEY_DOWN && rightY > -1.0f) rightY -= 0.05f;
}

void countdown(int) {
    if (!gameOver) {
        if (gameTime > 0) {
            gameTime--;
            glutTimerFunc(1000, countdown, 0);
        } else {
            gameOver = true;
        }
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Ping Pong - Circle Ball");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);

    glutDisplayFunc(display);
    glutKeyboardFunc(handleKey);
    glutSpecialFunc(handleSpecial);
    glutTimerFunc(0, update, 0);
    glutTimerFunc(1000, countdown, 0);

    glutMainLoop();
    return 0;
}
