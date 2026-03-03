#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdio.h>

#include <GL/glut.h>

GLint Width = 800, Height = 600;
float angleX = 0.0f, angleY = 0.0f;
int autoRotate = 1; // 1 = автовращение включено

// Рисуем каркасный куб (12 рёбер)
void drawWireCube() {
    glBegin(GL_LINES);
    // Передняя грань
    glVertex3f(-1, -1, 1); glVertex3f(1, -1, 1);
    glVertex3f(1, -1, 1); glVertex3f(1, 1, 1);
    glVertex3f(1, 1, 1); glVertex3f(-1, 1, 1);
    glVertex3f(-1, 1, 1); glVertex3f(-1, -1, 1);
    // Задняя грань
    glVertex3f(-1, -1, -1); glVertex3f(1, -1, -1);
    glVertex3f(1, -1, -1); glVertex3f(1, 1, -1);
    glVertex3f(1, 1, -1); glVertex3f(-1, 1, -1);
    glVertex3f(-1, 1, -1); glVertex3f(-1, -1, -1);
    // Соединяющие рёбра
    glVertex3f(-1, -1, 1); glVertex3f(-1, -1, -1);
    glVertex3f(1, -1, 1); glVertex3f(1, -1, -1);
    glVertex3f(1, 1, 1); glVertex3f(1, 1, -1);
    glVertex3f(-1, 1, 1); glVertex3f(-1, 1, -1);
    glEnd();
}

// Отрисовка сцены
void Display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -5.0f);
    glRotatef(angleX, 1.0f, 0.0f, 0.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);
    glColor3ub(255, 255, 255); // Белый цвет
    drawWireCube();

    // Вывод информации в окно
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, Width, 0, Height);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glColor3ub(255, 255, 0); // Жёлтый цвет
    char info[100];
    sprintf(info, "Углы: X=%.1f°, Y=%.1f° | Управление: стрелки, R, ESC", angleX, angleY);
    glRasterPos2f(10, Height - 20);
    for (int i = 0; info[i] != '\0'; ++i) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, info[i]);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glutSwapBuffers();
}

// Обработка изменения размера окна
void Reshape(GLint w, GLint h) {
    Width = w;
    Height = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (GLfloat)w / (GLfloat)h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Обработка обычных клавиш (R, Esc)
void Keyboard(unsigned char key, int x, int y) {
#define ESCAPE '\033'
    switch (key) {
    case ESCAPE: // ESC
        exit(0);
        break;
    case 'r':
    case 'R':
        angleX = 0.0f;
        angleY = 0.0f;
        autoRotate = 0;
        break;
    case 'a':
    case 'A':
        autoRotate = !autoRotate;
        break;
    }
    glutPostRedisplay();
}

// Обработка стрелок
void SpecialKeys(int key, int x, int y) {
    autoRotate = 0; // Выключаем автовращение
    const float step = 5.0f;
    switch (key) {
    case GLUT_KEY_UP:    angleX -= step; break;
    case GLUT_KEY_DOWN:  angleX += step; break;
    case GLUT_KEY_LEFT:  angleY -= step; break;
    case GLUT_KEY_RIGHT: angleY += step; break;
    }
    glutPostRedisplay();
}

// Анимация
void Timer(int value) {
    if (autoRotate) {
        angleY += 0.5f;
        if (angleY >= 360.0f) angleY -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, Timer, 0);
}

// Главная функция
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(Width, Height);
    glutCreateWindow("Вращающийся куб (управление: стрелки, R, ESC)");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glutDisplayFunc(Display);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(Keyboard);
    glutSpecialFunc(SpecialKeys);
    glutTimerFunc(0, Timer, 0);

    printf("Управление:\n");
    printf("  Стрелки - вращение куба\n");
    printf("  R - сбросить углы\n");
    printf("  A - вкл/выкл автовращение\n");
    printf("  ESC - выход\n");

    glutMainLoop();
    return 0;
}