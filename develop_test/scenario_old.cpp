
#include <iostream>

#include "scenario.h"

#include "FEMobject.h"
#include "testtorus.h"
#include "controller.h"
#include "testtorus.h"


#include "simpleCurve.h"
#include "simpleCurve2.h"
#include "simpleCurve3.h"
#include "simplesubsurf.h"
#include "simpleSurf.h"

// hidmanager
#include "hidmanager/defaulthidmanager.h"

// gmlib
#include <core/utils/gmrandom.h>
#include <core/types/gmpoint.h>
#include <scene/light/gmpointlight.h>
#include <scene/sceneobjects/gmpathtrack.h>
#include <scene/sceneobjects/gmpathtrackarrows.h>

#include <parametrics/curves/gmpcircle.h>
#include <parametrics/curves/gmpbsplinecurve.h>
#include <parametrics/curves/gmperbscurve.h>
#include <parametrics/curves/gmpbasiscurve.h>
#include <parametrics/curves/gmplogspiral.h>
#include <parametrics/curves/gmpbutterfly.h>
#include <parametrics/curves/gmpline.h>
#include <parametrics/curves/gmprosecurve.h>
#include <parametrics/curves/gmpbsplinebasiscurve.h>
#include <parametrics/visualizers/gmpcurvepointsvisualizer.h>
#include <parametrics/visualizers/gmpcurvederivativesvisualizer.h>

#include <parametrics/surfaces/gmpheart.h>
#include <parametrics/surfaces/gmpapple.h>
#include <parametrics/surfaces/gmpapple2.h>
#include <parametrics/surfaces/gmpasteroidalsphere.h>
#include <parametrics/surfaces/gmpbenthorns.h>
#include <parametrics/surfaces/gmpbohemiandome.h>
#include <parametrics/surfaces/gmpbottle8.h>
#include <parametrics/surfaces/gmpkleinsbottle.h>
#include <parametrics/surfaces/gmpbsplinesurf.h>
#include <parametrics/surfaces/gmpblendsplinesurf.h>
#include <parametrics/surfaces/gmptrianguloidtrefoil.h>
#include <parametrics/visualizers/gmpsurfnormalsvisualizer.h>
#include <parametrics/visualizers/gmpsurfderivativesvisualizer.h>
#include <parametrics/visualizers/gmpsurfparamlinesvisualizer.h>
#include <parametrics/visualizers/gmpsurfpointsvisualizer.h>
#include <parametrics/visualizers/gmpsurftexvisualizer.h>
#include <parametrics/visualizers/gmpsurfcontoursvisualizer.h>

// qt
#include <QQuickItem>


template <typename T>
inline
std::ostream& operator<<(std::ostream& out, const std::vector<T>& v) {
  out << v.size() << std::endl;
  for(uint i=0; i<v.size(); i++) out << " " << v[i];
  out << std::endl;
  return out;
}



void Scenario::initializeScenario() {

  // Insert a light
  GMlib::Point<GLfloat,3> init_light_pos( 2.0, 4.0, 10 );
  GMlib::PointLight *light = new GMlib::PointLight(  GMlib::GMcolor::white(), GMlib::GMcolor::white(),
                                                     GMlib::GMcolor::white(), init_light_pos );
  light->setAttenuation(0.8f, 0.002f, 0.0008f);
  this->scene()->insertLight( light, false );

  // Insert Sun
  this->scene()->insertSun();

  // Default camera parameters
  int init_viewport_size = 600;
  GMlib::Point<float,3>  init_cam_pos( 0.0f, 0.0f, 0.0f );
  GMlib::Vector<float,3> init_cam_dir( 0.0f, 1.0f, 0.0f );
  GMlib::Vector<float,3> init_cam_up(  1.0f, 0.0f, 0.0f );

  // Projection cam
  auto proj_rcpair = createRCPair("Projection");
  proj_rcpair.camera->set(init_cam_pos,init_cam_dir,init_cam_up);
  proj_rcpair.camera->setCuttingPlanes( 1.0f, 8000.0f );
  proj_rcpair.camera->rotateGlobal( GMlib::Angle(-45), GMlib::Vector<float,3>( 1.0f, 0.0f, 0.0f ) );
  proj_rcpair.camera->translateGlobal( GMlib::Vector<float,3>( 0.0f, -20.0f, 20.0f ) );
  scene()->insertCamera( proj_rcpair.camera.get() );
  proj_rcpair.renderer->reshape( GMlib::Vector<int,2>(init_viewport_size, init_viewport_size) );

//  // Front cam
//  auto front_rcpair = createRCPair("Front");
//  front_rcpair.camera->set( init_cam_pos + GMlib::Vector<float,3>( 0.0f, -50.0f, 0.0f ), init_cam_dir, init_cam_up );
//  front_rcpair.camera->setCuttingPlanes( 1.0f, 8000.0f );
//  scene()->insertCamera( front_rcpair.camera.get() );
//  front_rcpair.renderer->reshape( GMlib::Vector<int,2>(init_viewport_size, init_viewport_size) );

//  // Side cam
//  auto side_rcpair = createRCPair("Side");
//  side_rcpair.camera->set( init_cam_pos + GMlib::Vector<float,3>( -50.0f, 0.0f, 0.0f ), GMlib::Vector<float,3>( 1.0f, 0.0f, 0.0f ), init_cam_up );
//  side_rcpair.camera->setCuttingPlanes( 1.0f, 8000.0f );
//  scene()->insertCamera( side_rcpair.camera.get() );
//  side_rcpair.renderer->reshape( GMlib::Vector<int,2>(init_viewport_size, init_viewport_size) );

//  // Top cam
//  auto top_rcpair = createRCPair("Top");
//  top_rcpair.camera->set( init_cam_pos + GMlib::Vector<float,3>( 0.0f, 0.0f, 50.0f ), -init_cam_up, init_cam_dir );
//  top_rcpair.camera->setCuttingPlanes( 1.0f, 8000.0f );
//  scene()->insertCamera( top_rcpair.camera.get() );
//  top_rcpair.renderer->reshape( GMlib::Vector<int,2>(init_viewport_size, init_viewport_size) );




//  // Lager de objektene som skal inn i scenen
//  ifstream inn1("C:/Users/ala105/prog/gmlib_qmldemo/data/data1.txt");
//  std::ifstream inn4("data/data4.txt");
//  ifstream inn5("C:/Users/ala105/prog/gmlib_qmldemo/data/data5.txt");
//  ifstream inn6("C:/Users/ala105/prog/gmlib_qmldemo/data/data6.txt");
//  ifstream inn7("C:/Users/ala105/prog/gmlib_qmldemo/data/data7.txt");

//	DVector<Point<GLfloat,3> > dummy;
//  PSurf<GLfloat,3>* s1 =  new BSplineSurf<GLfloat,3>(inn1);

//  PPlane<GLfloat,3>* p1 =  new PPlane<GLfloat,3>(inn7,s1);
//  PPlane<GLfloat,3>* p2 =  new PPlane<GLfloat,3>(*p1);
//  PPlane<GLfloat,3>* p3 =  new PPlane<GLfloat,3>(*p1);
//  PPlane<GLfloat,3>* p4 =  new PPlane<GLfloat,3>(*p1);

//  Ball<GLfloat,3>* s2 =  new Ball<GLfloat,3>(inn4,s1);
//  Ball<GLfloat,3>* s3 =  new Ball<GLfloat,3>(inn5,s1);
//  Ball<GLfloat,3>* s4 =  new Ball<GLfloat,3>(inn6,s1);
//  Ball<GLfloat,3>* s5 =  new Ball<GLfloat,3>(*s2);
//  Ball<GLfloat,3>* s6 =  new Ball<GLfloat,3>(*s3);
//  Ball<GLfloat,3>* s7 =  new Ball<GLfloat,3>(*s4);
//  Ball<GLfloat,3>* s8 =  new Ball<GLfloat,3>(*s3);
//  Ball<GLfloat,3>* s9 =  new Ball<GLfloat,3>(Sphere<GLfloat,3>(Point3D<GLfloat>(0,0,0),0.3),s1);
/**/
//  CollisionController<GLfloat,3>* coll = new CollisionController<GLfloat,3>(s1);

//  p2->scale(Vector3D<GLfloat>(9.0/6,1,1));
//  p3->translate(Vector3D<GLfloat>(0,9,0));
//  p2->rotate(Angle(90),Vector3D<GLfloat>(0,0,1));

//  p4->scale(Vector3D<GLfloat>(9.0/6,1,1));
//  p4->rotate(Angle(90),Vector3D<GLfloat>(0,0,1));
//  p4->translate(Vector3D<GLfloat>(6,0,0));

//  Vector<GLfloat,3> v((*s1)(1.05,3.05)+s2->radius()*s1->normal(1.05,3.05));
//  s2->translate(v);

//  v = (*s1)(1.95,2.05)+s3->radius()*s1->normal(1.95,2.05);
//  s3->translate(v);
//  cout << "initpos:" << s3->position() << endl;

//  v = (*s1)(1.95,0.55)+s4->radius()*s1->normal(1.95,0.55);
//  s4->translate(v);
//  cout << "initpos:" << s4->position() << endl;

//  v = (*s1)(2.95,1.95)+s5->radius()*s1->normal(2.95,1.95);
//  s5->translate(v);
//  cout << "initpos:" << s5->position() << endl;

//  v = (*s1)(3.05,2.95)+s6->radius()*s1->normal(3.05,2.95);
//  s6->translate(v);
//  cout << "initpos:" << s6->position() << endl;

//  v = (*s1)(3.45,1.95)+s7->radius()*s1->normal(3.45,1.95);
//  s7->translate(v);
//  cout << "initpos:" << s7->position() << endl;

//  v = (*s1)(4.05,2.95)+s8->radius()*s1->normal(4.05,2.95);
//  s8->translate(v);
//  cout << "initpos:" << s8->position() << endl;

//  v = (*s1)(5.05,1.95)+s9->radius()*s1->normal(5.05,1.95);
//  s9->translate(v);
//  cout << "initpos:" << s9->position() << endl;


//  coll->insert(s2);
//  coll->insert(s3);
//  coll->insert(s4);
//  coll->insert(s5);
//  coll->insert(s6);
//  coll->insert(s7);
//  coll->insert(s8);
//  coll->insert(s9);

//  coll->insert(p1);
//  coll->insert(p2);
//  coll->insert(p3);
//  coll->insert(p4);

//  scene()->insert(s1);

//  s1->insert(p1);
//  s1->insert(p2);
//  s1->insert(p3);
//  s1->insert(p4);

//  s1->insert(s2);
//  s1->insert(s3);
//  s1->insert(s4);
//  s1->insert(s5);
//  s1->insert(s6);
//  s1->insert(s7);
//  s1->insert(s8);
//  s1->insert(s9);





  /***************************************************************************
   *                                                                         *
   * Standar curve examples, testet til Testet-merke                                         *
   *                                                                         *
   ***************************************************************************/

    GMlib::PCurve<double,3>* cir = new  GMlib::PCircle<double>(5);

  //  cir->toggleDefaultVisualizer();

  //  auto d2vis = new GMlib::PCurvePointsVisualizer<double,3>(10);
  //  cir->insertVisualizer(d2vis);

  //  auto d1vis = new GMlib::PCurveDerivativesVisualizer<double,3>();
  //  d1vis->setDerivative(3);
  //  cir->insertVisualizer(d1vis);

  //  cir->sample(20,3);
  //  this->scene()->insert(cir);

  //  //***************************************************************************

//    GMlib::PCurve<float,3>* but = new  GMlib::PBasisCurve<float>(2);
//    but->toggleDefaultVisualizer();
//    but->sample(100,0);
//    this->scene()->insert(but);
//    GMlib::PBasisCurve<float>* but2 = new  GMlib::PBasisCurve<float>(2);
//    but2->toggleDefaultVisualizer();
//    but2->setDisplay(1);
//    but2->setColor(GMlib::GMcolor::blue());
//    but2->sample(100,0);
//    this->scene()->insert(but2);
//    GMlib::PBasisCurve<float>* but3 = new  GMlib::PBasisCurve<float>(2);
//    but3->toggleDefaultVisualizer();
//    but3->setDisplay(2);
//    but3->setColor(GMlib::GMcolor::green());
//    but3->sample(100,0);
//    this->scene()->insert(but3);


//    auto cir2 = new  GMlib::PLogSpiral<float>(1, 0.07f, 0.1f, 0, 4);
//    cir2->toggleDefaultVisualizer();
//    cir2->setColor(GMlib::GMcolor::aqua());
//    cir2->sample(100,0);
//    this->scene()->insert(cir2);

//    auto pbfly = new  GMlib::PButterfly<float>(4);
//    pbfly->toggleDefaultVisualizer();
//    pbfly->setColor(GMlib::GMcolor::brown());
//    pbfly->sample(4000,0);
//    this->scene()->insert(pbfly);


//    GMlib::PCurve<float,3>*pbarc = new  GMlib::PArc<float>(1.0f,1.0f,0.0f,3.0f);
//    pbarc->toggleDefaultVisualizer();
//    pbarc->setColor(GMlib::GMcolor::gold());
//    pbarc->translate(Vector<float,3>(10,7,0));
//    pbarc->sample(200,0);
//    this->scene()->insert(pbarc);

//******************************************  Testet-merke ***********************************

//  GMlib::DVector<GMlib::Vector<float,3>> pqw(3);
//  pqw[0] = {1.0f,0.0f,0.0f};
//  pqw[1] = {4.0f,0.0f,2.0f};
//  pqw[2] = {0.0f,0.0f,4.0f};

//  GMlib::PSphere<float> * psph1 = new  GMlib::PSphere<float>(0.3f);
//  psph1->toggleDefaultVisualizer();
//  psph1->translate(pqw[0]);
//  psph1->sample(10,10,1,1);
//  psph1->setMaterial(GMlib::GMmaterial::gold());
//  this->scene()->insert(psph1);
//  psph1 = new  GMlib::PSphere<float>(0.2f);
//  psph1->toggleDefaultVisualizer();
//  psph1->translate(pqw[1]);
//  psph1->sample(10,10,1,1);
//  psph1->setMaterial(GMlib::GMmaterial::emerald());
//  this->scene()->insert(psph1);
//  psph1 = new  GMlib::PSphere<float>(0.2f);
//  psph1->toggleDefaultVisualizer();
//  psph1->translate(pqw[2]);
//  psph1->sample(10,10,1,1);
//  psph1->setMaterial(GMlib::GMmaterial::pearl());
//  this->scene()->insert(psph1);


//  GMlib::PCurve<float,3>* pbarc1 = new  GMlib::PArc<float>(pqw, 0, 0.5, 1);
//  pbarc1->toggleDefaultVisualizer();
//  pbarc1->setColor(GMlib::GMcolor::brown());
//  auto vis_pbarc1 = new GMlib::PCurveDerivativesVisualizer<float,3>();
//  vis_pbarc1->setDerivative(2);
//  pbarc1->insertVisualizer(vis_pbarc1);
//  pbarc1->sample(100,2);
//  this->scene()->insert(pbarc1);


//  GMlib::PArc<float>*  pbarc2 = new  GMlib::PArc<float>(pqw[0], pqw[1], pqw[2],2);
//  pbarc2->toggleDefaultVisualizer();
//  pbarc2->setColor(GMlib::GMcolor::brown());
//  pbarc2->setFirstDomain(3);
//  pbarc2->sample(100,0);
//  this->scene()->insert(pbarc2);

//  auto psph2 = new  GMlib::PLine<float>(pqw[0].toPoint(),pqw[1]);
//  psph2->toggleDefaultVisualizer();
//  psph2->sample(20,0);
//  this->scene()->insert(psph2);

//  auto psph3 = new  GMlib::PLine<float>(pqw[0].toPoint(),pqw[2]);
//  psph3->toggleDefaultVisualizer();
//  psph3->sample(20,0);
//  this->scene()->insert(psph3);

// DVector<float> tt(5);
// tt[0]= 0;  tt[1]= 1;  tt[2]= 2;  tt[3]= 3;  tt[4]= 4;

// auto bsplbas = new PBSplineBasisCurve<float>(tt);
// bsplbas->toggleDefaultVisualizer();
// bsplbas->sample(20,0);
// this->scene()->insert(bsplbas);


//  auto pchmc = new PRoseCurve<float>(3.0);
//  pchmc->toggleDefaultVisualizer();
//  pchmc->sample(1000,0);
//  this->scene()->insert(pchmc);
//  pchmc->translate(Vector<float,3>(5,5,0));


//  auto pchmc2 = new PSubCurve<float>(pchmc,1,2);
//  pchmc2->toggleDefaultVisualizer();
//  pchmc2->setColor(GMlib::GMcolor::brown());
//  pchmc2->sample(1000,0);
//  this->scene()->insert(pchmc2);


  /***************************************************************************
   *                                                                         *
   * Bezier curve examples        Testet                                           *
   *                                                                         *
   ***************************************************************************/


//  GMlib::DVector< GMlib::Vector<float,3> > c1(6);
//  c1[0]= GMlib::Vector<float,3>(0,0,0); c1[1]= GMlib::Vector<float,3>(1,1,0);
//  c1[2]= GMlib::Vector<float,3>(2,0,0); c1[3]= GMlib::Vector<float,3>(3,2,0);
//  c1[4]= GMlib::Vector<float,3>(4,1,0); c1[5]= GMlib::Vector<float,3>(5,1,0);
//  c1[6]= GMlib::Vector<float,3>(6,2,0); c1[7]= GMlib::Vector<float,3>(7,0,0);
//    GMlib::PCurve<float,3>* bez1 = new  GMlib::PBezierCurve<float>(c1);

//  std::ifstream inn1Bez("data/dataBezCu_1.txt");
//  GMlib::PCurve<float,3>* bez1 = new GMlib::PBezierCurve<float>(inn1Bez,1);
//  inn1Bez.close();

//  bez1->toggleDefaultVisualizer();

//  auto d3vis = new GMlib::PCurvePointsVisualizer<float,3>(10);
//  bez1->insertVisualizer(d3vis);

//  auto d4vis = new GMlib::PCurveDerivativesVisualizer<float,3>();
//  d4vis->setDerivative(1);
//  bez1->insertVisualizer(d4vis);

//  d4vis = new GMlib::PCurveDerivativesVisualizer<float,3>();
//  d4vis->setDerivative(2);
//  d4vis->setColor(GMlib::GMcolor::plum());
//  bez1->insertVisualizer(d4vis);

//  bez1->setColor(GMlib::GMcolor::peru());
//  bez1->translate(GMlib::Vector<float,3>(3,8,0));
//  bez1->showSelectors(0.5);
//  bez1->sample(20,2);
//  this->scene()->insert(bez1);





  /***************************************************************************
   *                                                                         *
   * Standard B-spline curve                                                 *
   *                                                                         *
   ***************************************************************************/



//    std::ifstream inn1B_Spl("data/data33a.txt");
//    GMlib::PBSplineCurve<float>* cusp = new GMlib::PBSplineCurve<float>(inn1B_Spl, true);
//    cusp->toggleDefaultVisualizer();
//    cusp->sample(100,1);
//    cusp->showSelectors(0.3f);
//    this->scene()->insert(cusp);

//    for(int i=3; i<21; i++) {
//      inn1B_Spl.seekg(0,inn1B_Spl.beg);
//      cusp = new GMlib::PBSplineCurve<float>(inn1B_Spl, true);
//      cusp->setDegree(i);
//      cusp->toggleDefaultVisualizer();
//      cusp->sample(100,1);
//      cusp->showSelectors(0.3f);
//      this->scene()->insert(cusp);
//    }
//    inn1B_Spl.close();

//    std::ifstream inn1B_Sp("data/data32.txt");
//    GMlib::PBSplineCurve<float>* cus = new GMlib::PBSplineCurve<float>(inn1B_Sp, true);
//    inn1B_Sp.close();
//    cus->setDegree(5);
//    cus->toggleDefaultVisualizer();
//    cus->sample(100,1);
//    cus->showSelectors(0.3f);
//    this->scene()->insert(cus);


//    GMlib::DVector< GMlib::Vector<float,3> > c11(8);
//    c11[0]= GMlib::Vector<float,3>(0,0,0); c11[1]= GMlib::Vector<float,3>(1,1,0);
//    c11[2]= GMlib::Vector<float,3>(2,0,0); c11[3]= GMlib::Vector<float,3>(3,2,0);
//    c11[4]= GMlib::Vector<float,3>(4,1,0); c11[5]= GMlib::Vector<float,3>(5,1,0);
//    c11[6]= GMlib::Vector<float,3>(6,2,0); c11[7]= GMlib::Vector<float,3>(7,0,0);

//    GMlib::PBSplineCurve<float>* cusp0 = new GMlib::PBSplineCurve<float>(c11, 3, false);
//    cusp0->toggleDefaultVisualizer();
//    cusp0->sample(100,1);
//    cusp0->showSelectors(0.4);
//    this->scene()->insert(cusp0);


//    GMlib::PBSplineCurve<float>* cusp1 = new GMlib::PBSplineCurve<float>(*cir, 3, 4, 30);
//    cusp1->toggleDefaultVisualizer();
//    cusp1->sample(100,0);
//    cusp1->setColor(GMlib::GMcolor::brown());
//    cusp1->showSelectors(0.2);
//    this->scene()->insert(cusp1);




    /***************************************************************************
     *                                                                         *
     * Standard ERBS curver, testet!!                                          *
     *                                                                         *
     ***************************************************************************/


   //***************************************************
   // Første eksempel med lokale Bezierkurver --  OK!!

//   GMlib::DVector< GMlib::Vector<float,3> > c11(8);
//   c11[0]= GMlib::Vector<float,3>(0,0,0); c11[1]= GMlib::Vector<float,3>(1,1,0);
//   c11[2]= GMlib::Vector<float,3>(2,0,0); c11[3]= GMlib::Vector<float,3>(3,2,0);
//   c11[4]= GMlib::Vector<float,3>(4,1,0); c11[5]= GMlib::Vector<float,3>(5,1,0);
//   c11[6]= GMlib::Vector<float,3>(6,2,0); c11[7]= GMlib::Vector<float,3>(7,0,0);

//   GMlib::PBSplineCurve<float>* cusp = new GMlib::PBSplineCurve<float>(c11, 3, false);
//   cusp->toggleDefaultVisualizer();
//   cusp->setClosed(false);
//   cusp->sample(100,0);
//   cusp->showSelectors(0.5);
//   cusp->translate(Vector<float,3>(10,-15,4));
//   this->scene()->insert(cusp);

//   auto erbcu0 = new GMlib::PERBSCurve<float>(cusp, 5, 3);
//   erbcu0->toggleDefaultVisualizer();
//   erbcu0->setColor(GMlib::GMcolor::blue());
//   erbcu0->sample(100,0);
//   erbcu0->translate(Vector<float,3>(0,-7,0));
//   this->scene()->insert(erbcu0);


   //***************************************************
   // Bruker lokale subkurver --  OK!!

   std::ifstream inn2B_Spl("data/data32.txt");
   GMlib::PBSplineCurve<float>* cusp1 = new GMlib::PBSplineCurve<float>(inn2B_Spl,1);
   inn2B_Spl.close();

   cusp1->toggleDefaultVisualizer();
   cusp1->setPartitionCriterion(2);
   cusp1->setClosed(true);
   cusp1->sample(100,0);
   cusp1->showSelectors(0.5);
   this->scene()->insert(cusp1);

   auto erbcu1 = new GMlib::PERBSCurve<float>(cusp1, 5);
   erbcu1->toggleDefaultVisualizer();
   erbcu1->setColor(GMlib::GMcolor::coral());
   erbcu1->sample(100,0);
   erbcu1->translate(Vector<float,3>(0,-7,0));
   this->scene()->insert(erbcu1);

   //***************************************************
   // Bruker lokale Bezierkurver --  OK!!

//   GMlib::PCircle<float>* cuci1 = new GMlib::PCircle<float>(3.0f, 5.0f);
//   cuci1->toggleDefaultVisualizer();
//   cuci1->setColor(GMlib::GMcolor::green());
//   cuci1->sample(30,0);
//   cuci1->translate(Vector<float,3>(-15,0,10));
//   this->scene()->insert(cuci1);

//   auto erbcu2 = new GMlib::PERBSCurve<float>(cuci1, 6, 3);
//   erbcu2->toggleDefaultVisualizer();
//   erbcu2->setColor(GMlib::GMcolor::blue());
//   erbcu2->sample(100,0);
//   erbcu2->translate(Vector<float,3>(-7,0,0));
//   this->scene()->insert(erbcu2);


   //*******************************************************************
   // Bruker lokale sirkelbuer  --  OK!!

//   GMlib::PCircle<float>* cuci2 = new GMlib::PCircle<float>(3.0f, 6.0f);
//   cuci2->toggleDefaultVisualizer();
//   cuci2->setColor(GMlib::GMcolor::cyan());
//   cuci2->sample(30,0);
//   cuci2->translate(Vector<float,3>(10,0,10));
//   this->scene()->insert(cuci2);

//   auto erbcu3 = new GMlib::PERBSCurve<float>(6, cuci2);
//   erbcu3->toggleDefaultVisualizer();
//   erbcu3->setColor(GMlib::GMcolor::lime());
//   erbcu3->sample(100,0);
//   erbcu3->translate(Vector<float,3>(7,0,0));
//   this->scene()->insert(erbcu3);


 /***************************************************************************
 *                                                                         *
 * Standar torus eksempel-plott                                            *
 *                                                                         *
 ***************************************************************************/

//  auto tor_su = new GMlib::PTorus<float>(2.0);
//  GMlib::Material mq(GMlib::GMmaterial::polishedBronze());
////  mq.set(45.0);
//  tor_su->setMaterial(mq);
//  tor_su->toggleDefaultVisualizer();
////  auto n_vsp = new GMlib::PSurfNormalsVisualizer<float,3>();
////  tor_su->insertVisualizer(n_vsp);

//  tor_su->translate(Vector<float,3>(7,0,0));
//  tor_su->sample(55,55,1,1);
//  this->scene()->insert(tor_su);


/***************************************************************************
 *                                                                         *
 * Standar Bezier curve-surface made by 3 curves                           *
 *                                                                         *
 ***************************************************************************/

//  GMlib::DVector< GMlib::Vector<float,3> > c1(3);
//  c1[0]= GMlib::Vector<float,3>(0,0,0); c1[1]= GMlib::Vector<float,3>(0,1,-1); c1[2]= GMlib::Vector<float,3>(0,2,0);
//  GMlib::DVector< GMlib::Vector<float,3> > c2(3);
//  c2[0]= GMlib::Vector<float,3>(1,0,-1); c2[1]= GMlib::Vector<float,3>(1,2,1); c2[2]= GMlib::Vector<float,3>(1,2,-1);
//  GMlib::DVector< GMlib::Vector<float,3> > c3(3);
//  c3[0]= GMlib::Vector<float,3>(2,0,0); c3[1]= GMlib::Vector<float,3>(2,1,-1); c3[2]= GMlib::Vector<float,3>(2,2,0);

//  auto cu1 = new GMlib::PBezierCurve<float>(c1);
//  auto cu2 = new GMlib::PBezierCurve<float>(c2);
//  auto cu3 = new GMlib::PBezierCurve<float>(c3);
//  GMlib::Array<GMlib::PCurve<float,3>*> cu;
//  cu += cu1;
//  cu += cu2;
//  cu += cu3;

//  auto bcs = new GMlib::PBezierCurveSurf<float>(cu);
//  bcs->toggleDefaultVisualizer();
//  bcs->replot(100,100);
//  this->scene()->insert(bcs);


/***************************************************************************
 *                                                                         *
 * Standar ERBS basis function, testet!!                                   *
 *                                                                         *
 ***************************************************************************/

//  auto cubc1 = new GMlib::PBasisCurve<float,double>();
//  cubc1->toggleDefaultVisualizer();
//  cubc1->sample(50,0);
//  this->scene()->insert(cubc1);
//  //--------------------------------------------------------
//  auto cubc2 = new GMlib::PBasisCurve<float,double>();
//  cubc2->toggleDefaultVisualizer();
//  cubc2->sample(50,0);
//  cubc2->rotate(GMlib::Angle(180),GMlib::UnitVector<float,3>(0,1,0));
//  this->scene()->insert(cubc2);



/***************************************************************************
 *                                                                         *
 * Standar B-spline basis function                                         *
 *                                                                         *
 ***************************************************************************/

//  GMlib::DefaultRenderer::setClearColor(GMlib::GMcolor::white());
//  GMlib::Color co1 = GMlib::GMcolor::blue();
//  GMlib::Color co2 = GMlib::GMcolor::red();
//  GMlib::DVector<float> tvec(40);
//  int k, n=23;
//  for(k=3; k<n; k++){
//      double s = double(k-2)/(n-3);
//      tvec.setDim(k);
//      for(int i=0; i<k; i++) tvec[i]=i/float(k-1);
//      auto b_bas = new GMlib::PBSplineBasisCurve<float>(tvec);
//      b_bas->setColor((1.0-s)*co1 + s*co2);
//      b_bas->toggleDefaultVisualizer();
//      b_bas->sample(101,0);
//      this->scene()->insert(b_bas);
//  }

//  k=10;
//  tvec.setDim(k);
//  for(int i=0; i<k; i++) tvec[i]=i/float(k-1);
//  auto b_bas = new GMlib::PBSplineBasisCurve<float>(tvec);
//  b_bas->setColor(GMlib::GMcolor::brown());
//  b_bas->toggleDefaultVisualizer();
//  b_bas->sample(101,0);
//  this->scene()->insert(b_bas);

//  k=40;
//  tvec.setDim(k);
//  for(int i=0; i<k; i++) tvec[i]=i/float(k-1);
//  b_bas = new GMlib::PBSplineBasisCurve<float>(tvec);
//  b_bas->setColor(GMlib::GMcolor::red());
//  b_bas->toggleDefaultVisualizer();
//  b_bas->sample(101,0);
//  this->scene()->insert(b_bas);



  /***************************************************************************
   *                                                                         *
   * Standard B-spline curve                                                 *
   *                                                                         *
   ***************************************************************************/



//    GMlib::DVector< GMlib::Vector<float,3> > c110(8);
//    c110[0]= GMlib::Vector<float,3>(0,0,0); c110[1]= GMlib::Vector<float,3>(1,1,0);
//    c110[2]= GMlib::Vector<float,3>(2,0,0); c110[3]= GMlib::Vector<float,3>(3,2,0);
//    c110[4]= GMlib::Vector<float,3>(4,1,0); c110[5]= GMlib::Vector<float,3>(5,1,0);
//    c110[6]= GMlib::Vector<float,3>(6,2,0); c110[7]= GMlib::Vector<float,3>(7,0,0);

//    SimpleCurve<float>* cusi = new SimpleCurve<float>(c110);
//    cusi->toggleDefaultVisualizer();
//    cusi->sample(200,1);
//    this->scene()->insert(cusi);







//    GMlib::PERBSCurve<double>* erbs_c = new GMlib::PERBSCurve<double>(cir, 4,3);
//    erbs_c->toggleDefaultVisualizer();
//    erbs_c->setLineWidth( 6.0 );
//    erbs_c->setColor(GMlib::GMcolor::gold());
//    erbs_c->sample(30,1);
//    this->scene()->insert(erbs_c);

//    auto pbcs = new PBezierCurve<double>(cir->evaluateParent(M_PI, 3), 0, M_PI/2, M_PI);
//    pbcs->toggleDefaultVisualizer();

//    auto dvis1 = new GMlib::PCurveDerivativesVisualizer<double,3>();
//    dvis1->setDerivative(1);
//    pbcs->insertVisualizer(dvis1);

//    pbcs->showSelectors(0.5);
//    pbcs->sample( 30,1 );
//    static Color cl= GMcolor::blue();
//    pbcs->setColor( cl );
//    cl = cl.getInterpolatedHSV( 0.2, GMcolor::yellow() );
//    pbcs->setVisible( true );
//    pbcs->setCollapsed( false );
//    pbcs->translate(Vector<double,3>(7,0,5));
//    this->scene()->insert( pbcs );




    //********************************************************************
    // B-spline curve aproximating a circle with least square     ********
    //********************************************************************

//    Vector<double,3>* qqlp = new Vector<double,3>[60];

//    GMlib::DVector<Vector<double,3> > ptt(qqlp,40,20);
//    for(int i=0; i<40; i++)
//      ptt[i] = cir->getPosition(cir->getParStart()+ i*cir->getParDelta()/39);

//    SimpleCurve<double>* cusi2 = new SimpleCurve<double>(ptt, 8);
//    cusi2->toggleDefaultVisualizer();
//    cusi2->setColor(GMlib::GMcolor::blue());
//    cusi2->sample(200,1);
//    this->scene()->insert(cusi2);


//    HqMatrix<double,1> tt;
//    tt.scale(0.5);
//    std::cout << "test av translasjon-: " << tt << std::endl;
//    tt.translate(2.0);
//    Point<double,1> vv(3.0);
//    Vector<double,1> vv2(3.0);
//     std::cout << "test av translasjon: " << vv << std::endl;
//     std::cout << "test av translasjon: " << tt << std::endl;
//     std::cout << "test av translasjon: " << tt*vv << std::endl;
//     std::cout << "test av translasjon: " << tt*vv2 << std::endl;



//    GMlib::DVector< GMlib::Vector<double,3> > c1(4);
//    c1[0]= GMlib::Vector<double,3>(0,0,0); c1[1]= GMlib::Vector<double,3>(1,1,0);
//    c1[2]= GMlib::Vector<double,3>(2,0,0); c1[3]= GMlib::Vector<double,3>(3,2,-0.5);
//    auto cu1 = new GMlib::PBezierCurve<double>(c1);
//    cu1->toggleDefaultVisualizer();
//    cu1->showSelectors(0.4, true);
//    cu1->setColor(GMlib::GMcolor::chocolate());
//    cu1->sample(200,1);
//    this->scene()->insert(cu1);

//    GMlib::DVector< GMlib::Vector<double,3> > c2(4);
//    c2[0]= GMlib::Vector<double,3>(2,0,0); c2[1]= GMlib::Vector<double,3>(4,2,0);
//    c2[2]= GMlib::Vector<double,3>(6,2,0); c2[3]= GMlib::Vector<double,3>(6,0,0);
//    auto cu2 = new GMlib::PBezierCurve<double>(c2);
//    cu2->toggleDefaultVisualizer();
//    cu2->showSelectors(0.4, true);
//    cu2->setColor(GMlib::GMcolor::purple());
//    cu2->sample(200,1);
//    this->scene()->insert(cu2);



//    std::cout << "SceneObject:" << sizeof(SceneObject) << std::endl;
//    std::cout << "PCurve<float,3>:" << sizeof(PCurve<float,3>) << std::endl;
//    std::cout << "PCurve<double,3>:" << sizeof(PCurve<double,3>) << std::endl;
//    std::cout << "PBezierCurve<float>:" << sizeof(PBezierCurve<float>) << std::endl;
//    std::cout << "PBezierCurve<double>:" << sizeof(PBezierCurve<double>) << std::endl;
//    std::cout << "PBSplineCurve<float>:" << sizeof(PBSplineCurve<float>) << std::endl;
//    std::cout << "PBSplineCurve<double>:" << sizeof(PBSplineCurve<double>) << std::endl<< std::endl;

//    std::cout << "PSurf<float,3>:" << sizeof(PSurf<float,3>) << std::endl;
//    std::cout << "PSurf<double,3>:" << sizeof(PSurf<double,3>) << std::endl;
//    std::cout << "PBezierSurf<float>:" << sizeof(PBezierSurf<float>) << std::endl;
//    std::cout << "PBezierSurf<double>:" << sizeof(PBezierSurf<double>) << std::endl;
//    std::cout << "PBSplineSurf<float>:" << sizeof(PBSplineSurf<float>) << std::endl;
//    std::cout << "PBSplineSurf<double>:" << sizeof(PBSplineSurf<double>) << std::endl<< std::endl;

//    std::cout << "std::vector<float>:" << sizeof(std::vector<float>) << std::endl;
//    std::cout << "std::vector<double>:" << sizeof(std::vector<double>) << std::endl;

//    std::cout << "DVector<float>:" << sizeof(DVector<float>) << std::endl;
//    std::cout << "DVector<double>:" << sizeof(DVector<double>) << std::endl;




//    auto cuss2 = new SimpleCurve2<double>(cu1, cu2, 0.4);
//    cuss2->toggleDefaultVisualizer();
//    cuss2->setColor(GMlib::GMcolor::darkGreen());
//    cuss2->sample(200,1);
//    this->scene()->insert(cuss2);



   auto cus2 = new SimpleCurve3<double>(cir, 6);
   cus2->toggleDefaultVisualizer();
   cus2->setColor(GMlib::GMcolor::aquaMarine());
   cus2->setlinewith(5);
   cus2->sample(100,0);
   this->scene()->insert(cus2);


//  auto testsutf = new GMlib::PTrianguloidTrefoil<float>();
//  testsutf->toggleDefaultVisualizer();
//  testsutf->sample(200,200,1,1);
//  testsutf->setMaterial(GMlib::GMmaterial::bronze());
//  testsutf->translate(Vector<double,3>(7,2,-5));
//  this->scene()->insert(testsutf);



//    GMlib::DVector< GMlib::Vector<double,3> > c111(12);
//    c111[0]= GMlib::Vector<double,3>(0,0,0);  c111[1]= GMlib::Vector<double,3>(1,1,0);
//    c111[2]= GMlib::Vector<double,3>(2,0,0);  c111[3]= GMlib::Vector<double,3>(3,2,-0.5);
//    c111[4]= GMlib::Vector<double,3>(2,3,1);  c111[5]= GMlib::Vector<double,3>(2,3,2);
//    c111[6]= GMlib::Vector<double,3>(2,-1,3); c111[7]= GMlib::Vector<double,3>(3,2,-2.5);
//    c111[8]= GMlib::Vector<double,3>(1,2,2);  c111[9]= GMlib::Vector<double,3>(1,1,4);
//    c111[10]= GMlib::Vector<double,3>(0,2,1);  c111[11]= GMlib::Vector<double,3>(1,1,-0.5);

//    GMlib::DVector<double> t111(12+3);
//    t111[0] = 0;  t111[1] = 0;  t111[2] = 0;
//    t111[3] = 1;  t111[4] = 2;  t111[5] = 3;
//    t111[6] = 4;  t111[7] = 4;  t111[8] = 5;
//    t111[9] = 6;  t111[10] = 7;  t111[11] = 8;
//    t111[12] = 9;  t111[13] = 9;  t111[14] = 9;

//    auto cuc1 = new GMlib::PBSplineCurve<double>(c111, t111, 2);
//    cuc1->setClosed(true);
//    GMlib::Point<float,3> ssh(3,2,1);
//    cuc1->scale(ssh);
//    cuc1->showSelectors(0.5, true);
//    cuc1->toggleDefaultVisualizer();
//    auto der1_v = new GMlib::PCurveDerivativesVisualizer<double,3>();
//    der1_v->setDerivative(1);
//    cuc1->insertVisualizer(der1_v);
//    cuc1->setPartitionCriterion(1);
//    cuc1->sample(100,2);
//    this->scene()->insert(cuc1);

//    std::cout << "cuc1=\n" << *cuc1 << std::endl;




//    std::ifstream inn31("data/data32.txt");
//    auto pbc3 = new GMlib::PBSplineCurve<double>(inn31,1);
//    inn31.close();
//    pbc3->setClosed(true);
//    pbc3->toggleDefaultVisualizer();
//    pbc3->showSelectors(0.5, true);
//    pbc3->sample(100,1);
//    pbc3->translate(GMlib::Vector<double,3>(-5,0,5));
//    this->scene()->insert(pbc3);
//    std::cout << "pbc3=" << *pbc3 << std::endl;



//    GMlib::Vector<float,4> vvv = c1[3];
//    std::cout << " teste casting " << vvv << std::endl;





/***************************************************************************
 *                                                                         *
 * New PSphere visualizer - test   (under work)                            *
 *                                                                         *
 ***************************************************************************/


//  auto test_sv_n = new GMlib::PSphere<float>(2.0,4.0);

//  GMlib::Material mm_cv_n(GMlib::GMmaterial::polishedBronze());
//  mm_cv_n.set(89.0);
//  test_sv_n->setMaterial(mm_cv_n);
////******** old default visualizer ********************
//  test_sv_n->toggleDefaultVisualizer();
////    auto n_vsp = new GMlib::PSurfNormalsVisualizer<float,3>();
////    test_sv_n->insertVisualizer(n_vsp);
//  test_sv_n->sample(32,32,1,1);

////******** new special sphere visualizer *************
////  auto psh_vis = new GMlib::PSurfSphereVisualizer<float,3>;
////  test_sv_n->insertVisualizer(psh_vis);
////  test_sv_n->replot(10);
////****************************************************

//  this->scene()->insert(test_sv_n);
//  test_sv_n->translate(GMlib::Vector<float,3>(0,-10,0));


/***************************************************************************
 *                                                                         *
 * New PSphere visualizer - test   (under work)                            *
 *                                                                         *
 ***************************************************************************/

//  GMlib::DVector<float> tt(5);
//  tt[0]=0;  tt[1]=1;  tt[2]=1;  tt[3]=1;  tt[4]=2;


//  auto dvis = new GMlib::PCurveDerivativesVisualizer<float,3>();
//  dvis->setDerivative(1);
//  cu1->insertVisualizer(dvis);


//  auto der1_vis = new GMlib::PSurfDerivativesVisualizer<float,3>();
//  der1_vis->setDerivatives(0,1);
//  auto der2_vis = new GMlib::PSurfDerivativesVisualizer<float,3>();
//  der2_vis->setDerivatives(0,1);

   /************************************************************************
   *                                                                       *
   * New Erbs surface - test   (under work)                                *
   *                                                                       *
   *************************************************************************/

  GMlib::Material mm(GMlib::GMmaterial::polishedBronze());
  mm.set(45.0);

  auto ptom = new TestTorus(0.4f, 0.4f, 0.5f);
  ptom->toggleDefaultVisualizer();
  ptom->sample(60,60,1,1);
  this->scene()->insert(ptom);
  auto ptrack = new GMlib::PathTrack();
  ptrack->setLineWidth(2);
  ptom->insert(ptrack);
  auto ptrack2 = new GMlib::PathTrackArrows();
  ptrack2->setArrowLength(2);
  ptom->insert(ptrack2);

//  auto test_su = new GMlib::PTrianguloidTrefoil<float>;
//  test_su->setMaterial(mm);
//  test_su->toggleDefaultVisualizer();
//  test_su->sample(201,201,1,1);
//  this->scene()->insert(test_su);
//  test_su->translate(GMlib::Vector<float,3>(-8,0,0));

//  auto test_apple = new GMlib::PKleinsBottle<double>();
//  test_apple->setMaterial(mm);
//  test_apple->toggleDefaultVisualizer();
//  test_apple->sample(101,101,1,1);
//  this->scene()->insert(test_apple);
//  test_apple->translate(GMlib::Vector<float,3>(8,0,0));



//  GMlib::PERBSSurf<float>* er_tr = new GMlib::PERBSSurf<float>(ptom, 3, 3, 3, 3);
//  er_tr->setMaterial(GMlib::GMmaterial::brass());
//  er_tr->toggleDefaultVisualizer();
//  er_tr->sample(19,19,1,1);
//  er_tr->showLocalPatches();
//  er_tr->translate(GMlib::Vector<float,3>(9,5,0));
//  this->scene()->insert(er_tr);






//  GMlib::DVector<float> dvv0(7);
//  dvv0[0] = 0; dvv0[1] = 0; dvv0[2] = 0;
//  dvv0[3] = 1; dvv0[4] = 2; dvv0[5] = 2; dvv0[6] = 2;

//  GMlib::DVector<float> dvv1(11);
//  dvv1[0] = 0; dvv1[1] = 0; dvv1[2] = 1;
//  dvv1[3] = 2; dvv1[4] = 2; dvv1[5] = 4; dvv1[6] = 4; dvv1[7] = 5;
//  dvv1[8] = 6; dvv1[9] = 7; dvv1[10] = 7;

//  GMlib::DVector<float> dvv2(11);
//  dvv2[0] = 0; dvv2[1] = 0; dvv2[2] = 0;
//  dvv2[3] = 2; dvv2[4] = 3; dvv2[5] = 4; dvv2[6] = 4; dvv2[7] = 5;
//  dvv2[8] = 9; dvv2[9] = 10; dvv2[10] = 10;

//  GMlib::DVector<float> dvv3(15);
//  dvv3[0] = 0;  dvv3[1] = 0;  dvv3[2] = 0;  dvv3[3] = 0;
//  dvv3[4] = 4;  dvv3[5] = 4;  dvv3[6] = 4;  dvv3[7] = 5;
//  dvv3[8] = 6;  dvv3[9] = 6;  dvv3[10] = 7;
//  dvv3[11] = 8; dvv3[12] = 8; dvv3[13] = 8; dvv3[14] = 8;



//  GMlib::VisPart<float> vvv0(dvv0,3,1); // discont func
//  std::cout << "\n v0=" << vvv0<< std::endl;
//  GMlib::SampNr<float>  sss0(dvv0, vvv0, 50);
//  std::cout << sss0 << std::endl << std::endl;

//  GMlib::VisPart<float> vvv1(dvv1,2,0); // discont func
//  std::cout << "v1=" << vvv1<< std::endl;
//  GMlib::SampNr<float>  sss1(dvv1, vvv1, 50);
//  std::cout << sss1 << std::endl << std::endl;

//  GMlib::VisPart<float> vvv2(dvv1,2,1); // discont 1. der
//  std::cout << "v2=" << vvv2 << std::endl;
//  GMlib::SampNr<float>  sss2(dvv1, vvv2, 50);
//  std::cout << sss2 << std::endl << std::endl;

//  GMlib::VisPart<float> vvv3(dvv3,3,2); // discont 2. der
//  std::cout << "v3=" << vvv3 << std::endl;
//  GMlib::SampNr<float>  sss3(dvv3, vvv3, 50);
//  std::cout << sss3 << std::endl << std::endl;

//  GMlib::VisPart<float> vvv4(dvv3,4,3); // discont 3. der
//  std::cout << "v4=" << vvv4 << std::endl;
//  GMlib::SampNr<float>  sss4(dvv3, vvv4, 50);
//  std::cout << sss4 << std::endl << std::endl;




/***************************************************************************
 *                                                                         *
 * standard B-spline surf from file - test   (under work)                  *
 *                                                                         *
 ***************************************************************************/


//  std::ifstream inn1("data/data14.txt");
//  auto pbs = new GMlib::PBSplineSurf<double>(inn1,1);
//  inn1.close();

//  pbs->setMaterial(GMlib::GMmaterial::silver());
//  pbs->setClosed(false,true);
//  pbs->showSelectors(0.5, true);

//  QString filename("data/GeoMod1.jpg");
//  QImage img(filename);
//  img.convertTo(QImage::Format_RGBA8888);

//  auto tex_visualizer = new GMlib::PSurfTexVisualizer<double,3>;
//  GL::Texture texture1;
//  texture1.create(GL_TEXTURE_2D);
//  texture1.texImage2D(0, GL_RGB, img.width(), img.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE,img.bits());
//  tex_visualizer->setTexture(texture1);
//  pbs->insertVisualizer(tex_visualizer);

//  auto paramline_visualizer = new GMlib::PSurfContoursVisualizer<double,3>;
//  pbs->insertVisualizer(paramline_visualizer);

//  pbs->toggleDefaultVisualizer();
//  pbs->enablePartitionVisualizer(1,1);

//  auto nor_visualizer = new GMlib::PSurfNormalsVisualizer<double,3>;
//  pbs->insertVisualizer(nor_visualizer);

//  auto der_visualizer = new GMlib::PSurfDerivativesVisualizer<double,3>;
//  der_visualizer->setDerivatives(1,0);
//  pbs->insertVisualizer(der_visualizer);

//  pbs->sample(100,100,1,1);
//  this->scene()->insert(pbs);

//  auto ebsu = new PSimpleSurf<double>(ptom, 6, 6);
//  ebsu->toggleDefaultVisualizer();
//  this->scene()->insert(ebsu);
//  auto surface_visualizer2 = new GMlib::PSurfNormalsVisualizer<double,3>;
//  ebsu->insertVisualizer(surface_visualizer2);
//  ebsu->replot(30,30,1,1);


//  GMlib::Vector<double,3> bnb(1.2,2.33,1.867);
//  GMlib::HqMatrix<double,3> hm;
//  hm.rotateXY(-90);
//  hm.translate(GMlib::Vector<double,3>(1,1,2));

//  std::cout << "double : " << bnb << std::endl;
//  GMlib::Vector<float,4> bnb2 = hm * bnb;
//  std::cout << "float : " << bnb2 << std::endl;



/***************************************************************************
 *                                                                         *
 * standard Beziersurf from file - test   (under work)                     *
 *                                                                         *
 ***************************************************************************/

//  std::ifstream inn2("data/data20.txt");
//  auto pbz = new GMlib::PBezierSurf<float>(inn2, 1);
//  inn2.close();

//  pbz->setMaterial(GMlib::GMmaterial::polishedRed());
//  pbz->showSelectors(0.5, true);
//  pbz->toggleDefaultVisualizer();
//  pbz->sample(100,100,1,1);
//  pbz->translate(GMlib::Vector<float,3>(0,0,5));
//  this->scene()->insert(pbz);



//  std::ofstream ut1("C:/Users/ala105/prog/gmlib_qmldemo/data/data_ut20.txt");
//  if(ut1.is_open()) {
//    ut1 << (*pbs);
//    ut1.close();
//  }
//  else
//      std::cout << "ut1 er ikke åpen" << std::endl;

//  std::ofstream ut2("C:/Users/ala105/prog/gmlib_qmldemo/data/data_ut21.txt");
//  if(ut2.is_open()) {
//     ut2 << (*pbz);
//     ut2.close();
//  }
//  else
//      std::cout << "ut1 er ikke åpen" << std::endl;



  //*********************************************
  // Rolling balls
  //*********************************************


//    rollingBalls();


//    *********************************************
//     FEM-programmering, trommeskinn under trykk
//    *********************************************

//    FEMprogramming(6, 6, 36, 5.0);



//    proj_rcpair.camera->lock(bs);



////   Surface visualizers
//  auto surface_visualizer = new GMlib::PSurfNormalsVisualizer<float,3>;

////   Surface
//  auto surface = new TestTorus;
//  surface->toggleDefaultVisualizer();
//  surface->insertVisualizer(surface_visualizer);
//  surface->replot(200,200,1,1);
//  scene()->insert(surface);

//  surface->test01();

}

void Scenario::cleanupScenario() {

}

//**********************************************************************
//**********************************************************************
//        FEM-programmering, trommeskinn under trykk
//**********************************************************************
//**********************************************************************



void Scenario::FEMprogramming(int reg_sector, int reg_radial, int rand_boundary, float radius)
{
  GMlib::ArrayLX< GMlib::TSVertex<float> > pt1;
  setupFEMregular(pt1,reg_sector,reg_radial,radius);    // Regulær punktgenerering
  auto tf1 = new GMlib::FEMobject<float>(pt1);
  tf1->prepareComputation();
  tf1->uppdateHight(0.2f);
  tf1->computeNormals();
  tf1->setMaterial(GMlib::GMmaterial::copper());
  tf1->enableDefaultVisualizer();
  tf1->setSpeed(0.5);
  this->scene()->insert(tf1);

  GMlib::ArrayLX< GMlib::TSVertex<float> > pt2;
  setupFEMrandom(pt2,rand_boundary,radius);             // Random punktgenerering
  auto tf2 = new GMlib::FEMobject<float>(pt2);
  tf2->prepareComputation();
  tf2->uppdateHight(0.2f);
  tf2->computeNormals();
  tf2->setMaterial(GMlib::GMmaterial::brass());
  tf2->translate(GMlib::Vector<float,3>(2*radius,0,0));
  tf2->enableDefaultVisualizer();
  tf2->setSpeed(0.5);
  this->scene()->insert(tf2);
}



void Scenario::setupFEMregular(GMlib::ArrayLX< GMlib::TSVertex<float> >& pt, int n, int m, float radius)
{
  // Regular punktgenerering
  //****************************************
  // n is number of angel slices
  // m is number of slices along the radius

  pt.setSize(1+n*(m*(m+1))/2);
  pt[0].setPos(GMlib::Point<float,2>(0,0));

  for(int j=0, k=1; j<m; j++)
    for(int i=0; i<n*(j+1); i++)
    {
      GMlib::Angle a = i*M_2PI/(n*(j+1));
      GMlib::SqMatrix<float,2> mt(a, GMlib::Vector<float,2>(1,0), GMlib::Vector<float,2>(0,1));
      pt[k++].setPos(mt*GMlib::Point<float,2>(float(j+1)/m*radius,0));
    }
  std::cout << "Regular-> Number of points generated: " << pt.getSize() << std::endl;
}


void Scenario::setupFEMrandom(GMlib::ArrayLX< GMlib::TSVertex<float> >& pt, int k, float radius)
{
  // Random point generation
  //*********************************************
  // k is number of points at boundary
  // n is number of internal points

  // Find the number of internal point based on area of equilateral triangles
  // with lenght of edges equal to the edges on the boundary
  // This is based on the formulas:
  // t = total area/triangle area, t = number of triangles
  // and t = 2n+k-2, , n = internal points, k = boundary points
  double spk = sin(M_PI/k);
  int   n   = 1.5 + (sqrt(3.0)-3.0*spk)/(6.0*spk)*k;
  pt.setSize(n+k);

  // We make the boundary as a regular polygon,
  GMlib::Angle a = M_2PI/k;
  GMlib::SqMatrix<float,2> mt(a, GMlib::Vector<float,2>(1,0), GMlib::Vector<float,2>(0,1));
  pt[0].setPos(GMlib::Point<float,2>(radius,0));
  for(int i=1; i<k; i++) pt[i].setPos(mt*(pt[i-1].getParameter()));

  // The radius of the inscribed circle in the polygon
  float radius_inner = cos(M_PI/k)*radius;

  // The square of the minimal distent between the points,
  // the distance is set to about 3/4 of the length of the boundary edges
  float min_dist     = 0.9*pow(3.0/4* 2*spk*radius,2);

  // Prepare to compute the random internal points
  GMlib::Random<float>  rand(-radius,radius);
  GMlib::Point<float,2> pnt;

  for(int i=0; i<n; i++)
  {
    do{
      do{
        pnt[0]=rand.get();
        pnt[1]=rand.get();
      }while(pnt.getLength() > radius_inner);
    }while(!isOK(pt, k+i, pnt, min_dist));
    pt[k+i].setPos(pnt);
  }
  std::cout << "Random-> Number of points generated: " << pt.getSize() << std::endl;
}


bool Scenario::isOK(GMlib::ArrayLX<GMlib::TSVertex<float> >& pt, int k, GMlib::Point<float,2>& pnt, float d)
{
  for(int i=0; i< k; i++)
  {
    auto v = pnt-pt[i].getParameter();
    if(v*v < d) return false;
  }
  return true;
}


//**********************************************************************
//**********************************************************************
//        rollingBalls
//**********************************************************************
//**********************************************************************


void Scenario::rollingBalls()
{
  GMlib::DMatrix< GMlib::Vector<float,3> > c(7,6);
  c[0][0]= GMlib::Vector<float,3>(0,0,0); c[0][1]= GMlib::Vector<float,3>(0,1,0);
  c[0][2]= GMlib::Vector<float,3>(0,2,0); c[0][3]= GMlib::Vector<float,3>(0,3,0);
  c[0][4]= GMlib::Vector<float,3>(0,4,0); c[0][5]= GMlib::Vector<float,3>(0,5,0);

  c[1][0]= GMlib::Vector<float,3>(1,0,0); c[1][1]= GMlib::Vector<float,3>(1,1,0);
  c[1][2]= GMlib::Vector<float,3>(1,2,2); c[1][3]= GMlib::Vector<float,3>(1,3,0);
  c[1][4]= GMlib::Vector<float,3>(1,4,0); c[1][5]= GMlib::Vector<float,3>(1,5,0);

  c[2][0]= GMlib::Vector<float,3>(2,0,0); c[2][1]= GMlib::Vector<float,3>(2,1,2);
  c[2][2]= GMlib::Vector<float,3>(2,2,1); c[2][3]= GMlib::Vector<float,3>(2,3,-10);
  c[2][4]= GMlib::Vector<float,3>(2,4,0); c[2][5]= GMlib::Vector<float,3>(2,5,0);

  c[3][0]= GMlib::Vector<float,3>(3,0,0); c[3][1]= GMlib::Vector<float,3>(3,1,0);
  c[3][2]= GMlib::Vector<float,3>(3,2,0); c[3][3]= GMlib::Vector<float,3>(3,3,0);
  c[3][4]= GMlib::Vector<float,3>(3,4,8); c[3][5]= GMlib::Vector<float,3>(3,5,0);

  c[4][0]= GMlib::Vector<float,3>(4,0,0); c[4][1]= GMlib::Vector<float,3>(4,1,0);
  c[4][2]= GMlib::Vector<float,3>(4,2,0); c[4][3]= GMlib::Vector<float,3>(4,3,2);
  c[4][4]= GMlib::Vector<float,3>(4,4,-10); c[4][5]= GMlib::Vector<float,3>(4,5,0);

  c[5][0]= GMlib::Vector<float,3>(5,0,0); c[5][1]= GMlib::Vector<float,3>(5,1,0);
  c[5][2]= GMlib::Vector<float,3>(5,2,3); c[5][3]= GMlib::Vector<float,3>(5,3,0);
  c[5][4]= GMlib::Vector<float,3>(5,4,0); c[5][5]= GMlib::Vector<float,3>(5,5,0);

  c[6][0]= GMlib::Vector<float,3>(6,0,0); c[6][1]= GMlib::Vector<float,3>(6,1,1);
  c[6][2]= GMlib::Vector<float,3>(6,2,1); c[6][3]= GMlib::Vector<float,3>(6,3,0);
  c[6][4]= GMlib::Vector<float,3>(6,4,0); c[6][5]= GMlib::Vector<float,3>(6,5,0);

  Controller<float> *bs = new Controller<float>(c);


  bs->setMaterial(GMlib::GMmaterial::polishedCopper());
  bs->toggleDefaultVisualizer();
  bs->getDefaultVisualizer()->toggleDisplayMode();
  bs->sample(50, 50, 1, 1);
  this->scene()->insert(bs);
}




void Scenario::callDefferedGL() {

  Array< const SceneObject*> e_obj;
  this->scene()->getEditedObjects(e_obj);

  for(int i=0; i < e_obj.getSize(); i++)
    if(e_obj(i)->isVisible()) e_obj[i]->replot();
}


