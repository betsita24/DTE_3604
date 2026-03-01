#ifndef SCENARIO_H
#define SCENARIO_H

// Qt
#include <QObject>
// Stl
#include <stdvector.h>
// locals - QmlDemo
#include "application/gmlibwrapper.h"

// GMlib
namespace GMlib {
template <typename T,int n>
class PCurve;
template <typename T,int n>
class PSurf;
}


/******************************************************************
 *****   Scenario - En scene med en visning/simulering   **********
 ******************************************************************/

class Scenario : public GMlibWrapper {
  Q_OBJECT
public:
  using GMlibWrapper::GMlibWrapper;

  void initializeScenario() override;
  void cleanupScenario()    override;

public slots:
  void actionBeforeRendering();

private:
  friend class GuiApplication;
  void setMessage(int type, int i, int j);


  //********************
  // Sub-object demos
  //********************
  void demoCurve(GMlib::PCurve<float,3>* c, int n);
  void demoSurf(GMlib::PSurf<float,3>* s, int n1, int n2);
  void demoPrepare();
  void demoClear();

  GMlib::PCurve<float,3>* lin_;
  GMlib::PCurve<float,3>* cir_;
  GMlib::PSurf<float,3>*  pla_;
  GMlib::PSurf<float,3>*  cyl_;
  GMlib::PSurf<float,3>*  sph_;
  GMlib::PSurf<float,3>*  tor_;

  GMlib::PCurve<float,3>* cur;
  GMlib::PSurf<float,3>*  sur;

  GMlib::Point<int,3>     upd;
  bool                    update_obj;
};  // End class Scenario !

#endif // SCENARIO_H
