#ifndef MAINSCENE3D_H
#define MAINSCENE3D_H

#include "vec3.hpp"
#include "mainscene2d.hpp"


class MainScene3d: public MainScene2d  {
    Q_OBJECT
private:
    const double FOV;
    double xRot;
    double yRot;
    bool is_rotating;

    void keyPressEvent(QKeyEvent* key) override;
    void mousePressEvent(QMouseEvent* mouse) override;
    void mouseMoveEvent(QMouseEvent* mouse) override;
    void mouseReleaseEvent(QMouseEvent* ) override;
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
