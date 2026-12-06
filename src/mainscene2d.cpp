#include "mainscene2d.hpp"
#include <QSurfaceFormat>
#include <QMouseEvent>
#include "cmath"

GLfloat colors[10][3] = {{1, 0, 0}, {0, 1, 0}, {0.1, 0.4, 1}, {1, 1, 0}};


MainScene2d::MainScene2d(int dim, int new_bodies_number, int new_steps, int draw_every, Vec3** new_positions):
    dim(dim),
    bodies_number(new_bodies_number),
    steps(new_steps),
    draw_every(draw_every),
    positions(new_positions),
    FOV(70)
{
    QSurfaceFormat fmt = format();
    fmt.setSamples(16);
    setFormat(fmt);
    setTitle("N-body-astro-cpp");
    connect(&timer, SIGNAL(timeout()), this, SLOT(change_step()));
    double fps = 60;
    timer.start(1000.0f / fps);
    step = 0;
    scene_center = get_scene_center();
    sceneSize = get_scene_size();

    xRot = 0;
    yRot = 0;
    zRot = 0;
    zoom = 1;

    xPos = 0;
    yPos = 0;
    play = true;
}


void MainScene2d::initializeGL() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_DEPTH_TEST);
}


void MainScene2d::resizeGL(int w, int h) {
    double aspect = double(w) / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double near = sceneSize * 0.01;
    double far = sceneSize * 10;
    double size = near * tan(FOV / 180 * M_PI / 2);
    if (dim == 3) {
        glFrustum(-aspect * size, aspect * size,  -size, size, near, far);
    } else {
        glOrtho(-aspect * sceneSize, aspect * sceneSize,  -sceneSize, sceneSize, near, far);
    }
    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
}


void MainScene2d::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int ball_sides = 50;
    double radius = 0.03 * sceneSize;
    double linewidth = 4.0;
    glLineWidth(linewidth);
    glPointSize(linewidth);
    glLoadIdentity();
    double distance = sceneSize / tan(FOV / 180 * M_PI / 2);
    glTranslated(xPos, yPos, -distance * zoom);
    if (dim == 3) {
        glRotated(xRot, 1, 0, 0);
        glRotated(yRot, 0, 1, 0);
    }
    glTranslated(-scene_center.x(), -scene_center.y(), -scene_center.z());
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        if (bodies_number <= 4) {
            glColor3fv(colors[body_index]);
        } else {
            glColor3f(0.5, 0.5, 0.5);
        }
        if (dim == 2) {
            drawCircle(body_index, radius, ball_sides);
        } else {
            drawSphere(body_index, radius, ball_sides, ball_sides);
        }
        drawLine(body_index);
    }
}


void MainScene2d::drawLine(int body_index) {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < step; i++) {
        glVertex3d(positions[body_index][i].x(), positions[body_index][i].y(), positions[body_index][i].z());
    }
    glEnd();
    glBegin(GL_POINTS);
    for (int i = 0; i < step; i++) {
        glVertex3d(positions[body_index][i].x(), positions[body_index][i].y(), positions[body_index][i].z());
    }
    glEnd();
}


void MainScene2d::drawCircle(int body_index, double r, int circle_sides) {
    glPushMatrix();
    glTranslated(positions[body_index][step].x(), positions[body_index][step].y(), positions[body_index][step].z());
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= circle_sides; i++) {
        double a = i * 2.0f * M_PI / circle_sides;
        glVertex3f(r * std::cos(a), r * std::sin(a), 0);
    }
    glEnd();
    glPopMatrix();
}


void MainScene2d::drawSphere(int body_index, double r, int latitudes, int longitudes) {
    glPushMatrix();
    glTranslated(positions[body_index][step].x(), positions[body_index][step].y(), positions[body_index][step].z());
    int i, j;
    for(i = 0; i <= latitudes; i++) {
        double lat0 = M_PI * (-0.5 + static_cast<double>(i - 1) / latitudes);
        double lat1 = M_PI * (-0.5 + static_cast<double>(i) / latitudes);
        glBegin(GL_QUAD_STRIP);
        for(j = 0; j <= longitudes; j++) {
            double lng = 2 * M_PI * static_cast<double>(j - 1) / longitudes;
            glNormal3d(r * cos(lng) * cos(lat0), r * sin(lng) * cos(lat0), r * sin(lat0));
            glVertex3d(r * cos(lng) * cos(lat0), r * sin(lng) * cos(lat0), r * sin(lat0));
            glNormal3d(r * cos(lng) * cos(lat1), r * sin(lng) * cos(lat1), r * sin(lat1));
            glVertex3d(r * cos(lng) * cos(lat1), r * sin(lng) * cos(lat1), r * sin(lat1));
        }
        glEnd();
    }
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
            double z_len = fabs(positions[body_index][i].z() - scene_center.z());
            if (x_len > scene_size) {
                scene_size = x_len;
            }
            if (y_len > scene_size) {
                scene_size = y_len;
            }
            if (z_len > scene_size) {
                scene_size = z_len;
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

    double z_min = std::numeric_limits<double>::max();
    double z_max = std::numeric_limits<double>::lowest();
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
            if (positions[body_index][i].z() < z_min) {
                z_min = positions[body_index][i].z();
            }
            if (positions[body_index][i].z() > z_max) {
                z_max = positions[body_index][i].z();
            }
        }
    }
    return Vec3((x_min + x_max) / 2, (y_min + y_max) / 2, (z_min + z_max) / 2);
}


void MainScene2d::mousePressEvent(QMouseEvent* mouse) {
    mousePos = mouse->position().toPoint();
}


void MainScene2d::mouseMoveEvent(QMouseEvent* mouse) {
    double moveCoeff = 0.01;
    xRot = moveCoeff * 180 / M_PI * (mouse->position().y() - mousePos.y());
    yRot = moveCoeff * 180 / M_PI * (mouse->position().x() - mousePos.x());
    update();
}

void MainScene2d::wheelEvent(QWheelEvent *wheel) {
    zoom *= pow(0.9, wheel->angleDelta().y() * 0.01);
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
    }
    else if (key->key() == Qt::Key_A) {
        xPos -= sceneSize * 0.1;;
    } else if (key->key() == Qt::Key_D) {
        xPos += sceneSize * 0.1;;
    } else if (key->key() == Qt::Key_S) {
        yPos -= sceneSize * 0.1;;
    } else if (key->key() == Qt::Key_W) {
        yPos += sceneSize * 0.1;;
    }
    else if (key->key() == Qt::Key_T) {
        xPos = 0;
        yPos = 0;
    }
    else if (key->key() == Qt::Key_Space) {
        play = !play;
    }
}

