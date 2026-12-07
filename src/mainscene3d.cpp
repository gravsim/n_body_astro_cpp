#include "mainscene3d.hpp"
#include <QMouseEvent>
#include "cmath"


MainScene3d::MainScene3d(int dim, int new_bodies_number, int new_steps, int draw_every, Vec3** new_positions):
MainScene2d(dim, new_bodies_number, new_steps, draw_every, new_positions),
    FOV(70)
{
    scene_center = MainScene3d::get_scene_center();
    sceneSize = MainScene3d::get_scene_size();

    xRot = 0;
    yRot = 0;

    xPos = 0;
    yPos = 0;
    is_rotating = false;
}


void MainScene3d::initializeGL() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
}


void MainScene3d::resizeGL(int w, int h) {
    double aspect = double(w) / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double near = sceneSize * 0.01;
    double far = sceneSize * 10;
    double size = near * tan(FOV / 180 * M_PI / 2);
    glFrustum(-aspect * size, aspect * size,  -size, size, near, far);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
}


void MainScene3d::paintGL() {
    GLfloat colors[10][3] = {{1, 0, 0}, {0, 1, 0}, {0.1, 0.4, 1}, {1, 1, 0}};
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    double radius = 0.03 * sceneSize;
    double linewidth = 4.0;
    glLineWidth(linewidth);
    glPointSize(linewidth);
    glLoadIdentity();
    double distance = sceneSize / tan(FOV / 180 * M_PI / 2);
    glTranslated(xPos, yPos, -distance / zoom);

    glRotated(xRot, 1, 0, 0);
    glRotated(yRot, 0, 1, 0);

    glTranslated(-scene_center.x(), -scene_center.z(), scene_center.y());
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        set_color(body_index);
        drawBall(body_index, radius);
        drawLine(body_index);
    }
}


void MainScene3d::drawLine(int body_index) {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < step; i++) {
        glVertex3d(positions[body_index][i].x(), positions[body_index][i].z(), -positions[body_index][i].y());
    }
    glEnd();
    glBegin(GL_POINTS);
    for (int i = 0; i < step; i++) {
        glVertex3d(positions[body_index][i].x(), positions[body_index][i].z(), -positions[body_index][i].y());
    }
    glEnd();
}


void MainScene3d::drawBall(int body_index, double r) {
    int latitudes = 50;
    int longitudes = 50;
    glPushMatrix();
    glTranslated(positions[body_index][step].x(), positions[body_index][step].z(), -positions[body_index][step].y());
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


double MainScene3d::get_scene_size() {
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


Vec3 MainScene3d::get_scene_center() {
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


void MainScene3d::mousePressEvent(QMouseEvent* mouse) {
    is_rotating = true;
    mousePos = mouse->position().toPoint();
}


void MainScene3d::mouseReleaseEvent(QMouseEvent*) {
    is_rotating = false;
}


void MainScene3d::mouseMoveEvent(QMouseEvent* mouse) {
    if (is_rotating) {
        double moveCoeff = 0.01;
        xRot += moveCoeff * 180 / M_PI * (mouse->position().y() - mousePos.y());
        yRot += moveCoeff * 180 / M_PI * (mouse->position().x() - mousePos.x());
        mousePos = mouse->position().toPoint();
        update();
    }
}


void MainScene3d::keyPressEvent(QKeyEvent* key) {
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
        xPos += sceneSize * 0.1 / zoom;
    } else if (key->key() == Qt::Key_D) {
        xPos -= sceneSize * 0.1 / zoom;
    } else if (key->key() == Qt::Key_S) {
        yPos += sceneSize * 0.1 / zoom;
    } else if (key->key() == Qt::Key_W) {
        yPos -= sceneSize * 0.1 / zoom;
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
