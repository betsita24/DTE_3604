#ifndef GUIAPPLICATION_H
#define GUIAPPLICATION_H

#include "window.h"
#include "../scenario.h"
#include "../hidmanager/defaulthidmanager.h"

#include <QGuiApplication>      // qt
#include <memory>               // stl



class GuiApplication : public QGuiApplication {
  Q_OBJECT
public:
  explicit GuiApplication(int& argc, char** argv);
  ~GuiApplication() override;

private:
  Window            _window;
  Scenario          _scenario;
  DefaultHidManager _hidmanager;

private slots:
  virtual void      onSceneGraphInitialized();
  virtual void      onSceneGraphInvalidated();
  virtual void      afterOnSceneGraphInitialized();

  void              switchToLineDemo(int no_ed_pt, int cl);
  void              switchToCircleDemo(int no_ed_pt);
  void              switchToPlaneDemo(int no_ed_pt_u, int no_ed_pt_v);
  void              switchToCylinderDemo(int no_ed_pt_u, int no_ed_pt_v);
  void              switchToSphereDemo(int no_ed_pt_u, int no_ed_pt_v);
  void              switchToTorusDemo(int no_ed_pt_u, int no_ed_pt_v);

signals:
  void              signOnSceneGraphInitializedDone();

private:
  static std::unique_ptr<GuiApplication> _instance;
public:
  static const GuiApplication&            instance();
};
#endif // GUIAPPLICATION_H
