#ifndef MAINSCENE2D_H
#define MAINSCENE2D_H

#include "vec3.hpp"
#include <QOpenGLWindow>
#include <QTimer>


class MainScene2d: public QOpenGLWindow  {
    Q_OBJECT
private:
    void wheelEvent(QWheelEvent* wheel) override;
    void keyPressEvent(QKeyEvent* key) override;
    void mousePressEvent(QMouseEvent* mouse) override;
    void mouseMoveEvent(QMouseEvent* mouse) override;
    void mouseReleaseEvent(QMouseEvent* ) override;
    bool is_moving;
protected:
    int dim;
    int step;
    QTimer timer;
    Vec3** positions;
    int bodies_number;
    int steps;
    double sceneSize;
    int draw_every;
    Vec3 scene_center;

    double zoom;

    double xPos;
    double yPos;
    bool play;
    bool fullScreen;
    QPoint mousePos;

    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    virtual double get_scene_size();
    virtual Vec3 get_scene_center();
    virtual void set_color(int body_index);
public:
    MainScene2d(int dim, int new_bodies_number, int new_steps, int draw_every, Vec3** new_positions);
    virtual void drawLine(int body_index);
    virtual void drawBall(int body_index, double r);
public slots:
    void change_step();
};


double abs_max(double a, double b);
double max(double a, double b);
double min(double a, double b);


#endif
