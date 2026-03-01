#ifndef Ex_SUB_DIV_H
#define Ex_SUB_DIV_H

#include <parametrics/curves/gmpcircle.h>
#include <parametrics/curves/gmpsurfcurve.h>
#include <parametrics/curves/gmpbsplinecurve.h>

#include <parametrics/surfaces/gmpbeziersurf.h>
#include <parametrics/surfaces/gmpcylinder.h>
#include <parametrics/surfaces/gmpsphere.h>
#include <parametrics/surfaces/gmptorus.h>
#include <parametrics/surfaces/gmpmonkeysaddle.h>
#include <parametrics/surfaces/gmpsubsurf.h>
#include <parametrics/surfaces/gmphermitesurf.h>
#include <parametrics/surfaces/gmphermitecurvesurf.h>
#include <parametrics/surfaces/gmpcoonspatch.h>
#include <parametrics/surfaces/gmpbeziercurvesurf.h>

#include <parametrics/visualizers/gmpcurvederivativesvisualizer.h>
#include <parametrics/visualizers/gmpsurfderivativesvisualizer.h>
#include <parametrics/visualizers/gmpsurfparamlinesvisualizer.h>

#include <subdivision/curves/gmchaikinscurve.h>
#include <subdivision/curves/gmcatmullromcurve.h>
#include <subdivision/curves/gmcatmullclarkcurve.h>
#include <subdivision/curves/gmlaneriesenfeldtcurve.h>

#include <subdivision/surfaces/gmcatmullclarksurf.h>
#include <subdivision/surfaces/gmdoosabinsurf.h>
#include <subdivision/surfaces/gmmidtedgesurf.h>
#include <subdivision/surfaces/gmloopsurf.h>
#include <subdivision/surfaces/gmsqrt3surf.h>
#include <subdivision/surfaces/gmbutterflysurf.h>
#include <subdivision/surfaces/gmmodifiedbutterflysurf.h>
#include <subdivision/surfaces/gmquadinterpolationsurf.h>

#include <scene/sceneobjects/gmlines.h>

#include "testblend2Dsurf.h"
#include "simpleCurve.h"


// std-biblioteket
#include <stdvector.h>

#include "../scenario.h"
using namespace GMlib;


struct CurveObj {
    PCurve<float,3>* c;
    Point<float,2>  p[2];
    Vector<float,2> v[2];
    CurveObj(PCurve<float,3>* cu, const Point<float,2> p1, const Point<float,2> p2,
             const Vector<float,2> v1, const Vector<float,2> v2)
    { c=cu; p[0]=p1; p[1]=p2; v[0]=v1; v[1]=v2; }
};



//******** Catmull-Clark ********
void ex_Subdiv1(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

  std::vector<int> idx = {    // Indekser i "pt" til hver av de
  1,3,2,0, 0,2,6,4, 1,0,4,5,  // 6 firkantene vi starter med
  2,3,7,6, 3,1,5,7, 4,6,7,5 };

  std::vector<int> f = { 0, 4, 8, 12, 16, 20, 24 };

  auto sudi1 = new CatmullClarkSurf(f, idx, pt, 8); // Vi bruker bare de 8 første punktene uansett hvor mange det er i pt
  sudi1->sample(4);
  sudi1->scale({8,8,8});
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}


//******** Doo-Sabin ********
void ex_Subdiv2(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

  std::vector<int> idx = {
  1,3,2,0, 0,2,6,4, 1,0,4,5,
  2,3,7,6, 3,1,5,7, 4,6,7,5 };

  std::vector<int> f = { 0, 4, 8, 12, 16, 20, 24 };

  auto sudi1 = new DooSabinSurf(f, idx, pt, 8); // Vi bruker bare de 8 første punktene uansett hvor mange det er i pt
  sudi1->sample(4);
  sudi1->scale({8,8,8});
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}


//******** Midt-Edge ********
void ex_Subdiv3(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

  std::vector<int> idx = {
  1,3,2,0, 0,2,6,4, 1,0,4,5,
  2,3,7,6, 3,1,5,7, 4,6,7,5 };

  std::vector<int> f = { 0, 4, 8, 12, 16, 20, 24 };

  auto sudi1 = new MidtEdgeSurf(f, idx, pt, 8); // Vi bruker bare de 8 første punktene uansett hvor mange det er i pt
  sudi1->sample(6);
  sudi1->scale(8);
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}


//******** Loop ********
void ex_Subdiv4(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

  std::vector<int> idx = {
  1,3,2,0, 0,2,6,4, 1,0,4,5,
  2,3,7,6, 3,1,5,7, 4,6,7,5 };

  std::vector<int> f = { 0, 4, 8, 12, 16, 20, 24 };

  auto sudi1 = new LoopSurf(f, idx, pt, 8); // Vi bruker bare de 8 første punktene uansett hvor mange det er i pt
  sudi1->sample(3);
  sudi1->scale({8,8,8});
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}


//******** Sqrt(3)-Kobbelt ********
void ex_Subdiv5(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

  std::vector<int> idx = {
  1,3,2,0, 0,2,6,4, 1,0,4,5,
  2,3,7,6, 3,1,5,7, 4,6,7,5 };

  std::vector<int> f = { 0, 4, 8, 12, 16, 20, 24 };

  auto sudi1 = new Sqrt3Surf(f, idx, pt, 8); // Vi bruker bare de 8 første punktene uansett hvor mange det er i pt
  sudi1->sample(4);
  sudi1->scale({8,8,8});
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}


//******** Butterfly ********
void ex_Subdiv6(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

//  std::vector<int> idx = {1,3,2,0, 0,2,6,4, 1,0,4,5,  2,3,7,6, 3,1,5,7, 4,6,7,5 };
//  std::vector<int>   f = {0, 4, 8, 12, 16, 20, 24};

  std::vector<int> idx = {10,0,2, 10,2,6, 10,6,4, 10,4,0, 11,3,1, 11,1,5, 11,5,7, 11,7,3, 8,2,0, 8,0,1, 8,1,3, 8,3,2,
                           9,6,7,  9,7,5,   9,5,4,  9,4,6, 12,1,0, 12,0,4, 12,4,5, 12,5,1,13,3,7,13,7,6,13,6,2,13,2,3};

  std::vector<int> f = {0,3,6,9,12,15,18,21,24,27,30,33,36,39,42,45,48,51,54,57,60,63,66,69,72};

  auto sudi1 = new ButterflySurf(f, idx, pt);
  sudi1->sample(3);
  sudi1->scale({8,8,8});
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}


//******** Modified Butterfly ********
void ex_Subdiv7(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

  std::vector<int> idx = {10,0,2, 10,2,6, 10,6,4, 10,4,0, 11,3,1, 11,1,5, 11,5,7, 11,7,3, 8,2,0, 8,0,1, 8,1,3, 8,3,2,
                           9,6,7,  9,7,5,   9,5,4,  9,4,6, 12,1,0, 12,0,4, 12,4,5, 12,5,1,13,3,7,13,7,6,13,6,2,13,2,3};

  std::vector<int> f = {0,3,6,9,12,15,18,21,24,27,30,33,36,39,42,45,48,51,54,57,60,63,66,69,72};

  auto sudi1 = new ModifiedButterflySurf(f, idx, pt);
  sudi1->sample(3);
  sudi1->scale({8,8,8});
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}


void ex_Subdiv8(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

  std::vector<int> idx = {1,3,2,0, 0,2,6,4, 1,0,4,5,
                          2,3,7,6, 3,1,5,7, 4,6,7,5};

  std::vector<int>   f = { 0, 4, 8, 12, 16, 20, 24 };

  auto sudi1 = new QuadInterpolationSurf(f, idx, pt, 8); //Vi bruker bare de 8 første punktene uansett hvor mange det er i pt
  sudi1->sample(4);
  sudi1->scale({8,8,8});
  if(normals)
    sudi1->toggleNormals(0.3);
  scenario->scene()->insert(sudi1);
}



void ex_Subdiv8A(Scenario* scenario, std::vector<Point<float,3>>& pt, bool normals = false) {

   std::vector<int> idx = {
  0,   4,  5,  1,     1,  5,  6,  2,     2,  6,  7,  3,     4,  8,  9,  5,
  6,  10, 11,  7,     8, 12, 13,  9,     9, 13, 14, 10,    10, 14, 15, 11,
  20, 16, 17, 21,    21, 17, 18, 22,    22, 18, 19, 23,    24, 20, 21, 25,
  26, 22, 23, 27,    28, 24, 25, 29,    29, 25, 26, 30,    30, 26, 27, 31,
  16,  0,  1, 17,    17,  1,  2, 18,    18,  2,  3, 19,    25,  9, 10, 26,
  31, 15, 14, 30,    30, 14, 13, 29,    29, 13, 12, 28,    22,  6,  5, 21,
  19,  3,  7, 23,    23,  7, 11, 27,    27, 11, 15, 31,    21,  5,  9, 25,
  28, 12,  8, 24,    24,  8,  4, 20,    20,  4,  0, 16,    26, 10,  6, 22 };

  std::vector<int> f = {
  0,   4,  8, 12, 16, 20, 24, 28,  32,  36,  40,  44,  48,  52,  56,  60, 64,
  68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 128 };

  auto sudi1 = new QuadInterpolationSurf(f, idx, pt);
  sudi1->scale({3, 3, 3});
  sudi1->sample(4);
  if(normals)
    sudi1->toggleNormals(0.5);
  scenario->scene()->insert(sudi1);
}



//   KUBE - for subdivisjon QUADS (plottes i blått)
//**************************************************


void ex_kubeQuad(Scenario* scenario, std::vector<Point<float,3>>& po, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::vector<int> ix  = { 0,3,  0,12, 12,15, 15,3,        // Ytre kube
                          0,16,  3,19, 12,28, 15,31,
                         16,19, 16,28, 19,31, 28,31,
                           5,6,  5, 9,  9,10,  6,10,       // Indre kube
                          5,21,  6,22,  9,25, 10,26,
                         21,22, 21,25, 25,26, 22,26,
                          1,17,  2,18,  7,23, 11,27,       // Loddrette utsider
                         14,30, 13,29,  8,24,  4,20,
                          4, 5,  1, 5,  2, 6,  6,7,        // Topp
                         10,11, 10,14,  9,13,  8,9,
                         20,21, 17,21, 18,22, 22,23,       // Bunn
                         26,27, 26,30, 25,29, 24,25};

  Lines<float>* pl = new Lines<float>(po, ix, GMcolor::blue());
  pl->scale({3, 3, 3});
  pl->setLineWidth(2);
  scenario->scene()->insert(pl);
}



//   ENHETSKUBE  -  (plottes i blått)
//**************************************************


void ex_enhetskube(Scenario* scenario, std::vector<Point<float,3>>& po, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::vector<int> ix = { 0,1, 0,2, 3,1, 3,2,      // nede
                          4,5, 4,6, 7,5, 7,6,      // oppe
                          0,4, 1,5, 2,6, 3,7};     // kantene

  Lines<float>* pl = new Lines<float>(po, ix, GMcolor::blue());
  pl->scale(8);
  pl->setLineWidth(1);
  pl->translate(tr_v);
  scenario->scene()->insert(pl);
}



//   KUBE - TRIANGLE utvidelse (plottes som blåe linjer)
//*****************************************************************


void ex_kubeTriang(Scenario* scenario, std::vector<Point<float,3>>& po, bool cross=false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  std::vector<int> ix = {0,1, 0,2, 3,1, 3,2,      // nede
                         4,5, 4,6, 7,5, 7,6,      // oppe
                         0,4, 1,5, 2,6, 3,7};     // kantene;
  if(cross)
    ix.insert(ix.end(),{0,8,  1,8,  2,8,  3,8,    // kryss xy nede
                        4,9,  5,9,  6,9,  7,9,    // kryss xy oppe
                        0,8,  1,8,  2,8,  3,8,    // kryss xy nede
                        0,10, 4,10, 2,10, 6,10,   // kryss xz bakre
                        1,11, 5,11, 3,11, 7,11,   // kryss xz fremre
                        0,12, 1,12, 4,12, 5,12,   // kryss yz bakre
                        2,13, 3,13, 6,13, 7,13}); // kryss yz fremre
  else
    ix.insert(ix.end(),{0,6, 0,5, 1,2, 4,7, 3,6, 3,5}); // Skråstrekene

  Lines<float>* pl = new Lines<float>(po, ix, GMcolor::blue());
  pl->scale({8, 8, 8});
  pl->setLineWidth(1);
  scenario->scene()->insert(pl);
}



/*************************************************************************
 * Eksempel - En helt enkel direkte implementasjon av                    *
 * en 2.grads B-spline kurve samt kontrollpunkter og kontrollpolygon.    *
 *************************************************************************/

template<typename T>
void ex_enkel2DBsplKurve(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

  GMlib::DVector<GMlib::Vector<T,3>> c1(8);
  c1[0]= {0,0,0}; c1[1]= {1,1,0};  c1[2]= {2,0,0}; c1[3]= {3,2,0};
  c1[4]= {4,1,0}; c1[5]= {5,1,0};  c1[6]= {6,2,0}; c1[7]= {7,0,0};

  auto cusi = new Simple2DBsplCurve<T>(c1);
  cusi->toggleDefaultVisualizer();
  cusi->sample(200,1);
  cusi->translate(tr_v);
  scenario->scene()->insert(cusi);

  for(int i=0; i<c1.getDim(); i++) {
      auto* sptst = new GMlib::PSphere<T>(T(0.05));
      sptst->toggleDefaultVisualizer();
      sptst->sample(8,8,1,1);
      sptst->translate(c1[i]);
      cusi->insert(sptst);
  }

  auto pl = new Lines<T>(c1, GMlib::GMcolor::blue());
  pl->setLineWidth(1);
  pl->translate(tr_v);
  scenario->scene()->insert(pl);
}



/*************************************************************************
 * Eksempel - En helt enkel direkte implementasjon av                    *
 * en 2.grads B-spline kurve samt kontrollpunkter og kontrollpolygon.    *
 * Her testes minst kvadraters metode, (og DVector funksjonalitet).      *
 *************************************************************************/

template<typename T>
void ex_enkel2DBsplKurveMK(Scenario* scenario, int n, GMlib::Vector<T,3> tr_v = {0, 0, 0}) {

  GMlib::PCurve<T,3>* cir = new PCircle<T>(5);
  cir->toggleDefaultVisualizer();
  cir->setColor(GMlib::GMcolor::green());
  cir->sample(100,1);
  scenario->scene()->insert(cir);

  Vector<double,3>* qp = new Vector<double,3>[60];

  GMlib::DVector<Vector<double,3> > pt(qp,40,20);
  for(int i=0; i<40; i++)
    pt[i] = cir->getPosition(cir->getParStart()+ i*cir->getParDelta()/39);

  auto cus = new Simple2DBsplCurve<double>(pt, n);
  cus->toggleDefaultVisualizer();
  cus->setColor(GMlib::GMcolor::blue());
  cus->sample(200,1);
  scenario->scene()->insert(cus);
}





/*************************************************************************
 * Eksempeler -                                                          *
 *   2.grads B-spline, viser åpen, åpen og klemt, og lukket kurve        *
 *************************************************************************/

template<typename T>
void ex_BsplKurveOKL(Scenario* scenario, GMlib::Vector<T,3> tr_v = {0, 0, 0}) {

  std::vector<GMlib::Vector<T,3>> cp = {{0,0,0},{0,1.5,0},{1,0.5,0},{2,0.5,0},{3,1.5,0},{3,0,0}};
  std::vector<T> t1 = {0,1,2,3,4,5,6,7,8};

  auto cu = new GMlib::PBSplineCurve<T>(cp, 2, false);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::red());
  cu->sample(200,0);
  cu->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  cu->setLineWidth(2);
  scenario->scene()->insert(cu);

  cu = new GMlib::PBSplineCurve<T>(cp, 2, true);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::blue());
  cu->sample(200,0);
  cu->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  cu->translate(1.1*cp[5]);
  cu->setLineWidth(2);
  scenario->scene()->insert(cu);

  cu = new GMlib::PBSplineCurve<T>(cp, t1);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::indigo());
  cu->sample(200,0);
  cu->showSelectors(0.2,true,GMlib::GMmaterial::bronze());
  cu->translate(-1.1*cp[5]);
  cu->setLineWidth(2);
  scenario->scene()->insert(cu);
}





/*************************************************************************
 * Eksempel - En flate med 8 kurver i flaten som danner et nett          *
 *************************************************************************/

template<typename T>
void ex_surf_m_curves(Scenario* scenario, GMlib::Vector<T,3> tr_v = {0, 0, 0}) {

  DMatrix<Vector<T,3>> m1(4,4);
  m1[0][0] = {0,-1,0}; m1[0][1] = {3,1,0}; m1[0][2] = {3,3,0}; m1[0][3] = {0,5,0};
  m1[1][0] = {0,1,1}; m1[1][1] = {1,T(1.6),1}; m1[1][2] = {1,T(2.4),1}; m1[1][3] = {0,3,1};
  m1[2][0] = {0,1,2}; m1[2][1] = {1,T(1.6),2}; m1[2][2] = {1,T(2.4),2}; m1[2][3] = {0,3,2};
  m1[3][0] = {0,0,3}; m1[3][1] = {2,1,3}; m1[3][2] = {2,3,3}; m1[3][3] = {0,4,3};
  m1.transpose();
  auto* s1 = new GMlib::PBezierSurf<T>(m1);
  s1->toggleDefaultVisualizer();
  s1->setMaterial(GMlib::GMmaterial::brass());
  s1->sample(40,40,1,1);
  scenario->scene()->insert(s1);

  std::vector<GMlib::Point<T,2>> p1(8);
  std::vector<GMlib::Point<T,2>> p2(8);
  p1[0] = {0, 0};        p2[0] = {0, 1};
  p1[1] = {1, 0};        p2[1] = {1, 1};
  p1[2] = {0, 0};        p2[2] = {1, 0};
  p1[3] = {0, 1};        p2[3] = {1, 1};
  p1[4] = {T(0.333), 0}; p2[4] = {T(0.333), 1};
  p1[5] = {T(0.667), 0}; p2[5] = {T(0.667), 1};
  p1[6] = {0, T(0.333)}; p2[6] = {1, T(0.333)};
  p1[7] = {0, T(0.667)}; p2[7] = {1, T(0.667)};

  GMlib::PSurfCurve<T>* cs;
  for(int i=0; i<8; i++) {
    cs = new GMlib::PSurfCurve<T>(s1, p1[i], p2[i]);
    cs->toggleDefaultVisualizer();
    cs->setColor(GMlib::GMcolor::blue());
    cs->setLineWidth(4);
    cs->sample(40,1);
    scenario->scene()->insert(cs);
  }
}





/*************************************************************************
 * Eksempeler brukt i boka. Torus (perle), del av torus (messing),       *
 * approksimert (hermiteinterpolering) del av torus (bronsje) med        *
 * deriverte i hjørnene (rød). Sylinder (messing) og apesadel (emarald)  *
 *************************************************************************/


void callSurfEx_1(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

    auto* s1 = new GMlib::PTorus<float>();
    s1->toggleDefaultVisualizer();
    s1->setMaterial(GMlib::GMmaterial::pearl());
    s1->sample(100,100,1,1);
    s1->translate(tr_v);
    scenario->scene()->insert(s1);

    auto* s20 = new GMlib::PSubSurf<float>(s1,0,0.5f,0,1.2f);
    s20->toggleDefaultVisualizer();
    s20->setMaterial(GMlib::GMmaterial::brass());
    auto der_visualizer2 = new GMlib::PSurfDerivativesVisualizer<float,3>;
    der_visualizer2->setDerivatives(0,1);
    s20->insertVisualizer(der_visualizer2);
    s20->sample(5,5,2,2);
    s20->translate(tr_v + GMlib::Vector<float,3>(4,0,0));
    scenario->scene()->insert(s20);

    DMatrix<Vector<float,3>> c1 = s1->evaluate(0.4f,0.4f,1,1);
    DMatrix<Vector<float,3>> c2 = s1->evaluate(0.4f,1.6f,1,1);
    DMatrix<Vector<float,3>> c3 = s1->evaluate(0.9f,0.4f,1,1);
    DMatrix<Vector<float,3>> c4 = s1->evaluate(0.9f,1.6f,1,1);
    c1[0][1] *= 1.2; c1[1][0] *= 0.5; c1[1][1] *= (0.5*1.2);
    c2[0][1] *= 1.2; c2[1][0] *= 0.5; c2[1][1] *= (0.5*1.2);
    c3[0][1] *= 1.2; c3[1][0] *= 0.5; c3[1][1] *= (0.5*1.2);
    c4[0][1] *= 1.2; c4[1][0] *= 0.5; c4[1][1] *= (0.5*1.2);
    std::vector<GMlib::Vector<float,3>> p(16);
    p[0]  = c1[0][0]; p[1]  = c1[0][0]+c1[0][1]; p[2]  = c1[0][0]+c1[1][0]; p[3]  = c1[0][0]+c1[1][1];
    p[4]  = c2[0][0]; p[5]  = c2[0][0]+c2[0][1]; p[6]  = c2[0][0]+c2[1][0]; p[7]  = c2[0][0]+c2[1][1];
    p[8]  = c3[0][0]; p[9]  = c3[0][0]+c3[0][1]; p[10] = c3[0][0]+c3[1][0]; p[11] = c3[0][0]+c3[1][1];
    p[12] = c4[0][0]; p[13] = c4[0][0]+c4[0][1]; p[14] = c4[0][0]+c4[1][0]; p[15] = c4[0][0]+c4[1][1];
    std::vector<int> ix(2*12);
    ix = { 0,1, 0,2,  0,3,   4,5,   4,6,   4,7,
          8,9, 8,10, 8,11, 12,13, 12,14, 12,15};

    auto* s3 = new GMlib::PHermiteSurf<float>(c1,c2,c3,c4);
    s3->toggleDefaultVisualizer();
    s3->setMaterial(GMlib::GMmaterial::polishedBronze());
    s3->sample(50,50,1,1);
    s3->translate(tr_v + GMlib::Vector<float,3>(2,0,0));
    scenario->scene()->insert(s3);

    for(int i=0; i<4; i++){
        Lines<float>* pl = new Lines<float>(p, ix, GMcolor::red());
        pl->setLineWidth(2);
        s3->insert(pl);
    }

    auto* s2 = new GMlib::PCylinder<float>(1,1,5);
    s2->toggleDefaultVisualizer();
    s2->setMaterial(GMlib::GMmaterial::brass());
    s2->sample(400,400,1,1);
    s2->translate(tr_v + GMlib::Vector<float,3>(0,5,0));
    scenario->scene()->insert(s2);

    auto* s4 = new GMlib::PMonkeySaddle<float>();
//    s4->toggleDefaultVisualizer();
    auto p_line_viz = new GMlib::PSurfParamLinesVisualizer<float,3>; // to see the curvatures on the surface
     p_line_viz->setNumberLines(10, 10);
    s4->insertVisualizer(p_line_viz);
    s4->setMaterial(GMlib::GMmaterial::emerald());
    s4->sample(50,50,1,1);
    s4->translate(tr_v + GMlib::Vector<float,3>(5,5,0));
//    s4->scale(2);
    scenario->scene()->insert(s4);
}



/*************************************************************************
 * Eksempeler fra side 194 og 216 i boka. Det første bruker Coons patch  *
 * (blening = false) og det andre bruker blending (blening = true).      *
 * Den orginale torusen vises også i brosje og skjtekurvene i svart.     *
 *************************************************************************/


void setSurf(Scenario* scenario, PSurf<float,3>* s, CurveObj& c1, CurveObj& c2, CurveObj& c3, CurveObj& c4);
void setSurf2(Scenario* scenario, PSurf<float,3>* s, CurveObj& c1, CurveObj& c2, CurveObj& c3, CurveObj& c4);
void setCurve(Scenario* scenario, GMlib::PCurve<float,3>* pc, GMlib::Color co = GMlib::GMcolor::black());


void callCurveEx_2(Scenario* scenario, bool blending=false, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

    auto* s1 = new GMlib::PTorus<float>();
    s1->toggleDefaultVisualizer();
    s1->sample(200,50,1,1);
    scenario->scene()->insert(s1);

    std::vector<GMlib::Point<float,2>> pt(17);
    pt[0] = {float(M_PI_3), 0};           pt[1] = {float(M_PI), 0};                   pt[2] = {5*float(M_PI_3), 0};
    pt[3] = {0, float(M_PI_2)};           pt[4] = {2*float(M_PI_3), float(M_PI_2)};   pt[5] = {4*float(M_PI_3), float(M_PI_2)};   pt[6] = {float(M_2PI), float(M_PI_2)};
    pt[7] = {float(M_PI_3), float(M_PI)}; pt[8] = {float(M_PI), float(M_PI)};         pt[9] = {5*float(M_PI_3), float(M_PI)};
    pt[10]= {0, 3*float(M_PI_2)};         pt[11]= {2*float(M_PI_3), 3*float(M_PI_2)}; pt[12]= {4*float(M_PI_3), 3*float(M_PI_2)}; pt[13]= {float(M_2PI), 3*float(M_PI_2)};
    pt[14]= {float(M_PI_3), float(M_2PI)};pt[15]= {float(M_PI), float(M_2PI)};        pt[16]= {5*float(M_PI_3), float(M_2PI)};
    std::vector<GMlib::Point<float,2>> v1(12);
    v1[0] = pt[4]-pt[0];    v1[1] = pt[7]-pt[3];
    v1[2] = pt[5]-pt[1];    v1[3] = pt[8]-pt[4];    v1[4] = pt[11]-pt[7];    v1[5] = pt[14]-pt[10];
    v1[6] = pt[6]-pt[2];    v1[7] = pt[9]-pt[5];    v1[8] = pt[12]-pt[8];    v1[9] = pt[15]-pt[11];
    v1[10]= pt[13]-pt[9];   v1[11]= pt[16]-pt[12];
    std::vector<GMlib::Point<float,2>> v2(12);
    v2[0] = pt[5]-pt[2];    v2[1] = pt[9]-pt[6];
    v2[2] = pt[4]-pt[1];    v2[3] = pt[8]-pt[5];    v2[4] = pt[12]-pt[9];    v2[5] = pt[16]-pt[13];
    v2[6] = pt[3]-pt[0];    v2[7] = pt[7]-pt[4];    v2[8] = pt[11]-pt[8];    v2[9] = pt[15]-pt[12];
    v2[10]= pt[10]-pt[7];   v2[11]= pt[14]-pt[11];

    auto* s2 = new PSurfCurve<float>( s1, pt[0], pt[3]);
    CurveObj co2(s2, pt[0], pt[3], v1[0], v1[1]); setCurve(scenario, s2); // 1-dir
    auto* s4= new PSurfCurve<float>( s1, pt[4], pt[7]);
    CurveObj co4(s4, pt[4], pt[7], v1[3], v1[4]); setCurve(scenario, s4); // 1-dir
    auto* s6 = new PSurfCurve<float>( s1, pt[1], pt[4]);
    CurveObj co6(s6, pt[1], pt[4], v1[2], v1[3]); setCurve(scenario, s6); // 1-dir
    auto* s8 = new PSurfCurve<float>( s1, pt[5], pt[8]);
    CurveObj co8(s8, pt[5], pt[8], v1[7], v1[8]); setCurve(scenario, s8); // 1-dir
    auto* s11 = new PSurfCurve<float>( s1, pt[12], pt[15]);
    CurveObj co11(s11, pt[12], pt[15], v1[11], v1[2]); setCurve(scenario, s11); // 1-dir
    auto* s13 = new PSurfCurve<float>( s1, pt[8], pt[11]);
    CurveObj co13(s13, pt[8], pt[11], v1[8], v1[9]); setCurve(scenario, s13); // 1-dir
    auto* s15 = new PSurfCurve<float>( s1, pt[11], pt[14]);
    CurveObj co15(s15, pt[11], pt[14], v1[9], v1[0]); setCurve(scenario, s15); // 1-dir
    auto* s17 = new PSurfCurve<float>( s1, pt[7], pt[10]);
    CurveObj co17(s17, pt[7], pt[10], v1[4], v1[5]); setCurve(scenario, s17); // 1-dir
    auto* s18 = new PSurfCurve<float>( s1, pt[2], pt[5]);
    CurveObj co18(s18, pt[2], pt[5], v1[6], v1[7]); setCurve(scenario, s18); // 1-dir
    auto* s20 = new PSurfCurve<float>( s1, pt[6], pt[9]);
    CurveObj co20(s20, pt[6], pt[9], v1[1], v1[10]); setCurve(scenario, s20); // 1-dir
    auto* s23 = new PSurfCurve<float>( s1, pt[13], pt[16]);
    CurveObj co23(s23, pt[13], pt[16], v1[5], v1[6]); setCurve(scenario, s23); // 1-dir
    auto* s25 = new PSurfCurve<float>( s1, pt[9], pt[12]);
    CurveObj co25(s25, pt[9], pt[12], v1[10], v1[11]); setCurve(scenario, s25); // 1-dir
    auto* s3 = new PSurfCurve<float>( s1, pt[0], pt[4]);
    CurveObj co3(s3, pt[0], pt[4], v2[6], v2[7]); setCurve(scenario, s3);
    auto* s5 = new PSurfCurve<float>( s1, pt[3], pt[7]);
    CurveObj co5(s5, pt[3], pt[7], v2[1], v2[10]); setCurve(scenario, s5);
    auto* s7 = new PSurfCurve<float>( s1, pt[1], pt[5]);
    CurveObj co7(s7, pt[1], pt[5], v2[2], v2[3]); setCurve(scenario, s7);
    auto* s9 = new PSurfCurve<float>( s1, pt[4], pt[8]);
    CurveObj co9(s9, pt[4], pt[8], v2[7], v2[8]); setCurve(scenario, s9);
    auto* s10 = new PSurfCurve<float>( s1, pt[8], pt[12]);
    CurveObj co10(s10, pt[8], pt[12], v2[8], v2[9]); setCurve(scenario, s10);
    auto* s12 = new PSurfCurve<float>( s1, pt[11], pt[15]);
    CurveObj co12(s12, pt[11], pt[15], v2[11], v2[2]); setCurve(scenario, s12);
    auto* s14 = new PSurfCurve<float>( s1, pt[7], pt[11]);
    CurveObj co14(s14, pt[7], pt[11], v2[10], v2[11]); setCurve(scenario, s14);
    auto* s16 = new PSurfCurve<float>( s1, pt[10], pt[14]);
    CurveObj co16(s16, pt[10], pt[14], v2[5], v2[6]); setCurve(scenario, s16);
    auto* s19 = new PSurfCurve<float>( s1, pt[2], pt[6]);
    CurveObj co19(s19, pt[2], pt[6], v2[0], v2[1]); setCurve(scenario, s19);
    auto* s21 = new PSurfCurve<float>( s1, pt[5], pt[9]);
    CurveObj co21(s21, pt[5], pt[9], v2[3], v2[4]); setCurve(scenario, s21);
    auto* s22 = new PSurfCurve<float>( s1, pt[9], pt[13]);
    CurveObj co22(s22, pt[9], pt[13], v2[4], v2[5]); setCurve(scenario, s22);
    auto* s24 = new PSurfCurve<float>( s1, pt[12], pt[16]);
    CurveObj co24(s24, pt[12], pt[16], v2[9], v2[0]); setCurve(scenario, s24);

    // Use setSurf (Coons patch) or setSurf2 (HermiteCurveSurf)
    //----------------------------------------------------------
    if(blending){
        setSurf2(scenario, s1, co2, co4, co3, co5);
        setSurf2(scenario, s1, co4, co13, co9, co14);
        setSurf2(scenario, s1, co6, co8, co7, co9);
        setSurf2(scenario, s1, co8, co25, co21, co10);
        setSurf2(scenario, s1, co18, co20, co19, co21);
        setSurf2(scenario, s1, co17, co15, co14, co16);
        setSurf2(scenario, s1, co13, co11, co10, co12);
        setSurf2(scenario, s1, co25, co23, co22, co24);
        setSurf2(scenario, s1, co20, co17, co5, co22);
        setSurf2(scenario, s1, co15, co6, co12, co3);
        setSurf2(scenario, s1, co11, co18, co24, co7);
        setSurf2(scenario, s1, co23, co2, co16, co19);
    }
    else {
        setSurf(scenario, s1, co2, co4, co3, co5);
        setSurf(scenario, s1, co4, co13, co9, co14);
        setSurf(scenario, s1, co6, co8, co7, co9);
        setSurf(scenario, s1, co8, co25, co21, co10);
        setSurf(scenario, s1, co18, co20, co19, co21);
        setSurf(scenario, s1, co17, co15, co14, co16);
        setSurf(scenario, s1, co13, co11, co10, co12);
        setSurf(scenario, s1, co25, co23, co22, co24);
        setSurf(scenario, s1, co20, co17, co5, co22);
        setSurf(scenario, s1, co15, co6, co12, co3);
        setSurf(scenario, s1, co11, co18, co24, co7);
        setSurf(scenario, s1, co23, co2, co16, co19);
    }

    s1->translate(GMlib::Vector<float,3>(0,0,3.0f));
}






GMlib::DMatrix<GMlib::Vector<float,3>>
convMat(const GMlib::DMatrix<GMlib::Vector<float,3>>& m,
        const GMlib::Vector<float,2>& u, const GMlib::Vector<float,2>& v) {

    GMlib::DMatrix<GMlib::Vector<float,3>> mm(2,2);
    GMlib::Matrix<float,3,2> m1;
    mm[0][0] = m(0)(0);
    m1.setCol(m(1)(0),0);  m1.setCol(m(0)(1),1);
    mm[1][0] = m1*u;  mm[0][1] = m1*v;

    m1.setCol(m(2)(0),0);  m1.setCol(m(1)(1),1);
    GMlib::Vector<float,3> Sua = m1*u;
    m1.setCol(m(1)(1),0);  m1.setCol(m(0)(2),1);
    GMlib::Vector<float,3> Sva = m1*u;
    m1.setCol(Sua,0);  m1.setCol(Sva,1);
    mm[1][1] = m1*v;

    return mm;
}




void setCurve(Scenario* scenario, GMlib::PCurve<float,3>* pc, GMlib::Color co) {

    pc->toggleDefaultVisualizer();
    pc->setColor(co);//GMlib::GMcolor::black());
    pc->sample(50,0);
    pc->setLineWidth(4);
    scenario->scene()->insert(pc);
}




void setSurf(Scenario* scenario, PSurf<float,3>* s, CurveObj& c1, CurveObj& c2, CurveObj& c3, CurveObj& c4) {

    auto* sd1 = new PSurfCurve<float>( s, c1.p[0], c1.p[1], c1.v[0], c1.v[1]);
    sd1->toggleDefaultVisualizer();
    sd1->setColor(GMlib::GMcolor::black());
    //  sd1->sample(50,0);sd1->setLineWidth(3); scenario->scene()->insert(sd1);

    auto* sd2 = new PSurfCurve<float>( s, c2.p[0], c2.p[1], c2.v[0], c2.v[1]);
    sd2->toggleDefaultVisualizer();
    sd2->setColor(GMlib::GMcolor::black());
    //  sd2->sample(50,0);sd2->setLineWidth(3); scenario->scene()->insert(sd2);

    auto* hc1 = new PHermiteCurveSurf<float>(c1.c,c2.c,sd1,sd2);
    hc1->toggleDefaultVisualizer();
    hc1->setMaterial(GMlib::GMmaterial::brass());
    hc1->sample(50,50,1,1);
    //  scenario->scene()->insert(hc1);

    sd1 = new PSurfCurve<float>( s, c3.p[0], c3.p[1], c3.v[0], c3.v[1]);
    sd1->toggleDefaultVisualizer();
    sd1->setColor(GMlib::GMcolor::black());
    //  sd1->sample(50,0);sd1->setLineWidth(3); scenario->scene()->insert(sd1);

    sd2 = new PSurfCurve<float>( s, c4.p[0], c4.p[1], c4.v[0], c4.v[1]);
    sd2->toggleDefaultVisualizer();
    sd2->setColor(GMlib::GMcolor::black());
    //  sd2->sample(50,0);sd2->setLineWidth(3); scenario->scene()->insert(sd2);

    auto* hc2 = new PHermiteCurveSurf<float>(c3.c,c4.c,sd1,sd2,true);
    hc2->toggleDefaultVisualizer();
    hc2->setMaterial(GMlib::GMmaterial::silver());
    hc2->sample(10,10,1,1);
    //  scenario->scene()->insert(hc2);

    Point<int,2> pdd(2,2);
    DMatrix<Vector<float,3>> m1=s->evaluate(c1.p[0],pdd);
    DMatrix<Vector<float,3>> m2=s->evaluate(c1.p[1],pdd);
    DMatrix<Vector<float,3>> m3=s->evaluate(c2.p[0],pdd);
    DMatrix<Vector<float,3>> m4=s->evaluate(c2.p[1],pdd);

    m1 = convMat(m1, c1.v[0], c3.v[0]);
    m2 = convMat(m2, c2.v[0], c3.v[1]);
    m3 = convMat(m3, c1.v[1], c4.v[0]);
    m4 = convMat(m4, c2.v[1], c4.v[1]);

    auto* hc3 = new PHermiteSurf<float>(m1,m2,m3,m4);//(m3,m1,m4,m2);
    hc3->toggleDefaultVisualizer();
    hc3->setMaterial(GMlib::GMmaterial::polishedCopper());
    hc3->sample(10,10,1,1);
    //  scenario->scene()->insert(hc3);

    auto* hc4 = new PCoonsPatch<float>(hc1, hc2, hc3);
    hc4->toggleDefaultVisualizer();
    hc4->setMaterial(GMlib::GMmaterial::polishedRed());
    hc4->sample(100,100,1,1);
    scenario->scene()->insert(hc4);


    //  Vector<float,2> d_U = c3.p[1] - c3.p[0];
    //  Vector<float,2> d_V = c1.p[1] - c1.p[0];

    //  std::cout << "dU----=" << d_U << std::endl;
    //  std::cout << "dv----=" << d_V << std::endl;

    //  DMatrix<float> dnt(7,7);
    //  for(int i=0; i<7; i++) {
    //    double u = i/double(6);
    //    for(int j=0; j<7;j++){
    //      double v = j/double(6);
    //      Vector<float,2> uv = c1.p[0] + u*d_U + v*d_V;
    //      Point<float,3> pt1 = (*s)(uv[0],uv[1]);
    //      Point<float,3> pt2 = (*hc4)(float(u),float(v));
    //      dnt[i][j] = (pt1-pt2).getLength();
    //      if(i==3 && j==3){
    //        auto* sq = new PSphere<float>(0.3f);
    //        sq->toggleDefaultVisualizer();
    //        sq->setMaterial(GMlib::GMmaterial::blackRubber());
    //        sq->translate((*s)(uv[0],uv[1]));
    //        sq->sample(10,10,1,1);
    //        scenario->scene()->insert(sq);

    //        auto* sq2 = new PSphere<float>(0.3f);
    //        sq2->toggleDefaultVisualizer();
    //        sq2->setMaterial(GMlib::GMmaterial::pearl());
    //        sq2->translate((*hc4)(float(u),float(v)) + Vector<float,3>(0,0,0.2f));
    //        sq2->sample(10,10,1,1);
    //        scenario->scene()->insert(sq2);
    //      }
    //    }
    //  }
    //  std::cout << dnt << std::endl;
}






void setSurf2(Scenario* scenario, PSurf<float,3>* s, CurveObj& c1, CurveObj& c2, CurveObj& c3, CurveObj& c4) {

    auto* sd1 = new PSurfCurve<float>( s, c1.p[0], c1.p[1], c1.v[0], c1.v[1]);
    sd1->toggleDefaultVisualizer();
    sd1->setColor(GMlib::GMcolor::black());
    //  sd1->sample(50,0);sd1->setLineWidth(3); scenario->scene()->insert(sd1);

    auto* sd2 = new PSurfCurve<float>( s, c2.p[0], c2.p[1], c2.v[0], c2.v[1]);
    sd2->toggleDefaultVisualizer();
    sd2->setColor(GMlib::GMcolor::black());
    //  sd2->sample(50,0);sd2->setLineWidth(3); scenario->scene()->insert(sd2);

    auto* hc1 = new PHermiteCurveSurf<float>(c1.c,c2.c,sd1,sd2);
    hc1->toggleDefaultVisualizer();
    hc1->setMaterial(GMlib::GMmaterial::brass());
    hc1->sample(10,10,1,1);
    //  scenario->scene()->insert(hc1);

    sd1 = new PSurfCurve<float>( s, c3.p[0], c3.p[1], c3.v[0], c3.v[1]);
    sd1->toggleDefaultVisualizer();
    sd1->setColor(GMlib::GMcolor::black());
    //  sd1->sample(50,0);sd1->setLineWidth(3); scenario->scene()->insert(sd1);

    sd2 = new PSurfCurve<float>( s, c4.p[0], c4.p[1], c4.v[0], c4.v[1]);
    sd2->toggleDefaultVisualizer();
    sd2->setColor(GMlib::GMcolor::black());
    //  sd2->sample(50,0);sd2->setLineWidth(3); scenario->scene()->insert(sd2);

    auto* hc2 = new PHermiteCurveSurf<float>(c3.c,c4.c,sd1,sd2,true);
    hc2->toggleDefaultVisualizer();
    hc2->setMaterial(GMlib::GMmaterial::silver());
    hc2->sample(10,10,1,1);
    //  scenario->scene()->insert(hc2);


    auto* hc4 = new Testblend2Dsurf<float>(hc1, hc2);
    hc4->toggleDefaultVisualizer();
    hc4->setMaterial(GMlib::GMmaterial::polishedRed());
    hc4->sample(100,100,1,1);
    scenario->scene()->insert(hc4);

    //   Vector<float,2> d_U = c3.p[1] - c3.p[0];
    //   Vector<float,2> d_V = c1.p[1] - c1.p[0];

    // std::cout << "dU----=" << d_U << std::endl;
    // std::cout << "dv----=" << d_V << std::endl;

    // DMatrix<float> dnt(7,7);
    // for(int i=0; i<7; i++) {
    //   float u = i/float(6);
    //   for(int j=0; j<7;j++){
    //     float v = j/float(6);
    //     Vector<float,2> uv = c1.p[0] + double(u)*d_U + double(v)*d_V;
    //     Point<float,3> pt1 = (*s)(uv[0],uv[1]);
    //     Point<float,3> pt2 = (*hc4)(u,v);
    //     dnt[i][j] = (pt1-pt2).getLength();
    //     if(i==3 && j==3){
    //       auto* sq = new PSphere<float>(0.3f);
    //       sq->toggleDefaultVisualizer();
    //       sq->setMaterial(GMlib::GMmaterial::blackRubber());
    //       sq->translate((*s)(uv[0],uv[1]));
    //       sq->sample(10,10,1,1);
    //       scenario->scene()->insert(sq);

    //       auto* sq2 = new PSphere<float>(0.3f);
    //       sq2->toggleDefaultVisualizer();
    //       sq2->setMaterial(GMlib::GMmaterial::pearl());
    //       sq2->translate((*hc4)(u,v) + Vector<float,3>(0,0,0.2f));
    //       sq2->sample(10,10,1,1);
    //       scenario->scene()->insert(sq2);
    //     }
    //   }
    // }
    // std::cout << dnt << std::endl;
}




/*************************************************************************
 *    Kurveflate, laget som Bezierkurve med kurver som koeffisienter     *
 *************************************************************************/

void callSurfEx_2(Scenario* scenario, GMlib::Vector<float,3> tr_v = {0, 0, 0}) {

    GMlib::Array<GMlib::PCurve<float,3>*> cu;
    GMlib::DVector< GMlib::Vector<float,3> > c1(3);
    c1[0]= GMlib::Vector<float,3>(0,0,0);
    c1[1]= GMlib::Vector<float,3>(1,1,0);
    c1[2]= GMlib::Vector<float,3>(2,0,0);
    cu +=  new  GMlib::PBezierCurve<float>(c1);

    c1[0]= GMlib::Vector<float,3>(0,0.5f,1);
    c1[1]= GMlib::Vector<float,3>(1,1,1);
    c1[2]= GMlib::Vector<float,3>(2,0,1);
    cu +=  new  GMlib::PBezierCurve<float>(c1);

    c1[0]= GMlib::Vector<float,3>(0,0,2);
    c1[1]= GMlib::Vector<float,3>(1,1,2);
    c1[2]= GMlib::Vector<float,3>(2,1,2);
    cu +=  new  GMlib::PBezierCurve<float>(c1);

    c1[0]= GMlib::Vector<float,3>(0,0,3);
    c1[1]= GMlib::Vector<float,3>(1,0,3);
    c1[2]= GMlib::Vector<float,3>(2,0.5f,3);
    cu +=  new  GMlib::PBezierCurve<float>(c1);


    auto* s1 = new GMlib::PBezierCurveSurf<float>(cu);
    s1->toggleDefaultVisualizer();
    s1->setMaterial(GMlib::GMmaterial::polishedCopper());
    s1->sample(20,20,1,1);
    scenario->scene()->insert(s1);

    cu[0]->toggleDefaultVisualizer();
    cu[0]->setColor(GMlib::GMcolor::green());
    cu[0]->sample(20,0);
    cu[0]->setLineWidth(3);
    scenario->scene()->insert(cu[0]);
    cu[1]->toggleDefaultVisualizer();
    cu[1]->setColor(GMlib::GMcolor::green());
    cu[1]->sample(20,0);
    cu[1]->setLineWidth(3);
    scenario->scene()->insert(cu[1]);
    cu[2]->toggleDefaultVisualizer();
    cu[2]->setColor(GMlib::GMcolor::green());
    cu[2]->sample(20,0);
    cu[2]->setLineWidth(3);
    scenario->scene()->insert(cu[2]);
    cu[3]->toggleDefaultVisualizer();
    cu[3]->setColor(GMlib::GMcolor::green());
    cu[3]->sample(20,0);
    cu[3]->setLineWidth(3);
    scenario->scene()->insert(cu[3]);
}

/*************************************************************************
 *                    Catmull-Rom subdivisjonskurve                      *
 *************************************************************************/

template<typename T>
void ex_CatmullRomKurve(Scenario* scenario, int m, bool close = false, GMlib::Vector<T,3> tr_v = {0, 0, 0}) {

  GMlib::DVector< GMlib::Point<T,3> > cp(8);
  cp[0] = {0,-1.1,0}; cp[1] = {0, 0,  0};
  cp[2] = {1, 1,  0}; cp[3] = {2, 1,  0};
  cp[4] = {3, 0,  0}; cp[5] = {4, 1,  0};
  cp[6] = {5, 0,  0}; cp[7] = {4,-1.1,0};

  auto sub_div = new GMlib::CatmullRomCurve<T>(cp, close);
  sub_div->toggleDefaultVisualizer();
  sub_div->setColor(GMlib::GMcolor::blue());
  sub_div->sample(m,0);
  sub_div->showSelectors(0.2,true,GMlib::GMmaterial::bronze(),GMlib::GMcolor::black());
  sub_div->setLineWidth(2);
  sub_div->translate(tr_v);
  scenario->scene()->insert(sub_div);
}


/*************************************************************************
 *                  Lane-Riesenfeldt subdivisjonskurve                   *
 *************************************************************************/

template<typename T>
void ex_LaneRiesenfeldtKurve(Scenario* scenario, int m, int degree, bool close = true, bool show_sel = false, GMlib::Vector<T,3> tr_v = {0, 0, 0}) {

  GMlib::DVector< GMlib::Point<T,3> > cp(8);
  cp[0] = {0,-1.1,0}; cp[1] = {0, 0,  0}; cp[2] = {1, 1,  0}; cp[3] = {2, 1,  0};
  cp[4] = {3, 0,  0}; cp[5] = {4, 1,  0}; cp[6] = {5, 0,  0}; cp[7] = {4,-1.1,0};

  auto sub_div = new GMlib::LaneRiesenfeldtCurve<T>(cp, degree, close);
  sub_div->toggleDefaultVisualizer();
  sub_div->toggleDerivativesVisualizer();
  sub_div->setColor(GMlib::GMcolor::blue());
  sub_div->sample(m,1);
  if(show_sel)
    sub_div->showSelectors(0.2,true,GMlib::GMmaterial::bronze(),GMlib::GMcolor::red());
  sub_div->setLineWidth(2);
  sub_div->translate(tr_v);
  scenario->scene()->insert(sub_div);
}

/***********************************************************************
 *                   Catmull-Clark subdivisjonskurve                   *
 ***********************************************************************/

template<typename T>
void ex_CatmullClarkKurve(Scenario* scenario, int m, bool close = true, bool show_sel = false, GMlib::Vector<T,3> tr_v = {0, 0, 0}) {

  GMlib::DVector< GMlib::Point<T,3> > cp(8);
  cp[0] = {0,-1.1,0}; cp[1] = {0, 0,  0}; cp[2] = {1, 1,  0}; cp[3] = {2, 1,  0};
  cp[4] = {3, 0,  0}; cp[5] = {4, 1,  0}; cp[6] = {5, 0,  0}; cp[7] = {4,-1.1,0};

  auto sub_div = new GMlib::CatmullClarkCurve<T>(cp, close);
  sub_div->toggleDefaultVisualizer();
  sub_div->toggleDerivativesVisualizer();
  sub_div->setColor(GMlib::GMcolor::blue());
  sub_div->sample(m,1);
  if(show_sel)
    sub_div->showSelectors(0.2,true,GMlib::GMmaterial::bronze(),GMlib::GMcolor::red());
  sub_div->setLineWidth(2);
  sub_div->translate(tr_v);
  scenario->scene()->insert(sub_div);
}



/***********************************************************************
 *                   Catmull-Clark subdivisjonskurve                   *
 ***********************************************************************/

template<typename T>
void ex_ChaikinCurve(Scenario* scenario, int m, bool close = true, bool show_sel = false, GMlib::Vector<T,3> tr_v = {0, 0, 0}) {

  GMlib::DVector< GMlib::Point<T,3> > cp(8);
  cp[0] = {0,-1.1,0}; cp[1] = {0, 0,  0}; cp[2] = {1, 1,  0}; cp[3] = {2, 1,  0};
  cp[4] = {3, 0,  0}; cp[5] = {4, 1,  0}; cp[6] = {5, 0,  0}; cp[7] = {4,-1.1,0};

  auto sub_div = new GMlib::ChaikinCurve<T>(cp, close);
  sub_div->toggleDefaultVisualizer();
  sub_div->toggleDerivativesVisualizer();
  sub_div->setColor(GMlib::GMcolor::blue());
  sub_div->sample(m,1);
  if(show_sel)
    sub_div->showSelectors(0.2,true,GMlib::GMmaterial::bronze(),GMlib::GMcolor::red());
  sub_div->setLineWidth(2);
  sub_div->translate(tr_v);
  scenario->scene()->insert(sub_div);
}

#endif // Ex_SUB_DIV_H
