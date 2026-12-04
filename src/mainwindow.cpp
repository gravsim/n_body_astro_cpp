#include "mainwindow.hpp"


GLfloat colors[10][3] = {{1, 0, 0}, {0, 1, 0}, {0.1, 0.4, 1}};


MainScene::MainScene(int new_bodies_number, int new_steps, int draw_every, Vec2** new_positions) {
    setTitle("N-body-astro-cpp");
    connect(&timer, SIGNAL(timeout()), this, SLOT(change_position()));
    double fps = 60;
    timer.start(1000 / fps);
    positions = new_positions;
    step = 0;
    bodies_number = new_bodies_number;
    steps = new_steps;
    sceneSize = get_scene_size();
    this->draw_every = draw_every;
}


void MainScene::initializeGL() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
}


void MainScene::resizeGL(int w, int h) {
    double aspect = double(w) / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double global_Size = sceneSize * 1.1;
    glOrtho(-aspect * global_Size, aspect * global_Size, -global_Size, global_Size, -10, 10);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
}


void MainScene::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int circle_sides = 50;
    double radius = 0.03 * sceneSize;
    glLineWidth(3.0);
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        glColor3fv(colors[body_index]);
        glLoadIdentity();
        glTranslated(positions[body_index][step].get_x(), positions[body_index][step].get_y(), 0);
        glBegin(GL_TRIANGLE_FAN);

        for (int i = 0; i <= circle_sides; i++) {
            double a = i * 2.0f * M_PI / circle_sides;
            glVertex3f(radius * std::cos(a), radius * std::sin(a), 1);
        }
        glEnd();
        glLoadIdentity();
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= step; i++) {
            glVertex3f(positions[body_index][i].get_x(), positions[body_index][i].get_y(), 0);
        }
        glEnd();
    }
}


void MainScene::change_position() {
    step = (step + draw_every) % steps;
    update();
}


double MainScene::get_scene_size() {
    double scene_size = 0;
    for (int i = 0; i < steps; i++) {
        for (int body_index = 0; body_index < bodies_number; body_index++) {
            double norm = positions[body_index][i].get_norm();
            if (norm > scene_size) {
                scene_size = norm;
            }
        }
    }
    return scene_size;
}
