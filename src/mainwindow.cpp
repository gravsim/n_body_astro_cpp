#include "mainwindow.hpp"
#include <QSurfaceFormat>
#include <QMouseEvent>
#include "cmath"

GLfloat colors[10][3] = {{1, 0, 0}, {0, 1, 0}, {0.1, 0.4, 1}, {1, 1, 0}};


MainScene::MainScene(int new_bodies_number, int new_steps, int draw_every, Vec<2>** new_positions): FOV(70) {
    QSurfaceFormat fmt = format();
    fmt.setSamples(8);
    setFormat(fmt);
    setTitle("N-body-astro-cpp");
    connect(&timer, SIGNAL(timeout()), this, SLOT(change_position()));
    double fps = 60;
    timer.start(1000.0f / fps);
    positions = new_positions;
    step = 0;
    bodies_number = new_bodies_number;
    steps = new_steps;
    this->draw_every = draw_every;
    scene_center = get_scene_center();
    sceneSize = get_scene_size();

    xRot = 0;
    yRot = 0;
    zRot = 0;
    zoom = 1;
}


void MainScene::initializeGL() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
}


void MainScene::resizeGL(int w, int h) {
    double aspect = double(w) / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double near = sceneSize * 0.1;
    double far = near * 100;
    double size = near * tan(FOV / 180 * M_PI / 2);
    glFrustum(-aspect * size, aspect * size,  -size, size, near, far);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
}


void MainScene::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int circle_sides = 50;
    double radius = 0.03 * sceneSize;
    glLineWidth(4.0);
    glLoadIdentity();
    double distance = sceneSize / tan(FOV / 180 * M_PI / 2);
    glTranslated(0, 0, -distance * zoom);
    glRotated(xRot, 1, 0, 0);
    glRotated(yRot, 0, 1, 0);
    glTranslated(-scene_center.x(), -scene_center.y(), 0);
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        if (bodies_number <= 4) {
            glColor3fv(colors[body_index]);
        } else {
            glColor3f(0.5, 0.5, 0.5);
        }
        glPushMatrix();
        glTranslated(positions[body_index][step].x(), positions[body_index][step].y(), 0);
        glBegin(GL_TRIANGLE_FAN);

        for (int i = 0; i <= circle_sides; i++) {
            double a = i * 2.0f * M_PI / circle_sides;
            glVertex3f(radius * std::cos(a), radius * std::sin(a), 0);
        }
        glEnd();
        glPopMatrix();

        glBegin(GL_LINE_STRIP);
        for (int i = 0; i < step; i++) {
            glVertex3f(positions[body_index][i].x(), positions[body_index][i].y(), 0);
        }
        glEnd();

    }
}


void MainScene::change_position() {
    step = (step + draw_every) % steps;
    update();
}


double abs_max(double a, double b) {
    if (fabs(a) > fabs(b)) {
        return a;
    }
    return b;
}

double max(double a, double b) {
    if (a > b) {
        return a;
    }
    return b;
}


double min(double a, double b) {
    if (a < b) {
        return a;
    }
    return b;
}


double MainScene::get_scene_size() {
    double scene_size = 0;
    for (int i = 0; i < steps; i++) {
        for (int body_index = 0; body_index < bodies_number; body_index++) {
            double x_len = fabs(positions[body_index][i].x() - scene_center.x());
            double y_len = fabs(positions[body_index][i].y() - scene_center.y());
            if (x_len > scene_size) {
                scene_size = x_len;
            }
            if (y_len > scene_size) {
                scene_size = y_len;
            }
        }
    }
    return scene_size;
}


Vec<2> MainScene::get_scene_center() {
    double x_min = std::numeric_limits<double>::max();
    double x_max = std::numeric_limits<double>::lowest();

    double y_min = std::numeric_limits<double>::max();
    double y_max = std::numeric_limits<double>::lowest();
    for (int i = 0; i < steps; i++) {
        for (int body_index = 0; body_index < bodies_number; body_index++) {
            if (positions[body_index][i].x() < x_min) {
                x_min = positions[body_index][i].x();
            }
            if (positions[body_index][i].x() > x_max) {
                x_max = positions[body_index][i].x();
            }
            if (positions[body_index][i].y() < y_min) {
                y_min = positions[body_index][i].y();
            }
            if (positions[body_index][i].y() > y_max) {
                y_max = positions[body_index][i].y();
            }
        }
    }
    return Vec<2>((x_min + x_max) / 2, (y_min + y_max) / 2);
}


void MainScene::mousePressEvent(QMouseEvent* mouse) {
    mousePos = mouse->position().toPoint();
}


void MainScene::mouseMoveEvent(QMouseEvent* mouse) {
    double moveCoeff = 0.01;
    xRot = moveCoeff * 180 / M_PI * (mouse->position().y() - mousePos.y());
    yRot = moveCoeff * 180 / M_PI * (mouse->position().x() - mousePos.x());
    update();
}

void MainScene::wheelEvent(QWheelEvent *wheel) {
    zoom *= pow(0.9, wheel->angleDelta().y() * 0.01);
}

