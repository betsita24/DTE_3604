#include "guiapplication.h"         // local
#include <QQmlApplicationEngine>

#include <core/gmglobal.h>      // gmlib
#include <QDebug>               // qt
#include <iostream>             // stl
#include <stdexcept>



int main(int argc, char *argv[]) try {

    // Checking Qt Development Framework Version
    if( QT_VERSION < QT_VERSION_CHECK( 6, 0, 0 ) ) {
        QString critical = QString(
                "Qt version %1 not supported."
                "At least version 6.0.0 of the Qt Development Framework is needed. Please provided the necessary Qt Development Framework libraries.").arg(QT_VERSION_STR);
        qCritical() << critical;
        return 0;
    } else
        qDebug() << QString( "Qt Dev Frame version: %1" ).arg( QT_VERSION_STR ).toStdString().c_str();

    // Checking GMlib Version
    if( GM_VERSION < GM_VERSION_CHECK( 0, 9, 9 ) ) {
        QString critical = QString(
                    "GMlib version %1 not supported."
                    "At least GMlib version 1.0 needed. Please Rebuild GMlib"
                    ).arg( GM_VERSION_STR );
        qCritical() << critical;
        return 0;
    } else
        qDebug() << QString( "GMlib version: %1" ).arg( GM_VERSION_STR ).toStdString().c_str();


    QSurfaceFormat format;
    format.setVersion(4,6);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setSwapInterval(0);
    QSurfaceFormat::setDefaultFormat(format);

    //*****      Create the application object      *****
    //***************************************************
    GuiApplication app(argc, argv);

    app.setApplicationName("Demo -- Curves and Surfaces 2024");
    app.setOrganizationName("GMlib-Project");
    app.setApplicationVersion(QT_VERSION_STR);

    // Start app-en, og la Qt-systemet overta kjøre-kontrollen.
    // ********************************************************
    return app.exec();
}



catch(const std::invalid_argument& e) {
    std::cerr << "std::invalid_argument " << e.what() << std::endl;
    exit(1);
}


catch(const std::exception& e) {
    std::cerr << "std::exception : " << e.what() << std::endl;
    exit(1);
}


catch(...) {
   std::cerr << "exception!!" << std::endl;
   exit(1);
}
