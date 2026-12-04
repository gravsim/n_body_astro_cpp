#include "mainwindow.hpp"



MainScene::MainScene() {
    setTitle("N-body-astro-cpp");
    connect(&timer, SIGNAL(timeout()), this, SLOT(change_position()));
    timer.start(10);
}

void MainScene::initializeGL() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
};


void MainScene::resizeGL(int w, int h) {
    double aspect = double(w) / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-aspect, aspect, -1, 1, -10, 10);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
};

void MainScene::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // glTranslatef(0, 0, z);
    int N = 10;
    double radius = 0.2;
    glColor3f(1, 0.5, 0);
    glLoadIdentity();
    glTranslated(radius * std::cos(t), radius * std::sin(t), 0);
    glBegin(GL_TRIANGLE_FAN);

    for (int i = 0; i <= N; i++) {
        double a = i * 2.0f * M_PI / N;
        glVertex3f(radius * std::cos(a + t), radius * std::sin(a + t), 1);
    }

    glEnd();
};

void MainScene::change_position() {
    t += 0.01;
    update();
}
