
// Class-definition for the member-functions in this file
#include "scenario.h"

// GMlib
#include <core/types/gmangle.h>
#include <core/utils/gmcolor.h>
#include <scene/sceneobjects/gmpointlightg.h>
#include <scene/sceneobjects/gmspotlightg.h>
#include <scene/sceneobjects/gmlines.h>
#include <scene/camera/gmfocalconverter.h>
#include <scene/visualizers/gmcameravisualizer.h>

#include <parametrics/surfaces/gmpmoebiusstrip.h>
#include <scene/visualizers/gmcameravisualizer.h>
#include <parametrics/visualizers/gmpcurvepointsvisualizer.h>

// eksamples - tests
#include <parametrics/curves/gmpbeziercurve.h>
#include <parametrics/curves/gmpcircle.h>
#include <parametrics/curves/gmpline.h>
#include <parametrics/curves/gmpblendsplinecurve.h>
#include <parametrics/surfaces/gmptorus.h>
#include <parametrics/surfaces/gmpsphere.h>
#include <parametrics/surfaces/gmpplane.h>
#include <parametrics/surfaces/gmpcone.h>
#include <parametrics/surfaces/gmpcylinder.h>
#include <parametrics/surfaces/gmpblendsplinesurf.h>
#include <parametrics/surfaces/gmpmonkeysaddle.h>
#include <parametrics/surfaces/gmpwhitneyumbrella.h>
#include <parametrics/surfaces/gmpcircularsurface.h>
#include <parametrics/surfaces/gmpbenthorns.h>
#include <parametrics/surfaces/gmptrianguloidtrefoil.h>
#include <parametrics/surfaces/gmpblendsplinesurfm.h>
#include <parametrics/surfaces/gmpasteroidalsphere.h>
#include <parametrics/visualizers/gmpcurvederivativesvisualizer.h>

// For the examples, you need to find the right including
//********************************************************
 #include "test_app/first_demo/eksempel_1.h"
// #include "test_app/eksempel_2.h"
// #include "test_app/ERBScopy_test.h"
 #include "test_app/rolling_ball/rollingballs.h"
// #include "test_app/finite_element/finite_element_example.h"
// #include "test_app/subdiv1.h"
// #include "test_app/simpleCurve.h"
// #include "test_app/RGBkube.h"
// #include "test_app/sphericalharmonics.h"
// #include "test_app/testSurface_2.h"
//#include "test_app/eksempel_10_work.h"
#include <opengl/gmopengl.h>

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
  Vector<float,3> cam_dir (-0.832639, -0.159435, -0.530371);
  Vector<float,3> cam_up(  -0.465893, -0.316124,  0.826444);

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


  //*********************************************************************
  // En STOR RGB-kube for å teste innebygd RGB-kube
  //*********************************************************************

  // auto* rgb_c = new RGBkube(10, 0.02);
  // this->scene()->insert(rgb_c);


  /***************************************************************************
   * Standar example - A surface is moveing in along a "curve"-track.        *
   * The example includes path track and path track arrows, so               *
   * the parameter: (this, true, true) gives path track and derivatives      *
   * The Orientation of the object is also locked at another object (a cone).*
   ***************************************************************************/

  firstDemo<float>(this,true);


  //*********************************************************************
  // Sphere harmonic example
  //*********************************************************************

  // eksempel_12<float>(this,1);//,{2,8,1,13,2,9,3,12});

//  testWork(this);

  /**********************************************************************
  *******************        Demo eksemplert        *********************
  ************           Finite element eksample             ************
  ************           Rolling balls eksample              ************
  ************             Kamera og frustrum                ************
  **********************************************************************/

  /* Eksempel på programmering av elementmetoden med regulære ikke regulære elementer */
//   FEMprogramming(this, 10, 10, 90, 5);

  /* Eksempel på programmering av baller som ruller og kolliderer på en splineflate */
//   rollingBalls(this,250);

  /* En illustrasjon som viser et enkelt (false) eller 6-delt (true) kamera og dets frustrum */
//   camerSim6(this, false);



  /**********************************************************************
  *    Kurveflate, laget som Bezierkurve med kurver som koeffisienter   *
  ***********************************************************************/

//  callSurfEx_2(this);


  /*************************************************************************
   * Eksempel - Oppskrift - hvordan lage en enkel kurve (deriverte vises)  *
   *        se eksempel_1.h, linje 158                                     *
   *************************************************************************/

//  eksampel_0<float>(this);


  /*************************************************************************
  **********    Enda et enkelt eksempel på en kurve, et 8-tall,   **********
  *********   hvor også den omringende kulen vises. Kulen brukes   *********
  ******  i "cullingen" - for å se om kurven er i kameraets frustrum.  *****
  ******   se eksempel_1.h, linje 192                                 ******
  **************************************************************************/

//  eksampel_0b<float>(this, {1,1,0});


  /**********************************************************************
  *************  Enkelt eksempel på Bezier og ERBS-kurver   *************
  **********************************************************************/

//  eksempel_7a<float>(this);


 /**************************************************************************
  * Eksempeler fra side 194 og 216 i boka. Det første bruker Coons patch   *
  * (blening = false) og det andre bruker blending (blening = true). Den   *
  * orginale torusen vises også (bronsje) og skjøtekurvene vises i svart.  *
  **************************************************************************/

//  callCurveEx_2(this, false); // true - blending, false - coons patch


  /*********************************************************************
   *****     Eksempler brukt i Boka, torus, sylinder, apesadel     *****
   *********************************************************************/

//  callSurfEx_1(this);


  /*********************************************************************
   *********           Beregninger brukt i Boka        *****************
   *********************************************************************/

//  testERBeval(); // Kun utskrift, ingen grafikk


  /*********************************************************************
   *********       Plott og beregninger brukt i Boka        ************
   *********************************************************************/

   // DVector<double> tt = {0,0.5,1,1.5,2}; // tt *= 0.5;
   // BsplineBasistest(this, tt); // Plotting av B-splines (basis funksjoner)



  /***************************************************************************
   * Lokale koordinatsystemer - eksempel :                                   *
   * Globalt koordinatsystem vises i blått                                   *
   * Lokalt koordinatsystem vises i rødt                                     *
   * Et punkt og projeksjonene på det lokale koordinatysystemet vises i grønt*
   ***************************************************************************/

//  localCoordinates<float>(this, {2.0f,0.5f,0.3f});


  /***************************************************************************
   * Eksempel - En flate med 8 kurver i flaten som danner et nett            *
   ***************************************************************************/

//  ex_surf_m_curves<float>(this);


  /***************************************************************************
   * Standard Bezier triangle,                                               *
   * andre parameter er antall samplepunktv langs randene,                   *
   * tredje er stride, avstandene i punkt mellom hver normal som vises,      *
   * fjerde parameter er om bare normalene langs randene skal vises          *
   ***************************************************************************/

//   eksempel_4<double>(this,10,2,true);


  /***************************************************************************
   * Standard B-spline curve tre eksempler:                                  *
   * example_5: Closed curves degree 2 to 20 that bite their own tail        *
   * example_6: From file: closed or open curve (ctrl o)                     *
   * example_7: 1st degree curve visualized with points                      *
   ***************************************************************************/

//   eksempel_7<double>(this, {0.3,-0.2,-0.3});


  /********************************************************************************
   * phere 1, cylinder 2, Klein's bottle 3, torus 4 (with curve on surface)       *
   * 4 parameter: normals are shown, 5: derivatives, 6: u or v, 7: derivative no. *
   ********************************************************************************/

//    eksempel_7_flater<float>(4, this, GMlib::Vector<float,3>(0,0,0),false,true,true);


  /*************************************************************************
   * Special example - A curve is modelling a butterfly.                   *
   * The butterfly can simulate flying with several parameters             *
   * as speed and hight of movement.                                       *
   *************************************************************************/

//    eksempel_9<float>(this);


  /*************************************************************************
   * Example - A very simple direct implementation of a 2nd degree         *
   * B-spline curve as well as control points and control polygon.         *
   * It is not editable                                                    *
   *************************************************************************/

//    ex_enkel2DBsplKurve<double>(this);


  /*************************************************************************
   * Example - A very simple direct implementation of a 2nd degree         *
   * B-spline curve as well as control points and control polygon.         *
   * Here the least squares method (and DVector functionality) is tested.  *
   *************************************************************************/

//    ex_enkel2DBsplKurveMK<double>(this, 5);


  /**************************************************************************
   * Examples -                                                             *
   *  2nd degree B-spline, showing open, open and pinched, and closed curve *
   **************************************************************************/

//  ex_BsplKurveOKL<double>(this);


  /*******************************************************************z*****
   **************         Subdivision curves: test            **************
   *************************************************************************/

//  ex_CatmullRomKurve<double>(this, 5, true, {-2.5, 0.05, 0});

//  ex_LaneRiesenfeldtKurve<double>(this, 4, 3, false, true);

//  ex_CatmullClarkKurve<double>(this, 5, true, true);

//  ex_ChaikinCurve<double>(this, 5, true, true);


  /*************************************************************************
   ************       Subdivision surfaces: 8 test examples      ***********
   *************************************************************z***********/

// std::vector<Point<float,3>> pt = {
//   {0, 0, 0},{0, 1, 0},{1, 0, 0},{1, 1, 0},
//   {0, 0, 1},{0, 1, 1},{1, 0, 1},{1, 1, 1},
//   {0.5, 0.5, 0.0},{0.5, 0.5, 1.0},{0.5, 0.0, 0.5},
//   {0.5, 1.0, 0.5},{0.0, 0.5, 0.5},{1.0, 0.5, 0.5}};
//   ex_enhetskube(this, pt);
//  ex_kubeTriang(this, pt, true); // false/true means diagonal line or cross on the sides
//  ex_Subdiv3(this, pt, false);   // false/true - with or without plot of normals.
                                 // ex_Subdiv# applies to # = 1,2,3,4,5,6,7,8.
                                 // 1 = Catmull-Clark
                                 // 2 = Doo-Sabin
                                 // 3 = Midt-Edge
                                 // 4 = Loop
                                 // 5 = Sqrt(3)-Kobbelt
                                 // 6 = Butterfly
                                 // 7 = Modified Butterfly
                                 // 8 = Kobbelt Quad-interpolation


   // **********************************
   //  An example with a "square" torus
   // **********************************

  // std::vector<Point<float,3>> po = {
  //   {0,0,0}, {0,1,0}, {0,2,0}, {0,3,0}, {1,0,0}, {1,1,0}, {1,2,0}, {1,3,0},
  //   {2,0,0}, {2,1,0}, {2,2,0}, {2,3,0}, {3,0,0}, {3,1,0}, {3,2,0}, {3,3,0},
  //   {0,0,1}, {0,1,1}, {0,2,1}, {0,3,1}, {1,0,1}, {1,1,1}, {1,2,1}, {1,3,1},
  //   {2,0,1}, {2,1,1}, {2,2,1}, {2,3,1}, {3,0,1}, {3,1,1}, {3,2,1}, {3,3,1}};
  //   ex_kubeQuad(this, po);
  //   ex_Subdiv8A(this, po, false); // false/true - with or without plot of normals


  /***************************************************************************
   * Standard Bezier curve with 1st and 2nd derivatives                      *
   ***************************************************************************/

//  eksampel_3<double>(this);


  /***************************************************************************
   * Standard B-spline curve, open or closed                                 *
   ***************************************************************************/

//   eksampel_2<double>(this, false);
//   eksampel_2b<double>(this, true);


  /***************************************************************************
   **  3 NURBS-kurver, alle vektene bortsett fra den tredje har verdien 1.  **
   **  Den 3je vekten er for den blå kurven w = 1, den gule w = 1/3,        **
   **  og den røde  w = 10. Det 3je kontrollpunktet er markert som rød.     **
   **  False betyr at kurvene er åpen. Alle kurvene er flyttet (8,0,0).     **
   ***************************************************************************/

//  eksampel_1<double>(this, false, Vector<float,3>(8,0,0));


  /***************************************************************************
   *                                                                         *
   * Standard Bezier surf from file - test (also example of - to file)       *
   *                                                                         *
   ***************************************************************************/

//   eksempel_4TPS<double>(this, "data/data20.txt");


  /***************************************************************************
   *                                                                         *
   * Examples of parametric surfaces in GMlib                                *
   *                                                                         *
   ***************************************************************************/

  [[maybe_unused]] auto su7  = new PCylinder<float>(1,1,6);
  [[maybe_unused]] auto su8  = new PTorus<float>();
  [[maybe_unused]] auto su9  = new PSphere<float>();
  [[maybe_unused]] auto su10 = new PPlane<float>(Point<float,3>(-2,0,-2), Vector<float,3>(0,0,4), Vector<float,3>(4,0,0));
  [[maybe_unused]] auto su11 = new PMonkeySaddle<float>();
  [[maybe_unused]] auto su12 = new PBentHorns<float>();
  [[maybe_unused]] auto su13 = new PTrianguloidTrefoil<float>();
  [[maybe_unused]] auto su14 = new PWhitneyUmbrella<float>();
  [[maybe_unused]] auto su15 = new PCircularSurface<float>();
  [[maybe_unused]] auto su16 = new PCone<float>();
  [[maybe_unused]] auto su17 = new PMoebiusStrip<float>();
  [[maybe_unused]] auto su_nr = su13;

 // su_nr->toggleDefaultVisualizer();
 // su_nr->setMaterial(GMmaterial::polishedCopper());
 // su_nr->sample(64,57,1,1);
 // auto* n_viz = new PSurfNormalsVisualizer<float,3>;
 // n_viz->setMode(GM_SURF_NORMALSVISUALIZER_ALL);
 // n_viz->setStride(7);
 // su_nr->insertVisualizer(n_viz);
 // this->scene()->insert(su_nr);


  /*************************************************************************
   ************            B-spline curver, least square!!         *********
   *************************************************************************/

 // eksempel_52<float>(this, Vector<float,3>(8,0,0));


  /***************************************************************************
   *********      Lane-Riesenfeldt  subdivision. curve example       *********
   ***************************************************************************/

//  eksempel_53<double>(this, Vector<float,3>(2,0,0));


  /**************************************************************
   ******        ERBSsurf copy given surface - test:       ******                                                  *
   **** Cylinder:            1                             ******
   **** Seashell:            2                             ******
   **** TrianguloidTrefoil:  3                             ******
   **** BentHorns:           4                             ******
   **** Sphere:              5                             ******
   **** EnnepersSurface:     6                             ******
   **** Plane:               7                             ******                                                        *
   **************************************************************/

//  test_ERBSsurf<float>(this, 7, 3, 3, false); // (type, antall-u, antall-v, normaler)


/****************************************************************************
 *    B-spline curves and Hermite interpolation, false-open. true-closet    *
 ****************************************************************************/

//  eksempel_51<float>(this, false); // See page 98-99 in the B-book


/********************************************************************************
 * Special example - Shows B-spline bases, see pages 80-82 in the blending book *
 ********************************************************************************/


 // std::vector<float> t_knots = {0,0,0,0,1,2,2,2,3,4,4,4,4}; // Using polynomial degree 3 in the example below
 // eksempel_11<float>(this,t_knots, 3, false); // false - ordinary B-spline, true Schoenberg B-spline, page 80 of the B-book


/********************************************************************************
 * Special example - Shows 2D blending basis, see page 215 in the blending book *
 ********************************************************************************/

// eksempel_10<float>(this,false);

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
