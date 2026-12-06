#ifndef MAINSCENE_H
#define MAINSCENE_H

#include "vec3.hpp"
#include <QOpenGLWindow>
#include <QTimer>


class MainScene2d: public QOpenGLWindow  {
    Q_OBJECT
private:
    int dim;
    int step;
    QTimer timer;
    Vec3** positions;
    int bodies_number;
    int steps;
    double sceneSize;
    int draw_every;
    Vec3 scene_center;

    const double FOV;
    double xRot;
    double yRot;
    double zRot;
    double zoom;

    double xPos;
    double yPos;
    bool play;
    QPoint mousePos;

    void mousePressEvent(QMouseEvent* mouse) override;
    void mouseMoveEvent(QMouseEvent* mouse) override;
    void wheelEvent(QWheelEvent* wheel) override;
    void keyPressEvent(QKeyEvent* key) override;
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    double get_scene_size();
    Vec3 get_scene_center();
public:
    MainScene2d(int dim, int new_bodies_number, int new_steps, int draw_every, Vec3** new_positions);
    void drawLine(int body_index);
    void drawCircle(int body_index, double r, int circle_sides);
    void drawSphere(int body_index, double r, int latitudes, int longitudes);
public slots:
    void change_step();
};

#endif
