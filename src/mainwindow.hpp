#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "vec3.hpp"
#include <QOpenGLWindow>
#include <QTimer>


class MainScene: public QOpenGLWindow  {
    Q_OBJECT
private:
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
    QPoint mousePos;

    void mousePressEvent(QMouseEvent* mouse) override;
    void mouseMoveEvent(QMouseEvent* mouse) override;
    void wheelEvent(QWheelEvent* wheel) override;
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    double get_scene_size();
    Vec3 get_scene_center();
public:
    MainScene(int new_bodies_number, int new_steps, int draw_every, Vec3** new_positions);
public slots:
    void change_position();
};

#endif
