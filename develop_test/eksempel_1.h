#ifndef Examples1_H
#define Examples1_H

#include <parametrics/curves/gmpbeziercurve.h>
#include <parametrics/curves/gmpbsplinecurve.h>
#include <parametrics/curves/gmpline.h>
#include <parametrics/curves/gmplogspiral.h>
#include <parametrics/curves/gmpchrysanthemumcurve.h>
#include <parametrics/curves/gmpcircle.h>
#include <parametrics/curves/gmpblendsplinecurve.h>
#include <parametrics/curves/gmpbutterfly.h>
#include <parametrics/curves/gmpbsplinebasiscurve.h>
#include <parametrics/curves/gmpr_beziercurve.h>
#include <parametrics/curves/gmpsurfcurve.h>
#include <parametrics/curves/gmpbsplinebasiscurve.h>
#include <parametrics/curves/gmpnurbscurve.h>
#include <parametrics/curves/gmplemniskate.h>

#include <parametrics/surfaces/gmpplane.h>
#include <parametrics/surfaces/gmpcone.h>
#include <parametrics/surfaces/gmpbeziersurf.h>
#include <parametrics/surfaces/gmpbsplinesurf.h>
#include <parametrics/surfaces/gmpblendsplinesurf.h>
#include <parametrics/surfaces/gmptorus.h>
#include <parametrics/surfaces/gmpsphere.h>
#include <parametrics/surfaces/gmpcylinder.h>
#include <parametrics/surfaces/gmpmonkeysaddle.h>
#include <parametrics/surfaces/gmpbeziercurvesurf.h>
#include <parametrics/surfaces/gmphermitesurf.h>
#include <parametrics/surfaces/gmpsubsurf.h>
#include <parametrics/surfaces/gmphermitecurvesurf.h>
#include <parametrics/surfaces/gmpcoonspatch.h>
#include <parametrics/surfaces/gmpbenthorns.h>
#include <parametrics/surfaces/gmptrianguloidtrefoil.h>
#include <parametrics/surfaces/gmpseashell.h>
#include <parametrics/surfaces/gmpenneperssurface.h>
#include <parametrics/surfaces/gmpwhitneyumbrella.h>
#include <parametrics/surfaces/gmpcircularsurface.h>
#include <parametrics/surfaces/gmpkleinsbottle.h>

#include <parametrics/triangles/gmpbeziertriangle.h>
#include <parametrics/triangles/gmpsubtriangle.h>
#include <parametrics/triangles/gmpblendtriangle.h>

#include <parametrics/visualizers/gmpcurvepointsvisualizer.h>
#include <parametrics/visualizers/gmpcurvederivativesvisualizer.h>
#include <parametrics/visualizers/gmpsurfnormalsvisualizer.h>
#include <parametrics/visualizers/gmpsurfderivativesvisualizer.h>
#include <parametrics/visualizers/gmpsurfnormalsvisualizer.h>
#include <parametrics/visualizers/gmpsurfderivativesvisualizer.h>
#include <parametrics/visualizers/gmpsurfparamlinesvisualizer.h>
#include <parametrics/visualizers/gmpsurfpointsvisualizer.h>
#include <parametrics/visualizers/gmpsurftexvisualizer.h>
//#include <parametrics/visualizers/gmpsurfcontoursvisualizer.h>
#include <parametrics/visualizers/gmptrianglenormalvisualizer.h>

#include <subdivision/curves/gmlaneriesenfeldtcurve.h>
#include <subdivision/visualizers/gmsubdivcurvederivativesvisualizer.h>

#include <scene/sceneobjects/gmlines.h>
#include <scene/sceneobjects/gmpathtrack.h>
#include <scene/sceneobjects/gmpathtrackarrows.h>

#include "testSurface_1.h"
#include "testSurface_2.h"
#include "testcurve1.h"
#include "circlespline.h"
#include "testblend2Dsurf.h"
#include "SphereVertex.h"
//#include "SpherBlend2.h"
//#include "CylinderBlend2.h"
//#include "blendsurf_m.h"
#include "kleinsBottle.h"
#include "kameraSim.h"
#include "sphericalharmonics.h"




#include "../scenario.h"

#include <fstream>
#include <QImageReader>


template <typename T>
inline
T getPhi( T t ) {
  const T d = t*(1-t);
  if( d < 2.3e-308 )
    return T(0);
  else
    return 1.6571376797382103*std::exp(-(t-0.5)*(t-0.5)/d);
}



inline
double getPhi2( double t ) {
  const double _a0 = 0.0401;
  const double _a1 = 0.0174;
  const double _a2 = 0.0019;
  const double _a3 = 0.0157;
  return 1.6571376797382103*(_a0 + t*(_a1 + t*(_a2 + t*_a3)));
}


template <typename T>
inline
double getW(const DVector<T>& tt, T t, int i, int d ) {
    return double((t-tt[i])/(tt[i+d]-tt[i]));
}


template <typename T>
inline
void prnt(std::vector<GMlib::DVector<GMlib::Vector<T,3>>>& p, int n, int d=0) {
  std::cout << "p-max=" << p.size() << std::endl;
  for(int i=0; i< n; i++)
    std::cout << "p[" << i << "]= " << p[i][d] << std::endl;
  std::cout << std::endl;
}



/***************************************************************************
 *                                                                         *
 * Teste ERB-evaluering, direkte først, så approksimasjon                  *
 *                                                                         *
 ***************************************************************************/

void testERBeval() {

  double a = 0;
  GMTimer tiden;

  tiden.getMilli(true);
  for(int i=0; i<10000000;i++)
    a += getPhi(i*0.00000001);

  std::cout << "1: tiden er: " << tiden.getMilli() << std::endl;
  std::cout << "1: a=: " << a << std::endl;

  a = 0;
  tiden.getMilli(true);
  for(int i=0; i<10000000;i++)
    a += getPhi2(i*0.00000001);

  std::cout << "2: tiden er: " << tiden.getMilli(true) << std::endl;
  std::cout << "2: a=: " << a << std::endl;
}


/***************************************************************************
 *                                                                         *
 * Enkel kurve implementert. Gir oppskrift på hvordan lage kurver          *
 *                                                                         *
 ***************************************************************************/

template<typename T>
void eksampel_0(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  auto* cu = new testCurve1<T>();
  cu->toggleDefaultVisualizer();

  auto der = new GMlib::PCurveDerivativesVisualizer<T,3>();
  der->setDerivative(1);
  der->setStride(5);
  der->setColor(GMlib::GMcolor::navy());
  cu->insertVisualizer(der);

  der = new GMlib::PCurveDerivativesVisualizer<T,3>();
  der->setDerivative(2);
  der->setStride(5);
  der->setColor(GMlib::GMcolor::plum());
  cu->insertVisualizer(der);

  der = new GMlib::PCurveDerivativesVisualizer<T,3>();
  der->setDerivative(3);
  der->setStride(5);
  der->setColor(GMlib::GMcolor::gold());
  cu->insertVisualizer(der);

  // Note that sample() must be called after inserting all visualizers!!!
  cu->sample(81,3);
  cu->setLineWidth(5);
  cu->translate(tr_v);
  scenario->scene()->insert(cu);
}


template<typename T>
void eksampel_0b(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  auto plem = new GMlib::PLemniskate<float>(12,8);

  auto der_vis = new GMlib::PCurveDerivativesVisualizer<float,3>();
  der_vis->setColor(GMlib::GMcolor::green());
  der_vis->setDerivative(1);
  der_vis->setStride(8);
  der_vis->setLineWidth(2);
  plem->insertVisualizer(der_vis);

  auto cp_vis = new GMlib::PCurvePointsVisualizer<float,3>(8);
  cp_vis->setColor(GMlib::GMcolor::darkOrchid());
  plem->insertVisualizer(cp_vis);

  plem->toggleDefaultVisualizer();
  plem->setColor(GMlib::GMcolor::chocolate());
  plem->setLineWidth(5);
  // Note that sample() must be called after inserting all visualizers!!!
  plem->sample(81,1);
  plem->translate(tr_v);
  scenario->scene()->insert(plem);

  plem->toggleDisplaySurroundingSphere(); // Must always be called after sample()
}



/***************************************************************************
 *                                                                         *
 * NURBS-kurve 3 forskjellige vekter w = 1, w = 1/3, w = 10                *
 *                                                                         *
 ***************************************************************************/

template<typename T>
void eksampel_1(Scenario* scenario, bool closed = false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::DVector< GMlib::Vector<T,3> > pt(6);
  pt[0] = GMlib::Vector<T,3>(0, 4, 0);   pt[1] = GMlib::Vector<T,3>(1, 0, 0);
  pt[2] = GMlib::Vector<T,3>(3, 4, 0);   pt[3] = GMlib::Vector<T,3>(5.5, 2, 0);
  pt[4] = GMlib::Vector<T,3>(7, 4, 0);   pt[5] = GMlib::Vector<T,3>(8, 0, 0);

  GMlib::DVector<T> w(6);
  w[0] = 1; w[1] = 1;
  w[2] = 1; w[3] = 1;
  w[4] = 1; w[5] = 1;

  auto nurbs = new GMlib::PNURBSCurve<T>(pt, w, 3, closed);
  nurbs->toggleDefaultVisualizer();
  nurbs->setColor(GMlib::GMcolor::blue());
  nurbs->sample(200,0);
  nurbs->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  nurbs->setLineWidth(3);
  nurbs->translate(tr_v);
  scenario->scene()->insert(nurbs);

  w[2] = 1/3.0;
  nurbs = new GMlib::PNURBSCurve<T>(pt, w, 3, closed);
  nurbs->toggleDefaultVisualizer();
  nurbs->setColor(GMlib::GMcolor::gold());
  nurbs->sample(200,0);
  nurbs->setLineWidth(3);
  nurbs->translate(tr_v);
  scenario->scene()->insert(nurbs);

  w[2] = 10;
  nurbs = new GMlib::PNURBSCurve<T>(pt, w, 3, closed);
  nurbs->toggleDefaultVisualizer();
  nurbs->setColor(GMlib::GMcolor::red());
  nurbs->sample(200,0);
  nurbs->setLineWidth(3);
  nurbs->translate(tr_v);
  scenario->scene()->insert(nurbs);


  auto kul = new PSphere<float>(0.1);
  kul->toggleDefaultVisualizer();
  kul->setMaterial(GMlib::GMmaterial::polishedRed());
  kul->sample(10,10,1,1);
  kul->translate(tr_v+pt[2]);
  scenario->scene()->insert(kul);
}



/***************************************************************************
 *                                                                         *
 * Standard B-splinekurve, åpen eller lukket                               *
 *                                                                         *
 ***************************************************************************/

template<typename T>
void eksampel_2(Scenario* scenario, bool closed, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::DVector< GMlib::Vector<T,3> > pt(6);
  pt[0] = {0, 4, 0};   pt[1] = {1,   0, 0};
  pt[2] = {3, 4, 0};   pt[3] = {5.5, 2, 0};
  pt[4] = {7, 4, 0};   pt[5] = {8,   0, 0};

  auto cu = new GMlib::PBSplineCurve<T>(pt, 2, closed);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::blue());
  cu->sample(300,0);
  cu->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  cu->translate(tr_v);
  cu->setLineWidth(3);
  scenario->scene()->insert(cu);
}


template<typename T>
void eksampel_2b(Scenario* scenario, bool closed = true, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::DVector< GMlib::Vector<T,3> > c25(8);
  c25[0] = {0,-1.1,0}; c25[1] = {0, 0,  0}; c25[2] = {1, 1,  0}; c25[3] = {2, 1,  0};
  c25[4] = {3, 0,  0}; c25[5] = {4, 1,  0}; c25[6] = {5, 0,  0}; c25[7] = {4,-1.1,0};

  auto cu = new GMlib::PBSplineCurve<T>(c25, 3, closed);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::red());
  cu->sample(300,1);
  cu->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  cu->translate(tr_v);
  cu->setLineWidth(2);
  scenario->scene()->insert(cu);
}



/***************************************************************************
 *                                                                         *
 * Standard Bezierkurve med  1. og 2.-deriverte                            *
 *                                                                         *
 ***************************************************************************/

template<typename T>
void eksampel_3(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::ifstream inn1Bez("data/dataBezCu_1.txt");
  GMlib::PCurve<float,3>* bez = new GMlib::PBezierCurve<float>(inn1Bez,1);
  inn1Bez.close();

  // auto d3vis = new GMlib::PCurvePointsVisualizer<float,3>(10);
  // bez->insertVisualizer(d3vis);

  auto der = new GMlib::PCurveDerivativesVisualizer<float,3>();
  der->setDerivative(1);
  der->setColor(GMlib::GMcolor::navy());
  bez->insertVisualizer(der);

  der = new GMlib::PCurveDerivativesVisualizer<float,3>();
  der->setDerivative(2);
  der->setColor(GMlib::GMcolor::plum());
  bez->insertVisualizer(der);

  bez->toggleDefaultVisualizer();
  bez->setColor(GMlib::GMcolor::peru());
  bez->showSelectors(0.5);
  bez->sample(20,2);
  bez->translate(tr_v);
  scenario->scene()->insert(bez);
}



/***************************************************************************
 *                                                                         *
 * Standard Bezier triangle                                                *
 *                                                                         *
 ***************************************************************************/

template<typename T>
void eksempel_4(Scenario* scenario, int sample=10, int stride = 1, bool edge = false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::DVector<Point<T,3>> ctr(10);

  ctr[0] = {0,0,0};      ctr[1] = {1,T(0.5),T(0.3)}; ctr[2] = {1,T(-0.5),T(-0.5)};
  ctr[3] = {2,1,0};      ctr[4] = {2, 0, T(0.4)};    ctr[5] = {2,-1,0};
  ctr[6] = {3,T(1.5),0}; ctr[7] = {3,T(0.75),-1};    ctr[8] = {3,T(-0.75),0};
  ctr[9] = {3,T(-1.5),0};

  auto bzt = new GMlib::PBezierTriangle<T>(ctr);
  bzt->toggleDefaultVisualizer();
  auto* nor_vis1 = new GMlib::PTriangleNormalsVisualizer<T,3>;
  if(edge)
      nor_vis1->edgeOnly();
  nor_vis1->setStride(stride);
  bzt->insertVisualizer(nor_vis1);
  bzt->sample(sample, 1);
  bzt->showSelectors(T(0.2), true);
  bzt->translate(tr_v);
  scenario->scene()->insert(bzt);
}


/***************************************************************************
 *                                                                         *
 * Standard Beziersurf fra fil - test   (også eksempel på - til fil)       *
 *                                                                         *
 ***************************************************************************/

template<typename T>
void eksempel_4TPS(Scenario* scenario, const std::string& file_name, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::ifstream inn(file_name);
  auto pbz = new GMlib::PBezierSurf<T>(inn, 1);
  inn.close();

  pbz->setMaterial(GMlib::GMmaterial::polishedBronze());
  pbz->showSelectors(0.3f, true);
  pbz->toggleDefaultVisualizer();
  auto* vis1 = new GMlib::PSurfPointsVisualizer<T,3>();
  pbz->insertVisualizer(vis1);
  pbz->sample(21,21,1,1);
  pbz->translate(tr_v);
  scenario->scene()->insert(pbz);

//  std::ofstream ut("data/data_testBezStream.txt");
//  if(ut.is_open()) {
//     ut << (*pbz);
//     ut.close();
//  } else
//     std::cout << "data_testBezStream.txt er ikke åpen" << std::endl;
}


/***************************************************************************
 * Standard B-spline curve tre eksempler                                   *
 *  5: Lukkede kurver grad 2 til 20 som biter seg selv i halen             *
 *  6: Fra fil lukket eller åpen kurve                                     *
 *  7: 1.grads kurve visualiseres med punkter                              *
 ***************************************************************************/

template<typename T>
void eksempel_5(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::ifstream inn1B_Spl("data/data33a.txt");
  for(int i=2; i<21; i++) {
    inn1B_Spl.seekg(0,inn1B_Spl.beg);
    auto cu = new GMlib::PBSplineCurve<T>(inn1B_Spl, true);
    cu->setDegree(i);
    cu->toggleDefaultVisualizer();
    cu->sample(100,1);
    cu->translate(tr_v);
    cu->showSelectors(T(0.3));
    scenario->scene()->insert(cu);
  }
  inn1B_Spl.close();
}


template<typename T>
void eksempel_6(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::ifstream inn1B_Spl("data/data32.txt");
  auto* cu = new GMlib::PBSplineCurve<T>(inn1B_Spl, true);
  inn1B_Spl.close();
  cu->setDegree(5);
  cu->toggleDefaultVisualizer();
  //      cu->toggleClose();
  cu->scale(2.0f);
  cu->sample(100,1);
  cu->translate(tr_v);
  cu->showSelectors(T(0.4));
  scenario->scene()->insert(cu);
}


template<typename T>
void eksempel_7(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::vector< GMlib::Vector<T,3> > cp = {{0,1,0},{1,0,0},{2,1,0},{3,1,0},{3,0,0}};

  auto su = new GMlib::PBSplineCurve<T>(cp, 1, false);
  auto cp_viz = new GMlib::PCurvePointsVisualizer<T,3>(10);
  su->insertVisualizer(cp_viz);
  su->sample(100,0);
  su->setColor(GMlib::GMcolor::red());
  su->setLineWidth(4);
  su->showSelectors(0.13f,true,GMlib::GMmaterial::bronze());
  su->translate(tr_v);
  scenario->scene()->insert(su);
}


/***************************************************************************
 *                                                                         *
 * Enkel 3.grads Bezierkurve og avledede ERBS-kurver                       *
 *                                                                         *
 ***************************************************************************/


template<typename T>
void eksempel_7a(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

    DVector< Vector<T,3> > bc(4);
    bc[0] = {0,0,0}; bc[1] = {1,2,0}; bc[2] = {2,2,0}; bc[3] = {3,0,0};

    GMlib::PCurve<T,3>* bez = new GMlib::PBezierCurve<T>(bc);
    bez->showSelectors(0.3);
    bez->toggleDefaultVisualizer();
    bez->sample(80,0);
    bez->translate(tr_v);
    scenario->scene()->insert(bez);

    GMlib::PCurve<T,3>* ebez = new GMlib::PBlendSplineCurve<T>( bez, 3);
    ebez->toggleDefaultVisualizer();
    ebez->sample(80,0);
    ebez->translate(tr_v + GMlib::Vector<float,3>(-8, 0, 0));
    scenario->scene()->insert(ebez);

    ebez = new GMlib::PBlendSplineCurve<T>( bez, 3);
    ebez->toggleDefaultVisualizer();
    ebez->sample(80,0);
    ebez->translate(tr_v + GMlib::Vector<float,3>(-12, 0, 0));
    scenario->scene()->insert(ebez);

    bez = new GMlib::PBezierCurve<T>(bc);
    bez->showSelectors(0.3);
    bez->toggleDefaultVisualizer();
    bez->sample(80,0);
    bez->translate(tr_v + GMlib::Vector<float,3>(-4, 0, 0));
    scenario->scene()->insert(bez);
}



/*************************************************************************
 *      B-splinekurver og hermiteinterpolering (side 98-99 i boka)       *
 *************************************************************************/


template<typename T>
void eksempel_51(Scenario* scenario, bool close = false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::vector<GMlib::Point<T,3>>  pnt = {{0,0,0},{1,0,0},{1,1,0},{2,1,0},{2,0,0}};
  std::vector<T> _x = {0, 0.8f, 2.1f, 3.2f, 4};
  if(close) _x.push_back(5);

  GMlib::Vector<T,3> vs(1,0,0), ve(1,0,0);
  GMlib::PBSplineCurve<T>* bs;
  if(close)
    bs = new GMlib::PBSplineCurve<T>(pnt, _x, close, 1);
  else
    bs = new GMlib::PBSplineCurve<T>(pnt, _x, vs, ve, 1);
  bs->toggleDefaultVisualizer();
  bs->sample(100,0);
  bs->showSelectors(0.1f);
  bs->translate(tr_v);
  scenario->scene()->insert(bs);

  for(int i=0;i<4; i++) {
    auto* line = new GMlib::PLine<T>(pnt[i], pnt[i+1]);
    line->toggleDefaultVisualizer();
    line->setColor(GMlib::GMcolor::blue());
    line->sample(4,0);
    line->setLineWidth(2);
    line->translate(tr_v);
    scenario->scene()->insert(line);
  }
  if(close){
    auto* line = new GMlib::PLine<T>(pnt[4], pnt[0]);
    line->toggleDefaultVisualizer();
    line->setColor(GMlib::GMcolor::blue());
    line->sample(4,0);
    line->setLineWidth(2);
    line->translate(tr_v);
    scenario->scene()->insert(line);
  }

  for(int i=0; i< 5; i++)
    std::cout << (*bs)(_x[i]).roundOff() << std::endl;
}



/*************************************************************************
 *  B-splinekurver og minste kvadrater, approksimerer del av en sirkel   *
 *************************************************************************/


template<typename T>
void eksempel_52(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0,0,0}) {

    GMlib::Vector<T,3> p1(0,0,0);
    GMlib::Vector<T,3> p2(5,5,0);
    GMlib::Vector<T,3> p3(6,0,0);
    auto su23 = new GMlib::PArc<T>(p1,p2,p3,3);
    su23->toggleDefaultVisualizer();
    su23->sample(200,0);
    su23->setColor(GMlib::GMcolor::black());
    su23->setLineWidth(2);
    su23->translate(tr_v);
    scenario->scene()->insert(su23);

    auto su24 = new GMlib::PBSplineCurve<T>(*su23, 3, 5, 60);
    su24->toggleDefaultVisualizer();
    su24->sample(200,0);
    su24->setColor(GMlib::GMcolor::red());
    su24->setLineWidth(3);
    su24->translate(tr_v);
    su24->showSelectors(0.2f,true,GMlib::GMmaterial::bronze());
    scenario->scene()->insert(su24);
}





/*************************************************************************
 *  Lane-Riesenfeldt  subdivisjon. kurveeksempel                         *
 *************************************************************************/


template<typename T>
void eksempel_53(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0,0,0}) {

    GMlib::DVector< GMlib::Point<double,3> > c(10);
    c[0]={0,   0,   0}; c[1]= {-4,  36.6,0};
    c[2]={38.8,48.8,0}; c[3]= {73.4,36.6,0};
    c[4]={75.2,   1,0}; c[5]= {49.1,0.3, 0};
    c[6]={39.8,30.5,0}; c[7]= {10.5,29.5,0};
    c[8]={8.7, 7.6, 0}; c[9]= {34.4, -1, 0};

    auto cu = new GMlib::LaneRiesenfeldtCurve<double>(c, 3, true);
    cu->toggleDefaultVisualizer();
    cu->setColor(GMlib::GMcolor::blue());
    auto cu_dir = new GMlib::SubDivCurveDerivativesVisualizer<double>();
    cu_dir->setDerivative(1);
    cu_dir->setStride(3);
    cu->insertVisualizer(cu_dir);
    cu->sample(5,1);
    cu->showSelectors(1.2,true,GMlib::GMmaterial::bronze());
    cu->setLineWidth(2);
    cu->translate(-1.1*c[6]);
    scenario->scene()->insert(cu);
}



/***************************************************************************
 * Type 1: Kule med normaler eller deriverte                               *
 * Type 2: Sylinder                                                        *
 * Type 3: Kleins flaske                                                   *
 * Type 4: torus med kurve                                                 *
 ***************************************************************************/

template<typename T>
void eksempel_7_flater(int type, Scenario* scenario, GMlib::Vector<float,3> tr_v={0, 0, 0}, bool normals=false, bool derivatives=false, bool u=true, int der=1) {

    int ud=0,vd=0;
    if(u)   ud=der;
    else    vd=der;
    auto n_viz = new GMlib::PSurfNormalsVisualizer<T,3>;
    n_viz->setStride(4);
    auto d_viz = new GMlib::PSurfDerivativesVisualizer<T,3>(ud,vd);
    d_viz->setStride(4);
    GMlib::PSurf<T,3>* su=nullptr;

  switch(type) {
  case 1: {
    auto sph1 = new PSphere<T>();
    sph1->toggleDefaultVisualizer();
    sph1->sample(42,14,1,1);
    su = sph1;
    break;}
  case 2: {
    auto sph2 = new PCylinder<T>(1,1,4);
    sph2->toggleDefaultVisualizer();
    sph2->sample(6,42,1,1);
    su = sph2;
    break;}
  case 3: {
    auto pc1 = new PKleinsBottle<T>();
    pc1->toggleDefaultVisualizer();
    pc1->sample(60,30,1,1);
    su = pc1;
    break; }
  case 4: {
    auto* s1 = new GMlib::PTorus<T>();
    s1->toggleDefaultVisualizer();
    s1->sample(101,26,1,1);
    s1->rotate(60, GMlib::Vector<float,3>(1,0,0));
    su = s1;

    GMlib::Point<T,2> p1, p2;
    p1 = {T(0.1), T(0.1)}; p2= {T(1.2*M_PI), T(1.9*M_PI)};
    auto c2_u = new GMlib::PSurfCurve<T>(s1, p1, p2);
    c2_u->toggleDefaultVisualizer();
    c2_u->setColor(GMlib::GMcolor::blue());
    c2_u->setLineWidth(4);
    c2_u->sample(40,1);
    scenario->scene()->insert(c2_u);
//    s1->insert(c2_u);
    break; }
  }

  if(su){
      if(normals)
          su->insertVisualizer(n_viz);
      if(derivatives)
          su->insertVisualizer(d_viz);
      su->translate(tr_v);
      scenario->scene()->insert(su);
  }
}



/*************************************************************************
  * Standar example - A surface is moveing in along a "curve"-track.      *
  * The example includes path track and path track arrows                 *
  * The object is also locked at another object (a cone).                 *
  *************************************************************************/

template<typename T>
void firstDemo(Scenario* scenario, bool track=false, bool arrow=false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::Material mc(GMlib::GMmaterial::polishedBronze());
  GMlib::Material mm(GMlib::GMmaterial::ruby());
  mm.set(45.0);

  auto pc1 = new GMlib::PCone<T>(2,5);
  pc1->toggleDefaultVisualizer();
  pc1->setMaterial(mm);
  pc1->sample(5,40,1,1);
  pc1->translate(GMlib::Vector<float,3>(0,0,5));
  scenario->scene()->insert(pc1);

  auto ptom = new TestSurface_1();
  ptom->setMaterial(mc);
  ptom->toggleDefaultVisualizer();
  ptom->sample(60,60,1,1);
  ptom->test02();
  ptom->lock(pc1);
  scenario->scene()->insert(ptom);
  if(track) {
    auto ptrack  = new GMlib::PathTrack(15000,5);
    ptrack->setLineWidth(2);
    ptom->insert(ptrack);
    if(arrow){
      auto ptrack2 = new GMlib::PathTrackArrows(300,100);
      ptrack2->setArrowLength(4);
      ptrack2->setLineWidth(2);
      ptom->insert(ptrack2);
    }
  }
}


/*************************************************************************
 * Special example - A curve is modelling a butterfly.                   *
 * The butterfly can simulate flying with several parameters             *
 * as speed and hight of movement.                                       *
 *************************************************************************/


template<typename T>
void eksempel_9(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::PButterfly<T>* cu = new PButterfly<T>(1,true);
  cu->toggleDefaultVisualizer();
  cu->sample(2000,1);
  cu->translate(tr_v);
  cu->roll(90);
  cu->turn(90);
  scenario->scene()->insert(cu);
}




/*************************************************************************
 * Special example - Viser 2D blendingbasis, se side 215 i blending-boka *
 *************************************************************************/


template<typename T>
void eksempel_10(Scenario* scenario, bool normels=false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  auto* ts = new TestSurface_2<T>();
  ts->toggleDefaultVisualizer();
  if(normels){
    auto* n_viz = new GMlib::PSurfNormalsVisualizer<T,3>;
    ts->insertVisualizer(n_viz);
  }
  ts->sample(50,50,1,1);
  scenario->scene()->insert(ts);
}



/*************************************************************************
 * Special example - Viser B-splinebasis, se side 82-84 i blending-boka  *
 *************************************************************************/


template<typename T>
void eksempel_11(Scenario* scenario, const std::vector<T>& t, int d=3, bool schoenberg = false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::DVector<T> _t;
  _t = t;
  int n = t.size()-d-1;

  for(int i=0; i<n; i++) {
    GMlib::DVector<T> _tt = _t.getSubVector(i,i+d+2);
    auto bsb = new GMlib::PBSplineBasisCurve<T>(_tt);
    bsb->setSchoenberg(schoenberg);
    bsb->toggleDefaultVisualizer();
    bsb->setColor(GMlib::GMcolor::black());
    bsb->setLineWidth(2);
    bsb->sample(61,0);
    bsb->translate(tr_v);
    scenario->scene()->insert(bsb);
  }
}




/*************************************************************************
 * Special example - Viser B-splinebasis, se side 82-84 i blending-boka  *
 *************************************************************************/


template<typename T>
void eksempel_12(Scenario* scenario, int j, const std::vector<T>& m = {6,12,2,6,1,8,4,15}, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {
  if(j>6){
    std::cout << "There are only 6 pictures available." << std::endl;
    return;
  }
  std::vector<std::string> st;
  st.push_back("data/P9140106.jpg");
  st.push_back("data/bok_eng_A.jpg");
  st.push_back("data/torus1");
  st.push_back("data/100_0646");
  st.push_back("data/mms_20160531_191101");
  st.push_back("data/DSC_6506");
  st.push_back("data/colormap.jpg");

  QImageReader reader(st[j].c_str());
  QImage img = reader.read();
  if(img.isNull())
    std::cerr << "Feil: " << reader.errorString().toStdString() << std::endl;
  img.convertTo(QImage::Format_RGBA8888);
  GMlib::GL::Texture texture1;
  texture1.create(GL_TEXTURE_2D);
  texture1.texImage2D(0, GL_RGB, img.width(), img.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE,img.bits());
  auto tex_visualizer = new GMlib::PSurfTexVisualizer<T,3>;
  tex_visualizer->setTexture(texture1);
  auto cu = new PSphericalHarmonics<T>(m);
  cu->setMaterial(GMmaterial::pearl());
  cu->insertVisualizer(tex_visualizer);
  cu->sample(400,400,1,1);
  scenario->scene()->insert(cu);
}



/***************************************************************************
 * Special example - gjenomfører en basistest for å finne topp og greville *
 ***************************************************************************/

void BsplineBasistest(Scenario* scenario, DVector<double> t, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

    auto pbcu = new PBSplineBasisCurve<double>(t);
    pbcu->toggleDefaultVisualizer();
    pbcu->sample(100,1);
    scenario->scene()->insert(pbcu);

    double ttt=t[1];
    for(int i=2; i< t.getDim()-1; i++) ttt += t[i];
    ttt /= (t.getDim()-2);
    Point<double,3> pt1 = pbcu->getPosition(ttt);

    double ttt1 = pbcu->getParStart();
    double ttt3 = pbcu->getParEnd();
    double ttt2 = (ttt1+ttt3)/2;
    for(int i=0; i<25; i++){
        Vector<double,3> dv = pbcu->getDer1(ttt2);
        if(dv[0]>0.0) ttt1 = ttt2;
        else          ttt3 = ttt2;
        ttt2 = (ttt1+ttt3)/2;
    }
    std::cout << "top    : " << ttt2 << std::endl;
    std::cout << "greville: " << ttt << std::endl;
}



/***************************************************************************
 * Lokale koordinater - eksempel :                                         *
 * Globalt koordinatsystem vises i blått                                   *
 * Lokalt koordinatsystem vises i rødt                                     *
 * Et punkt og projeksjonene på det lokale koordinatysystemet vises i grønt*
 ***************************************************************************/


template<typename T>
void localCoordinates(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  UnitVector<float,3> rot = {1.0f, 0.4f,0.3f};
  std::vector<Point<T,3>> pt = {{0,0,0}, {1,0,0}, {0,1,0}, {0,0,1}};
  std::vector<int> ix = {0,1, 0,2, 0,3};

  auto axes = new Lines<T>(pt, ix, GMcolor::blue());
  axes->setLineWidth(2);
  scenario->scene()->insert(axes);

  HqMatrix<T,3> mr(Angle(30), rot);
  pt[1] = mr * pt[1];  pt[2] = mr * pt[2];  pt[3] = mr * pt[3];

  axes = new Lines<T>(pt, ix, GMcolor::red());
  axes->setLineWidth(2);
  axes->translate(tr_v);
  scenario->scene()->insert(axes);

  pt.push_back({0.7f, 0.4f, 0.5f});
  pt[1] *= pt[4][0];  pt[2] *= pt[4][1];  pt[3] *= pt[4][2];
  ix = {1,4, 2,4, 3,4};

  axes = new Lines<T>(pt, ix, GMcolor::green());
  axes->setLineWidth(2);
  axes->translate(tr_v);
  scenario->scene()->insert(axes);
}




/***************************************************************************
 * Lokale koordinater - eksempel :                                         *
 * Globalt koordinatsystem vises i blått                                   *
 * Lokalt koordinatsystem vises i rødt                                     *
 * Et punkt og projeksjonene på det lokale koordinatysystemet vises i grønt*
 ***************************************************************************/


void camerSim6(Scenario* scenario, bool split_in_6 = true, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

    auto nca = new GMlib::KameraSim(0.8);
    nca->setVisible(true);
    nca->makeFrustrum(split_in_6);
    nca->rotate(80,{1,0,0});
    nca->rotate(30,{0,0,1});
    nca->rotate(30,{0,1,0});
    nca->translate( GMlib::Vector<float,3>(40,0,0) + tr_v );
    scenario->scene()->insert(nca);
}


#endif // Examples1_H
