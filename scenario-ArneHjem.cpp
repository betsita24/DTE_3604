
// Class-definition for the member-functions in this file
#include "scenario.h"

// GMlib
#include <scene/sceneobjects/gmpointlightg.h>
#include <scene/sceneobjects/gmspotlightg.h>
#include <scene/sceneobjects/gmlines.h>
#include <scene/camera/gmfocalconverter.h>

#include <parametrics/surfaces/gmpmoebiusstrip.h>
#include <scene/visualizers/gmcameravisualizer.h>
#include <parametrics/visualizers/gmpcurvepointsvisualizer.h>
#include <parametrics/curves/gmpline.h>

// eksamples - tests
#include "test_app/eksempel_1.h"
#include "test_app/eksempel_2.h"
#include "test_app/ERBScopy_test.h"
#include "test_app/rolling_ball/rollingballs.h"
#include "test_app/finite_element/finite_element_example.h"
#include "test_app/subdiv1.h"
#include "test_app/simpleCurve.h"

#include <opengl/gmopengl.h>


void Scenario::initializeScenario() {

  //    Insert two point lights
  //***************************

   GMlib::Point<GLfloat,3> light_pos(-26,-17,-15);
  auto light = new GMlib::PointLightG(GMlib::GMcolor::white(), GMlib::GMcolor::white(),
                                                    GMlib::GMcolor::white(), light_pos);
  light->setAttenuation(0.8f, 0.002f, 0.0008f); // Hvordan lyset dempes med avstanden
  this->scene()->insertLight(light, true);      // true - betyr at lyses vises som en kule
  light->scale(1.5f);                           // Størrelsen på lys-kulen som vises i scenen

  light_pos = {26,17,15};
  light = new GMlib::PointLightG(GMlib::GMcolor::white(), GMlib::GMcolor::white(),
                                     GMlib::GMcolor::white(), light_pos );
  light->setAttenuation(0.8f, 0.002f, 0.0008f);
  light->marker() = "Punktlys";
  this->scene()->insertLight(light, true);


  //    Insert one spot light
  //***************************

  light_pos = {-19.704f,  -0.712234f,  1.09634f};
  GMlib::Vector<GLfloat,3> light_dir(19.704f, 0.712234f, -1.09634f);
  auto slight = new GMlib::SpotLightG(GMlib::GMcolor::white(), GMlib::GMcolor::white(),
                              GMlib::GMcolor::white(), light_pos, light_dir, Angle(15) );
  slight->setAttenuation(0.5f, 0.001f, 0.0002f);
  slight->setSize(1.5);
  slight->setMaterial(GMlib::GMmaterial::brass());
  slight->marker() = "Lyskaster";
  this->scene()->insertLight(slight, true);

  // GMlib::Point<float,3>  p_pos(0,0,0);
  // GMlib::Vector<float,3> p_dir(30,0,0);
  // GMlib::PLine<float>* pli = new GMlib::PLine<float>(p_pos,p_dir);
  // pli->toggleDefaultVisualizer();
  // pli->sample(2,0);
  // slight->insert(pli);

  //    Insert a sun
  //***********************

  this->scene()->insertSun();


  //    Default camera parameters
  //********************************

  GMlib::Point<float,3>  cam_pos(20.5813f, -6.0f, -33.9642f);
  GMlib::Vector<float,3> cam_dir2(-20.5813f, 6.0f, 33.9642f);
  GMlib::Vector<float,3> cam_up(0.0f, 0.0f, 1.0f);

  //    Camera 2
  //***************************

  auto cam_group2 = createCamera("Kamera 2");
  cam_group2.renderer->setClearColor(GMcolor::lightGrey());
  cam_group2.camera->set(cam_pos,cam_dir2,cam_up);
  cam_group2.camera->reshape(getCurrentViewPort());
  cam_group2.camera->setCuttingPlanes(2, 800);
  cam_group2.camera->setFocalLength(75);
  cam_group2.camera->setFrustumVisible();
  cam_group2.camera->insertVisualizer(new CameraVisualizer());
  scene()->insertCamera(cam_group2.camera.get()); // settes automatisk inn i scenen !!


  //    Testkurve
  //***************************
  DVector<Vector<float,3>> dv = {{-8,0,0},{-4,6.6,0},{8.8,8.8,0},{3.4,3.6,0}};
  auto* bez_cu = new PBezierCurve<float>(dv);
  bez_cu->toggleDefaultVisualizer();
  bez_cu->showSelectors();
  bez_cu->sample(50,0);
  bez_cu->translate({0,0,10});
  bez_cu->marker() = "Bez-kurve";
  scene()->insert(bez_cu);

  //    Camera 1
  //***************************

  //  new camera parameters
  GMlib::Point<float,3>  cam_pos1 = {160.181, -35.7217, -58.5076};
  GMlib::Vector<float,3> cam_dir1 = {-0.880306, 0.251262, 0.402403};

  auto cam_group1 = createCamera("Kamera 1");
  cam_group1.renderer->setClearColor(GMcolor::lightGrey());
  cam_group1.camera->set(cam_pos1, cam_dir1, cam_up);
  cam_group1.camera->reshape(getCurrentViewPort());
  cam_group1.camera->setCuttingPlanes(1, 1000);
  cam_group1.camera->setFrustumVisible(true);
  cam_group1.camera->insertVisualizer(new CameraVisualizer());
  scene()->insertCamera(cam_group1.camera.get(), false); // Vi setter den inn i scenen manuelt etterpå
  bez_cu->insert(cam_group1.camera.get());


  /**********************************************************************
  ************      Blendingsplines test applications!!     *************
  **********************************************************************/

  demoPrepare();


  //*********************************************************************
  // En STOR RGB-kube for å teste innebygd RGB-kube
  //*********************************************************************

 // Point<float,3> pzer(0,0,0);       // sentrum
 // DVector<Point<float,3>> pnt = {{20,0,0},{20,20,0},{0,20,0},{0,0,20},{20,0,20},{20,20,20},{0,20,20}};

 // int sidx[3] = {1,4,6};
 // int irgb[3] = {0,2,3};
 // int idx[3][3] = {{0,2,5},{0,3,5},{2,3,5}};
 // DVector<Material> materials(3);
 // materials[0] = GMlib::GMmaterial::polishedRed();
 // materials[1] = GMlib::GMmaterial::polishedGreen();
 // materials[2] = GMlib::GMmaterial::sapphire();
 // for(int i=0; i<3; i++){
 //  auto* syl = new PCylinder<float>(pzer, pnt[irgb[i]], 0.5f);
 //  syl->toggleDefaultVisualizer();
 //  syl->setMaterial(materials[i]);
 //  syl->sample(50,50,1,1);
 //  bez_cu->insert(syl);
 // }
 // for(int j=0; j<3; j++)
 //   for(int i=0; i<3; i++){
 //     auto* syl = new PCylinder<float>(pnt[sidx[j]], pnt[idx[j][i]], 0.4f);
 //     syl->toggleDefaultVisualizer();
 //     syl->setMaterial(GMlib::GMmaterial::polishedSilver());
 //     syl->sample(50,50,1,1);
 //     bez_cu->insert(syl);
 //   }



  /**********************************************************************
  *******************        Demo eksemplert        *********************
  ************           Finite element eksample             ************
  ************           Rolling balls eksample              ************
  ************             Kamera og frustrum                ************
  **********************************************************************/

  /* Eksempel på programmering av elementmetoden med regulære ikke regulære elementer */
  // FEMprogramming(this, 10, 10, 90, 5);

  /* Eksempel på programmering av baller som ruller og kolliderer på en splineflate */
//   rollingBalls(this);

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
  ******   se eksempel_1.h, linje 192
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

//  callCurveEx_2(this, true); // true - blending, false - coons patch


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

//  DVector<double> tt = {0,0.5,1,1.5,2}; // tt *= 0.5;
//  BsplineBasistest(this, tt); // Plotting av B-splines (basis funksjoner)



  /***************************************************************************
   * Lokale koordinatsystemer - eksempel :                                         *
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
   *  eksempel_5: Lukkede kurver grad 2 til 20 som biter seg selv i halen    *
   *  eksempel_6: Fra fil: lukket eller åpen kurve  (ctrl o)                 *
   *  eksempel_7: 1.grads kurve visualiseres med punkter                     *
   ***************************************************************************/

//   eksempel_6<double>(this, {0.3,-0.2,-0.3});


  /***************************************************************************
   * Kule 1, sylinder 2, kleins flaske 3, torus 4 (med kurve på flate)       *
   * 4 parameter: normaler vises, 5: deriverte, 6: u eller v, 7: derivert nr.*
   ***************************************************************************/

//    eksempel_7_flater<float>(4, this, GMlib::Vector<float,3>(0,0,0),false,true,false);


  /***************************************************************************
   * Standar example - A surface is moveing in along a "curve"-track.        *
   * The example includes path track and path track arrows                   *
   * The Orientation of the object is also locked at another object (a cone).*
   ***************************************************************************/

//    eksempel_8<float>(this);


  /*************************************************************************
   * Special example - A curve is modelling a butterfly.                   *
   * The butterfly can simulate flying with several parameters             *
   * as speed and hight of movement.                                       *
   *************************************************************************/

//    eksempel_9<float>(this);


  /*************************************************************************
   * Eksempel - En helt enkel direkte implementasjon av                    *
   * en 2.grads B-spline kurve samt kontrollpunkter og kontrollpolygon.    *
   * Den er ikke editerbar                                                 *
   *************************************************************************/

//    ex_enkel2DBsplKurve<double>(this);


  /*************************************************************************
   * Eksempel - En helt enkel direkte implementasjon av                    *
   * en 2.grads B-spline kurve samt kontrollpunkter og kontrollpolygon.    *
   * Her testes minst kvadraters metode, (og DVector funksjonalitet).      *
   *************************************************************************/

//    ex_enkel2DBsplKurveMK<double>(this, 5);


  /*************************************************************************
   * Eksempeler -                                                          *
   *   2.grads B-spline, viser åpen, åpen og klemt, og lukket kurve        *
   ************************************************************************/

//  ex_BsplKurveOKL<double>(this);


  /*******************************************************************z*****
   **************         Subdivisjonskurver: test            **************
   *************************************************************************/

//  ex_CatmullRomKurve<double>(this, 5, true, {-2.5, 0.05, 0});

//  ex_LaneRiesenfeldtKurve<double>(this, 4, 3, false, true);

//  ex_CatmullClarkKurve<double>(this, 5, true, true);

//  ex_ChaikinCurve<double>(this, 5, true, true);


  /*************************************************************************
   ************       Subdivisjonsflater: 8 test eksempler      ************
   *************************************************************z***********/

// std::vector<Point<float,3>> pt = {
//   {0, 0, 0},{0, 1, 0},{1, 0, 0},{1, 1, 0},
//   {0, 0, 1},{0, 1, 1},{1, 0, 1},{1, 1, 1},
//   {0.5, 0.5, 0.0},{0.5, 0.5, 1.0},{0.5, 0.0, 0.5},
//   {0.5, 1.0, 0.5},{0.0, 0.5, 0.5},{1.0, 0.5, 0.5}};
//  ex_enhetskube(this, pt);
//   ex_kubeTriang(this, pt, true); // false/true betyr skråstrek eller kryss på sidene
//   ex_Subdiv4(this, pt, false); // false/true - med eller uten plott av normaler.
                                   // ex_Subdiv# gjelder for # = 1,2,3,4,5,6,7,8.
                                   // 1 = Catmull-Clark
                                   // 2 = Doo-Sabin
                                   // 3 = Midt-Edge
                                   // 4 = Loop
                                   // 5 = Sqrt(3)-Kobbelt
                                   // 6 = Butterfly
                                   // 7 = Modified Butterfly
                                   // 8 = Kobbelt Quad-interpolation


   // **********************************
   // Et eksempel med en "firkant"-torus
   // **********************************

  // std::vector<Point<float,3>> po = {
  //   {0,0,0}, {0,1,0}, {0,2,0}, {0,3,0}, {1,0,0}, {1,1,0}, {1,2,0}, {1,3,0},
  //   {2,0,0}, {2,1,0}, {2,2,0}, {2,3,0}, {3,0,0}, {3,1,0}, {3,2,0}, {3,3,0},
  //   {0,0,1}, {0,1,1}, {0,2,1}, {0,3,1}, {1,0,1}, {1,1,1}, {1,2,1}, {1,3,1},
  //   {2,0,1}, {2,1,1}, {2,2,1}, {2,3,1}, {3,0,1}, {3,1,1}, {3,2,1}, {3,3,1}};
  //   ex_kubeQuad(this, po);
  //   ex_Subdiv8A(this, po, false); // false/true - med eller uten plott av normaler


  /***************************************************************************
   *                                                                         *
   * Standard Bezierkurve med  1. og 2.-deriverte                            *
   *                                                                         *
   ***************************************************************************/

//  eksampel_3<double>(this);


  /***************************************************************************
   * Standard B-splinekurve, åpen eller lukket                               *
   ***************************************************************************/

//  eksampel_2<double>(this, false);
//  eksampel_2b<double>(this, true);


  /***************************************************************************
   **  3 NURBS-kurver, alle vektene bortsett fra den tredje har verdien 1.  **
   **  Den 3je vekten er for den blå kurven w = 1, den gule w = 1/3,        **
   **  og den røde  w = 10. Det 3je kontrollpunktet er markert som rød.     **
   **  False betyr at kurvene er åpen. Alle kurvene er flyttet (8,0,0).     **
   ***************************************************************************/

//  eksampel_1<double>(this, false, Vector<float,3>(8,0,0));


  /***************************************************************************
   *                                                                         *
   * Standard Beziersurf fra fil - test   (også eksempel på - til fil)       *
   *                                                                         *
   ***************************************************************************/

//   eksempel_4TPS<float>(this, "data/data20.txt");


  /***************************************************************************
   *                                                                         *
   * Eksempler på parametriske flater i GMlib                                                   *
   *                                                                         *
   ***************************************************************************/

  auto su7  = new PCylinder<float>(1,1,6);
  auto su8  = new PTorus<float>();
  auto su9  = new PSphere<float>();
  auto su10 = new PPlane<float>(Point<float,3>(-2,0,-2), Vector<float,3>(0,0,4), Vector<float,3>(4,0,0));
  auto su11 = new PMonkeySaddle<float>();
  auto su12 = new PBentHorns<float>();
  auto su13 = new PTrianguloidTrefoil<float>();
  auto su14 = new PWhitneyUmbrella<float>();
  auto su15 = new PCircularSurface<float>();
  auto su16 = new PCone<float>();
  auto su17 = new PMoebiusStrip<float>();
  auto su_nr = su17;

 // su_nr->toggleDefaultVisualizer();
 // su_nr->setMaterial(GMlib::GMmaterial::polishedCopper());
 // su_nr->sample(64,57,1,1);
 // auto* n_viz = new GMlib::PSurfNormalsVisualizer<float,3>;
 // n_viz->setMode(GM_SURF_NORMALSVISUALIZER_ALL);
 // n_viz->setStride(7);
 // su_nr->insertVisualizer(n_viz);
 // this->scene()->insert(su_nr);


  /*************************************************************************
   ************            B-spline curver, least square!!         *********
   *************************************************************************/

 // eksempel_52<float>(this, Vector<float,3>(8,0,0));


  /***************************************************************************
   *********      Lane-Riesenfeldt  subdivisjon. kurveeksempel       *********
   ***************************************************************************/

 // eksempel_53<double>(this, Vector<float,3>(2,0,0));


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

//   test_ERBSsurf<float>(this, 7, 3, 3, false); // (type, antall-u, antall-v, normaler)


/*************************************************************************
 *    B-splinekurver og hermiteinterpolering, false-åpen. true-lukket    *
 *************************************************************************/

//  eksempel_51<float>(this, false); // Se side 98-99 i boka


/***************************************************************************
 * Special eksempel - Viser B-splinebasiser, se side 80-82 i blending-boka *
 ***************************************************************************/

//  std::vector<float> t_knots = {0,0,0,0,1,2,2,2,3,4,4,4,4}; // Bruker grad 3 i eksempelet under
//  eksempel_11<float>(this,t_knots, 3, false); // false - ordinær B-spline, true Scoenberg B-spline, side 80 i boka


/**************************************************************************
 * Special eksempel - Viser 2D blendingbasis, se side 215 i blending-boka *
 **************************************************************************/

// eksempel_10<float>(this,false);

}  //***************    end initializeScenario()   ********************






//***********************************************************************
//************       ------------------------------       ***************
//************       Andre medlems-hjelpefunksjoner       ***************
//************       ------------------------------       ***************
//***********************************************************************



void Scenario::cleanupScenario() {

    demoClear();
}



//**********************************************************************************
//**********************************************************************************
//******    For editing and "shape" simulation. -- Uppdating afted editing.   ******
//**********************************************************************************
//**********************************************************************************

void Scenario::callDefferedGL() {

  GMlib::Array< const GMlib::SceneObject*> e_obj;
  this->scene()->getEditedObjects(e_obj);

  for(int i=0; i < e_obj.getSize(); i++)
    if(e_obj(i)->isVisible()) e_obj[i]->replot();

  if(update_obj) {
    if(upd[0] == 4)       demoLine(upd[1]);
    else if(upd[0] == 1)  demoCircle(upd[1]);
    else if(upd[0] == 5)  demoPlane(upd[1], upd[2]);
    else if(upd[0] == 6)  demoCylinder(upd[1], upd[2]);
    else if(upd[0] == 2)  demoSphere(upd[1], upd[2]);
    else if(upd[0] == 3)  demoTorus(upd[1], upd[2]);
    update_obj = false;
  }
}



//**********************************************************************************
//**********************************************************************************
//*************  For demo med blending ved bruk av homogene matriser  **************
//**********        modellering  med blending-splines, 5 eksempler        **********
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


void Scenario::demoLine(int n) {
  demoClear();
  auto cu = new GMlib::PBlendSplineCurve<float>(lin_, n);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::red());
  cu->setLineWidth(2);
  cu->sample(150,0);
  this->scene()->insert(cu);
  cur = cu;
}


void Scenario::demoCircle(int n) {
  demoClear();
  auto cu = new GMlib::PBlendSplineCurve<float>(cir_, n);
  cu->toggleDefaultVisualizer();
  cu->setColor(GMlib::GMcolor::red());
  cu->sample(150,0);
  this->scene()->insert(cu);
  cur = cu;
}


void Scenario::demoPlane(int n1, int n2) {
  demoClear();
  auto su = new PBlendSurfM<float>(pla_, n1, n2);
  su->toggleDefaultVisualizer();
  su->sample(50,50,1,1);
  this->scene()->insert(su);
  sur = su;
}


void Scenario::demoCylinder(int n1, int n2) {
  demoClear();
  auto su = new PBlendSurfM<float>(cyl_, n1, n2);
  su->toggleDefaultVisualizer();
  su->sample(50,50,1,1);
  this->scene()->insert(su);
  sur = su;
}


void Scenario::demoSphere(int n1, int n2) {
  demoClear();
  auto su = new PBlendSurfM<float>(sph_, n1, n2); // 7 - 16, se spesielt  9 og 15
  su->toggleDefaultVisualizer();
  su->sample(50,50,1,1);
  this->scene()->insert(su);
  sur = su;
}


void Scenario::demoTorus(int n1, int n2) {
  demoClear();
  auto su = new PBlendSurfM<float>(tor_, n1, n2);
  su->toggleDefaultVisualizer();
  su->sample(50,50,1,1);
  this->scene()->insert(su);
  sur = su;
}

