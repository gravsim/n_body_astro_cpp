#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QOpenGLWindow>
#include <QTimer>


class MainScene: public QOpenGLWindow  {
    Q_OBJECT
private:
    double t;
    QTimer timer;
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
public:
    MainScene();
public slots:
    void change_position();
};

#endif
