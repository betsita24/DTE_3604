#ifndef SCENARIO_H
#define SCENARIO_H


#include "application/gmlibwrapper.h"

//GMlib
#include <core/types/gmpoint.h>
#include <core/containers/gmarraylx.h>

// qt
#include <QObject>


namespace GMlib {


  template <typename T>
  class TSVertex;



} // end namespace GMlib





class Scenario : public GMlibWrapper {
  Q_OBJECT
public:
  using GMlibWrapper::GMlibWrapper;

  void    initializeScenario() override;
  void    cleanupScenario() override;


  // FEM programming examples
  void FEMprogramming(int reg_sector, int reg_radial, int rand_boundary, float radius);

  void setupFEMregular(GMlib::ArrayLX<GMlib::TSVertex<float> >& pt, int n=10, int m=10, float radius=5);
  void setupFEMrandom(GMlib::ArrayLX<GMlib::TSVertex<float> >& pt, int n=30, float radius=5);

  bool isOK(GMlib::ArrayLX<GMlib::TSVertex<float> >& pt, int k, GMlib::Point<float,2>& pnt, float d);

  // Rolling ball examples
  void    rollingBalls();


public slots:
  void    callDefferedGL();

private:
};




#endif // SCENARIO_H
