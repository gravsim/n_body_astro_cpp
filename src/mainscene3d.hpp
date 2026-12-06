#ifndef MAINSCENE3D_H
#define MAINSCENE3D_H

#include "vec3.hpp"
#include <QOpenGLWindow>
#include <QTimer>
#include "mainscene2d.hpp"


class MainScene3d: public MainScene2d  {
    Q_OBJECT
private:
    const double FOV;
    double xRot;
    double yRot;
    double zRot;

    void mousePressEvent(QMouseEvent* mouse) override;
    void mouseMoveEvent(QMouseEvent* mouse) override;
    void wheelEvent(QWheelEvent* wheel) override;
    void keyPressEvent(QKeyEvent* key) override;
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    double get_scene_size() override;
    Vec3 get_scene_center() override;
public:
    MainScene3d(int dim, int new_bodies_number, int new_steps, int draw_every, Vec3** new_positions);
    void drawLine(int body_index) override;
    void drawBall(int body_index, double r) override;
};

#endif
