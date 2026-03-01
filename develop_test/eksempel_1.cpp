
#include "curveNURBS.h"

// Open, Clamped and Cyclic (closed) NURBS-curves

template<typename T>
void eksampel_1(Scenario* scenario) {

  GMlib::DVector< GMlib::Vector<T,3> > c_nurbs(6);
  c_nurbs[0] = GMlib::Vector<T,3>(0, 4, 0);   c_nurbs[1] = GMlib::Vector<T,3>(1, 0, 0);
  c_nurbs[2] = GMlib::Vector<T,3>(3, 4, 0);   c_nurbs[3] = GMlib::Vector<T,3>(5.5, 2, 0);
  c_nurbs[4] = GMlib::Vector<T,3>(7, 4, 0);   c_nurbs[5] = GMlib::Vector<T,3>(8, 0, 0);

  GMlib::DVector<T> w_nurbs(6);
  w_nurbs[0] = 1; w_nurbs[1] = 1;
  w_nurbs[2] = 1; w_nurbs[3] = 1;
  w_nurbs[4] = 1; w_nurbs[5] = 1;

  auto b_nurbs1 = new GMlib::PNURBSCurve<T>(c_nurbs, w_nurbs, 3, false);
  b_nurbs1->toggleDefaultVisualizer();
  b_nurbs1->setColor(GMlib::GMcolor::blue());
  b_nurbs1->sample(200,0);
  b_nurbs1->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  b_nurbs1->setLineWidth(3);
  scenario->scene()->insert(b_nurbs1);

  w_nurbs[2] = 1/3.0;
  b_nurbs1 = new GMlib::PNURBSCurve<T>(c_nurbs, w_nurbs, 3, false);
  b_nurbs1->toggleDefaultVisualizer();
  b_nurbs1->setColor(GMlib::GMcolor::green());
  b_nurbs1->sample(200,0);
  b_nurbs1->setLineWidth(3);
  scenario->scene()->insert(b_nurbs1);

  w_nurbs[2] = 10;
  b_nurbs1 = new GMlib::PNURBSCurve<T>(c_nurbs, w_nurbs, 3, false);
  b_nurbs1->toggleDefaultVisualizer();
  b_nurbs1->setColor(GMlib::GMcolor::red());
  b_nurbs1->sample(200,0);
  b_nurbs1->setLineWidth(3);
  scenario->scene()->insert(b_nurbs1);

  auto b_nurbs2 = new GMlib::PBSplineCurve<T>(c_nurbs, 2, true);
  b_nurbs2->toggleDefaultVisualizer();
  b_nurbs2->setColor(GMlib::GMcolor::blue());
  b_nurbs2->sample(300,0);
  b_nurbs2->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  b_nurbs2->translate(1.1*c_nurbs[5]);
  b_nurbs2->setLineWidth(3);
  scenario->scene()->insert(b_nurbs2);
}


