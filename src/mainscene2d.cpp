#include "mainscene2d.hpp"
#include <QSurfaceFormat>
#include <QMouseEvent>


MainScene2d::MainScene2d(int dim, int new_bodies_number, int new_steps, int draw_every, Vec3** new_positions):
    dim(dim),
    bodies_number(new_bodies_number),
    steps(new_steps),
    draw_every(draw_every),
    positions(new_positions),
    fullScreen(false)
{
    QSurfaceFormat fmt = format();
    fmt.setSamples(16);
    setFormat(fmt);
    setTitle("N-body-astro-cpp");
    connect(&timer, SIGNAL(timeout()), this, SLOT(change_step()));
    double fps = 60;
    timer.start(1000.0f / fps);
    step = 0;
    scene_center = MainScene2d::get_scene_center();
    sceneSize = MainScene2d::get_scene_size();

    zoom = 1;

    xPos = 0;
    yPos = 0;
    play = true;
    is_moving = false;
}


void MainScene2d::initializeGL() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
}


void MainScene2d::resizeGL(int w, int h) {
    double aspect = double(w) / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double near = sceneSize * 0.01;
    double far = sceneSize * 10;
    glOrtho(-aspect * sceneSize, aspect * sceneSize,  -sceneSize, sceneSize, near, far);

    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
}


void MainScene2d::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    double radius = 0.02;
    double linewidth = 3.0;
    glLineWidth(linewidth);
    glPointSize(linewidth);
    glLoadIdentity();

    glScaled(zoom, zoom, 1);
    glTranslated(-scene_center.x() - xPos, -scene_center.y() - yPos, -sceneSize);
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        set_color(body_index);
        drawBall(body_index, radius * sceneSize / zoom);
        drawLine(body_index);
    }
}


void MainScene2d::set_color(int body_index) {
    GLfloat colors[10][3] = {{1, 0, 0}, {0, 1, 0}, {0.1, 0.4, 1}, {1, 1, 0}};
    if (bodies_number <= 4) {
        glColor3fv(colors[body_index]);
    } else {
        glColor3f(1.0, 1.0, 1.0);
    }
}


void MainScene2d::drawLine(int body_index) {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < step; i++) {
        glVertex3d(positions[body_index][i].x(), positions[body_index][i].y(), 0);
    }
    glEnd();
    glBegin(GL_POINTS);
    for (int i = 0; i < step; i++) {
        glVertex3d(positions[body_index][i].x(), positions[body_index][i].y(), 0);
    }
    glEnd();
}


void MainScene2d::drawBall(int body_index, double r) {
    int circle_sides = 20;
    glPushMatrix();
    glTranslated(positions[body_index][step].x(), positions[body_index][step].y(), 0);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= circle_sides; i++) {
        double a = i * 2.0f * M_PI / circle_sides;
        glVertex3f(r * std::cos(a), r * std::sin(a), 0);
    }
    glEnd();
    glPopMatrix();
}


void MainScene2d::change_step() {
    if (play) {
        step = (step + draw_every) % steps;
    }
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


double MainScene2d::get_scene_size() {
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


Vec3 MainScene2d::get_scene_center() {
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
    return Vec3((x_min + x_max) / 2, (y_min + y_max) / 2, 0);
}


void MainScene2d::wheelEvent(QWheelEvent *wheel) {
    zoom *= pow(1.1, wheel->angleDelta().y() * 0.01);
}


void MainScene2d::mousePressEvent(QMouseEvent* mouse) {
    is_moving = true;
    mousePos = mouse->position().toPoint();
}


void MainScene2d::mouseReleaseEvent(QMouseEvent*) {
    is_moving = false;
}


void MainScene2d::mouseMoveEvent(QMouseEvent* mouse) {
    if (is_moving) {
        double moveCoeff = 0.003;
        xPos -= moveCoeff * sceneSize / zoom * (mouse->position().x() - mousePos.x());
        yPos += moveCoeff * sceneSize / zoom * (mouse->position().y() - mousePos.y());
        mousePos = mouse->position().toPoint();
        update();
    }
}


void MainScene2d::keyPressEvent(QKeyEvent* key) {
    if (key->key() == Qt::Key_1) {
        step = 0;
    } else if (key->key() == Qt::Key_2) {
        step = steps / 9 * 1;
    } else if (key->key() == Qt::Key_3) {
        step = steps / 9 * 2;
    } else if (key->key() == Qt::Key_4) {
        step = steps / 9 * 3;
    } else if (key->key() == Qt::Key_5) {
        step = steps / 9 * 4;
    } else if (key->key() == Qt::Key_6) {
        step = steps / 9 * 5;
    } else if (key->key() == Qt::Key_7) {
        step = steps / 9 * 6;
    } else if (key->key() == Qt::Key_8) {
        step = steps / 9 * 7;
    } else if (key->key() == Qt::Key_9) {
        step = steps / 9 * 8;
    } else if (key->key() == Qt::Key_0) {
        step = steps - 1;
    }
    else if (key->key() == Qt::Key_T) {
        xPos = 0;
        yPos = 0;
    }
    else if (key->key() == Qt::Key_Space) {
        play = !play;
    }
    else if (key->key() == Qt::Key_F11) {
        if (fullScreen) {
            show();
        } else {
            showFullScreen();
        }
        fullScreen = !fullScreen;
    }
}

