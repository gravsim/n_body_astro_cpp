#include "mainwindow.hpp"
#include <QSurfaceFormat>

GLfloat colors[10][3] = {{1, 0, 0}, {0, 1, 0}, {0.1, 0.4, 1}, {1, 1, 0}};


MainScene::MainScene(int new_bodies_number, int new_steps, int draw_every, Vec2** new_positions) {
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
}


void MainScene::initializeGL() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
}


void MainScene::resizeGL(int w, int h) {
    double aspect = double(w) / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double global_Size = sceneSize * 1.1;
    glOrtho(scene_center.get_x() - aspect * global_Size, scene_center.get_x() + aspect * global_Size,  scene_center.get_y() - global_Size, scene_center.get_y() + global_Size, -10, 10);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
}


void MainScene::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int circle_sides = 50;
    double radius = 0.03 * sceneSize;
    glLineWidth(4.0);
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        if (bodies_number <= 4) {
            glColor3fv(colors[body_index]);
        } else {
            glColor3f(0.5, 0.5, 0.5);
        }
        glLoadIdentity();
        glTranslated(positions[body_index][step].get_x(), positions[body_index][step].get_y(), 0);
        glBegin(GL_TRIANGLE_FAN);

        for (int i = 0; i <= circle_sides; i++) {
            double a = i * 2.0f * M_PI / circle_sides;
            glVertex3f(radius * std::cos(a), radius * std::sin(a), 1);
        }
        glEnd();
        glEnableClientState(GL_VERTEX_ARRAY);
        glLoadIdentity();
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i < step; i++) {
            glVertex3f(positions[body_index][i].get_x(), positions[body_index][i].get_y(), 0);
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
            double x_len = fabs(positions[body_index][i].get_x() - scene_center.get_x());
            double y_len = fabs(positions[body_index][i].get_y() - scene_center.get_y());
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


Vec2 MainScene::get_scene_center() {
    double x_max = std::numeric_limits<double>::max();
    double x_min = std::numeric_limits<double>::lowest();
    double y_max = std::numeric_limits<double>::max();
    double y_min = std::numeric_limits<double>::lowest();
    for (int i = 0; i < steps; i++) {
        for (int body_index = 0; body_index < bodies_number; body_index++) {
            if (positions[body_index][i].get_x() < x_min) {
                x_min = positions[body_index][i].get_x();
            }
            if (positions[body_index][i].get_x() > x_max) {
                x_max = positions[body_index][i].get_x();
            }
            if (positions[body_index][i].get_y() < y_min) {
                y_min = positions[body_index][i].get_y();
            }
            if (positions[body_index][i].get_y() > y_max) {
                y_max = positions[body_index][i].get_y();
            }
        }
    }
    return Vec2((x_min + x_max) / 2, (y_min + y_max) / 2);
}
