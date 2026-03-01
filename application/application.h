#ifndef APPLICATION_H
#define APPLICATION_H

#include <QApplication>
#include <QSurfaceFormat>
#include <QScreen>
#include <QCommandLineParser>
#include <QCommandLineOption>

class Application : public QApplication {
public:
    Application();
};

#endif // APPLICATION_H
