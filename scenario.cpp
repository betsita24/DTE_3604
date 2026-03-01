
// Class-definition for the member-functions in this file
#include "scenario.h"

// GMlib
#include <scene/sceneobjects/gmpointlightg.h>
#include <scene/sceneobjects/gmspotlightg.h>
#include <scene/visualizers/gmcameravisualizer.h>

// eksamples - tests
#include <parametrics/curves/gmpcircle.h>
#include <parametrics/curves/gmpline.h>
#include <parametrics/curves/gmpblendsplinecurve.h>
#include <parametrics/surfaces/gmptorus.h>
#include <parametrics/surfaces/gmpsphere.h>
#include <parametrics/surfaces/gmpplane.h>
#include <parametrics/surfaces/gmpcylinder.h>
#include <parametrics/surfaces/gmpblendsplinesurfm.h>


// For the examples, you need to find the right including
//********************************************************
#include "test_app/rolling_ball/rollingballs.h"
#include "test_app/finite_element/finite_element_example.h"
#include "test_app/first_demo/eksempel_1.h"

#include"test_app/curves_and_surfaces/b_spline/bspline.h"
#include"test_app/curves_and_surfaces/sub_division_curve/subdivision_curve.h"
#include"test_app/curves_and_surfaces/model_curve/model_curve.h"
#include"test_app/curves_and_surfaces/blending_spline/blending_spline.h"
#include"test_app/curves_and_surfaces/blending_spline_surface/blending_spline_surface.h"
// If you want to use texture, this must be included
//********************************************************
// #include <QImageReader>

using namespace GMlib;


void Scenario::initializeScenario() {
  //    Insert two point lights
  //***************************

  Point<GLfloat,3> light_pos(-11,5,4);
  auto light = new GMlib::PointLightG(GMcolor::white(), GMcolor::white(), GMcolor::white(), light_pos);
  light->setAttenuation(0.5f, 0.001f, 0.0002f); // Hvordan lyset dempes med avstanden
  this->scene()->insertLight(light, true);      // true - betyr at lyses vises som en kule
  light->scale(1.5f);                           // Størrelsen på lys-kulen som vises i scenen

  light_pos = {17,-6,12};
  light = new PointLightG(GMcolor::white(), GMcolor::white(), GMcolor::white(), light_pos );
  light->setAttenuation(0.5f, 0.001f, 0.0002f);
  light->marker() = "Punktlys";
  this->scene()->insertLight(light, true);

  //    Insert one spot light
  //***************************

  light_pos = {-2.9,  5.8,  5.1};
  Vector<GLfloat,3> light_dir(-0.04, -0.9, 0.5);
  auto slight = new GMlib::SpotLightG(GMcolor::white(), GMcolor::white(),
                              GMcolor::white(), light_pos, light_dir, Angle(15) );
  slight->setAttenuation(0.5f, 0.001f, 0.0002f);
  slight->setSize(1.5);
  slight->setMaterial(GMmaterial::brass());
  slight->marker() = "Lyskaster";
  this->scene()->insertLight(slight, true);

  //    Insert a sun
  //***********************

  this->scene()->insertSun();


  //    Camera 2
  //***************************

  //    Camera position and orientation
  Point<float,3>  cam_pos(141.445,    23.9587,  103.607);
  Vector<float,3> cam_dir(-0.832639, -0.159435, -0.530371);
  Vector<float,3> cam_up( -0.465893, -0.316124,  0.826444);

  auto cam_group2 = createCamera("Kamera 2");
  cam_group2.setClearColor(GMcolor::lightGrey());
  cam_group2.camera->set(cam_pos,cam_dir,cam_up);
  cam_group2.camera->reshape(getCurrentViewPort());
  cam_group2.camera->setCuttingPlanes(2, 800);
  cam_group2.camera->setFocalLength(75);
  cam_group2.camera->setFrustumVisible();
  cam_group2.camera->insertVisualizer(new CameraVisualizer());
  scene()->insertCamera(cam_group2.camera.get(), true); // settes automatisk inn i scenen !!


  //    Camera 1
  //***************************
  //  new camera parameters
  cam_pos = {-99.265,  -14.7207,  -42.1927};
  cam_dir = {  0.845491, 0.121173,  0.520059};
  cam_up  = {  0.463998, 0.315313, -0.827818};

  auto cam_group = createCamera("Kamera 1");
  cam_group.setClearColor(GMcolor::lightGrey());
  cam_group.camera->set(cam_pos, cam_dir, cam_up);
  cam_group.camera->reshape(getCurrentViewPort());
  cam_group.camera->setCuttingPlanes(1, 1000);
  cam_group.camera->setFrustumVisible(true);
  cam_group.camera->insertVisualizer(new CameraVisualizer());
  scene()->insertCamera(cam_group.camera.get(), true);



  /**********************************************************************
  ************      Blendingsplines test applications!!     *************
  **********************************************************************/
  // Must be made, otherwise the program will crash
  demoPrepare();


  /***************************************************************************
   * Standar example - A surface is moveing in along a "curve"-track.        *
   * The example includes path track and path track arrows, so               *
   * the parameter: (this, true, true) gives path track and derivatives      *
   * The Orientation of the object is also locked at another object (a cone).*
   ***************************************************************************/

  // firstDemo<float>(this,true);




  // /*********************************************************************/
  // // Bspline with control points
  // std::vector<Point<float,3>> c{
  //     {0, 0, 0}, {1, 2, 0}, {2, -2, 0}, {3, 2, 0}, {4, -2, 0},
  //     {5, 0, 0}
  // };
  // auto my_bspline2= new My_BSpline2<float>(c);
  // my_bspline2->toggleDefaultVisualizer();
  // my_bspline2->sample(100,0);
  // my_bspline2->setColor(GMlib::GMcolor::red());
  // this->scene()->insert(my_bspline2);
  // /*********************************************************************/



  /*********************************************************************/
  //Bspline with data points
  // DVector<Point<float,3>> points(50);
  // PCircle<float> my_circle(1.0);
  // float t0=my_circle.getParStart();
  // float t1=my_circle.getParEnd();
  // float dp=(t1-t0)/49;
  // for(int i=0;i<50;i++){
  //     float t=t0+i*dp;
  //     points[i]=my_circle.position(t);
  // }
  // auto my_bspline_least= new My_BSpline2<float>(points,10);
  // my_bspline_least->toggleDefaultVisualizer();
  // my_bspline_least->sample(100,0);
  // my_bspline_least->setColor(GMlib::GMcolor::black());
  // this->scene()->insert(my_bspline_least);
  /*********************************************************************/



  // /*********************************************************************/
  // // Subdivision curve
  // DVector<Vector<float,3>> p{
  //      // {1, 1, 0}, {1, 5, 0}, {5, 1, 0}, {5, 5, 0}
  //     {1, 1, 0}, {5, 1, 0}, {5, 5, 0}, {1, 5, 0}

  //  };

  // auto sub_division_curve= new MY_SUBDIVISION_CURVE <float>(p,4,3);
  // sub_division_curve->toggleDefaultVisualizer();
  // sub_division_curve->sample(200,0);
  // sub_division_curve->setColor(GMlib::GMcolor::blue());
  // this->scene()->insert(sub_division_curve);
  // /*********************************************************************/



  // // /*********************************************************************/
  // //Model_curve
  // auto my_model_curve= new Model_curve <float>();
  // my_model_curve->toggleDefaultVisualizer();
  // my_model_curve->sample(200,0);
  // my_model_curve->setColor(GMlib::GMcolor::black());
  // my_model_curve->setLineWidth(20);
  // this->scene()->insert(my_model_curve);
  // // /*********************************************************************/



  // /*********************************************************************/
  // //Blending Spline Curve

  // auto my_blending_spline= new Blending_Spline_Curve <float>(my_model_curve,15);
  // my_blending_spline->toggleDefaultVisualizer();
  // my_blending_spline->sample(200,0);
  // my_blending_spline->setColor(GMlib::GMcolor::yellow());
  // my_blending_spline->setLineWidth(20);
  // this->scene()->insert(my_blending_spline);
  // /*********************************************************************/




  // /*********************************************************************/
  // // my blending surface
  // auto my_model_surf = new GMlib::PPlane<float>(
  //     GMlib::Point<float,3>(3,3,0),
  //     GMlib::Vector<float,3>(4, 0, 0),
  //     GMlib::Vector<float,3>(0, 6, 0)
  //     );
  // auto my_blend_surf = new Blending_Spline_Surface<float>(my_model_surf, 6, 5);
  // my_blend_surf->toggleDefaultVisualizer();
  // my_blend_surf->sample(100, 100, 1, 1);
  // my_blend_surf->setColor(GMlib::GMcolor::red());
  // this->scene()->insert(my_blend_surf);
  // /*********************************************************************/







  /**********************************************************************
  *******************        Demo eksamples         *********************
  ************           Finite element eksample             ************
  ************           Rolling balls eksample              ************
  **********************************************************************/

  /* Eksempel på programmering av elementmetoden med regulære ikke regulære elementer */
  // FEMprogramming(this, 10, 10, 90, 5);

  /* Eksempel på programmering av baller som ruller og kolliderer på en splineflate */
//   rollingBalls(this,100);


}  //***************    end initializeScenario()   ********************






//**********************************************************************
//************       -----------------------------       ***************
//************       Other member - help functions       ***************
//************       -----------------------------       ***************
//**********************************************************************



void Scenario::cleanupScenario() {
    demoClear();
}



//**********************************************************************************
//**********************************************************************************
//***********         Uppdating afted editing and user input.           ************
//**********************************************************************************
//**********************************************************************************

void Scenario::actionBeforeRendering() {
  if(update_obj) {
    if(upd[0] == 4)       demoCurve(lin_, upd[1]);        // Line
    else if(upd[0] == 1)  demoCurve(cir_, upd[1]);        // Circle
    else if(upd[0] == 5)  demoSurf(pla_, upd[1], upd[2]); // Plane
    else if(upd[0] == 6)  demoSurf(cyl_, upd[1], upd[2]); // Cylinder
    else if(upd[0] == 2)  demoSurf(sph_, upd[1], upd[2]); // Sphere
    else if(upd[0] == 3)  demoSurf(tor_, upd[1], upd[2]); // Torus
    update_obj = false;
  }
}



//**********************************************************************************
//**********************************************************************************
//*************   For a demo of blending using homogeneous matrices   **************
//************        modeling with blending splines, 5 examples         ***********
//**********************************************************************************
//**********************************************************************************


void Scenario::setMessage(int type, int i, int j) {
  upd = {type,i,j};
  update_obj = true;
}


void Scenario::demoPrepare() {
  cur = nullptr;
  sur = nullptr;

  GMlib::PLine<float>* lin = new GMlib::PLine<float>(Point<float,3>(-2.5f,0,0), Vector<float,3>(5.0f,0,0));
  lin->toggleDefaultVisualizer();
  lin->sample(100,0);
  lin_ = lin;

  GMlib::PCircle<float>* cir = new GMlib::PCircle<float>(3.0f, 3.0f);
  cir->toggleDefaultVisualizer();
  cir->sample(100,0);
  cir_ = cir;

  GMlib::PPlane<float>* pla = new GMlib::PPlane<float>(Point<float,3>(0,0,0), Vector<float,3>(5.0f,0,0), Vector<float,3>(0,5.0f,0));
  pla->toggleDefaultVisualizer();
  pla->sample(30,30,1,1);
  pla_ = pla;

  GMlib::PCylinder<float>* cyl = new GMlib::PCylinder<float>(2,2,6);
  cyl->toggleDefaultVisualizer();
  cyl->sample(30,30,1,1);
  cyl_ = cyl;

  GMlib::PSphere<float>* sph = new GMlib::PSphere<float>(3.0f);
  sph->toggleDefaultVisualizer();
  sph->sample(30,30,1,1);
  sph_ = sph;

  GMlib::PTorus<float>* tor = new GMlib::PTorus<float>(3.0f);
  tor->toggleDefaultVisualizer();
  tor->sample(30,30,1,1);
  tor_ = tor;
}



void Scenario::demoClear() {
  this->scene()->removeSelections();
  if(sur) {
    this->scene()->remove(sur);
    delete sur;
    sur = nullptr;
  }
  if(cur) {
    this->scene()->remove(cur);
    delete cur;
    cur = nullptr;
  }
}



void Scenario::demoCurve(GMlib::PCurve<float,3>* c, int n) {
  demoClear();
  auto cu = new GMlib::PBlendSplineCurve<float>(c, n);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::red());
  cu->setLineWidth(2);
  cu->sample(150,0);
  this->scene()->insert(cu);
  cur = cu;
}



void Scenario::demoSurf(GMlib::PSurf<float,3>* s, int n1, int n2) {
  demoClear();
  auto su = new PBlendSplineSurfM<float>(s, n1, n2);
  su->toggleDefaultVisualizer();
  su->sample(50,50,1,1);
  this->scene()->insert(su);
  sur = su;
}
