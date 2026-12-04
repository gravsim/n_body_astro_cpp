#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "vec2.hpp"
#include <QOpenGLWindow>
#include <QTimer>


class MainScene: public QOpenGLWindow  {
    Q_OBJECT
private:
    int step;
    QTimer timer;
    Vec2** positions;
    int bodies_number;
    int steps;
    double sceneSize;
    int draw_every;
    Vec2 scene_center;
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    double get_scene_size();
    Vec2 get_scene_center();
public:
    MainScene(int new_bodies_number, int new_steps, int draw_every, Vec2** new_positions);
public slots:
    void change_position();
};

#endif
