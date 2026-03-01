#ifndef EKSAMPEL_10_WORK_H
#define EKSAMPEL_10_WORK_H

#include <parametrics/curves/gmpbeziercurve.h>
// #include <parametrics/curves/gmpbsplinecurve.h>
// #include <parametrics/curves/gmpline.h>
// #include <parametrics/curves/gmplogspiral.h>
// #include <parametrics/curves/gmpchrysanthemumcurve.h>
 #include <parametrics/curves/gmpcircle.h>
// #include <parametrics/curves/gmpblendsplinecurve.h>
// #include <parametrics/curves/gmpbutterfly.h>
// #include <parametrics/curves/gmpbsplinebasiscurve.h>
#include <parametrics/curves/gmpr_beziercurve.h>
// #include <parametrics/curves/gmpsurfcurve.h>
// #include <parametrics/curves/gmpbsplinebasiscurve.h>
// #include <parametrics/curves/gmpnurbscurve.h>
#include <parametrics/curves/gmparc.h>

// #include <subdivision/curves/gmcatmullromcurve.h>
// #include <subdivision/curves/gmchaikinscurve.h>
// #include <subdivision/curves/gmcatmullclarkcurve.h>
// #include <subdivision/curves/gmlaneriesenfeldtcurve.h>

// #include <parametrics/surfaces/gmpplane.h>
// #include <parametrics/surfaces/gmpcone.h>
// #include <parametrics/surfaces/gmpbeziersurf.h>
 #include <parametrics/surfaces/gmpbsplinesurf.h>
// #include <parametrics/surfaces/gmpblendsplinesurf.h>
// #include <parametrics/surfaces/gmptorus.h>
// #include <parametrics/surfaces/gmpsphere.h>
// #include <parametrics/surfaces/gmpcylinder.h>
// #include <parametrics/surfaces/gmpmonkeysaddle.h>
// #include <parametrics/surfaces/gmpbeziercurvesurf.h>
// #include <parametrics/surfaces/gmphermitesurf.h>
// #include <parametrics/surfaces/gmpsubsurf.h>
// #include <parametrics/surfaces/gmphermitecurvesurf.h>
// #include <parametrics/surfaces/gmpcoonspatch.h>
// #include <parametrics/surfaces/gmpbenthorns.h>
// #include <parametrics/surfaces/gmptrianguloidtrefoil.h>
// #include <parametrics/surfaces/gmpseashell.h>
// #include <parametrics/surfaces/gmpenneperssurface.h>
// #include <parametrics/surfaces/gmpwhitneyumbrella.h>
// #include <parametrics/surfaces/gmpcircularsurface.h>
// #include <parametrics/surfaces/gmpkleinsbottle.h>

// #include <parametrics/triangles/gmpbeziertriangle.h>
// #include <parametrics/triangles/gmpsubtriangle.h>
// #include <parametrics/triangles/gmpblendtriangle.h>


// #include <parametrics/visualizers/gmpcurvepointsvisualizer.h>
 #include <parametrics/visualizers/gmpcurvederivativesvisualizer.h>

#include <parametrics/visualizers/gmpsurftexvisualizer.h>
#include <parametrics/visualizers/gmpsurfnormalsvisualizer.h>
#include <parametrics/visualizers/gmpsurfderivativesvisualizer.h>
// #include <parametrics/visualizers/gmpsurfparamlinesvisualizer.h>
// #include <parametrics/visualizers/gmpsurfpointsvisualizer.h>
// #include <parametrics/visualizers/gmpsurfcontoursvisualizer.h>
// #include <parametrics/visualizers/gmptrianglenormalvisualizer.h>

// #include <scene/sceneobjects/gmlines.h>
// #include <scene/sceneobjects/gmpathtrack.h>
// #include <scene/sceneobjects/gmpathtrackarrows.h>


// #include "testSurface_1.h"
// #include "testSurface_2.h"
// #include "simpleCurve.h"
 #include "simpleSurf.h"
// #include "testcurve1.h"
// #include "circlespline.h"
// #include "testblend2Dsurf.h"
// #include "SphereVertex.h"
//#include "SpherBlend2.h"
//#include "CylinderBlend2.h"
//#include "blendsurf_m.h"
// #include "kleinsBottle.h"
// #include "kameraSim.h"


#include "../scenario.h"
#include <fstream>
#include <QImageReader>


/**************************************************************
   *                                                            *
   * standard B-spline surf from file - test   (under work)     *
   *                                                            *
   **************************************************************/


void testWork(Scenario* scenario){

  std::ifstream inn1("data/data14.txt");
  auto pbs = new GMlib::PBSplineSurf<double>(inn1,1);
  inn1.close();
  pbs->setMaterial(GMlib::GMmaterial::polishedRed());
  pbs->setClosed(true,true);

  std::ofstream ut3("data/data_ut22.txt");
  if(ut3.is_open()) {
    std::ostream& ost = ut3;
    ost << (*pbs);
    ut3.close();
  } else
    std::cout << "ut3 er ikke åpen" << std::endl;


  // QImageReader reader("data/torus1.png");
  // QImage img = reader.read();
  // if(img.isNull())
  //   std::cerr << "Feil: " << reader.errorString().toStdString() << std::endl;
  // img.convertTo(QImage::Format_RGBA8888);
  // auto tex_visualizer = new GMlib::PSurfTexVisualizer<double,3>;
  // GMlib::GL::Texture texture1;
  // texture1.create(GL_TEXTURE_2D);
  // texture1.texImage2D(0, GL_RGB, img.width(), img.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE,img.bits());
  // tex_visualizer->setTexture(texture1);
  // pbs->insertVisualizer(tex_visualizer);
//  pbs->toggleDefaultVisualizer();


  // auto paramline_visualizer = new GMlib::PSurfContoursVisualizer<double,3>;
  // pbs->insertVisualizer(paramline_visualizer);

  // auto nor_visualizer = new GMlib::PSurfNormalsVisualizer<double,3>;
  // nor_visualizer->setStride(5);
  // pbs->insertVisualizer(nor_visualizer);

  // auto der_visualizer = new GMlib::PSurfDerivativesVisualizer<double,3>;
  // der_visualizer->setDerivatives(0,1);
  // der_visualizer->setStride(5);
  // pbs->insertVisualizer(der_visualizer);

  // pbs->showSelectors(0.3, true);
  // pbs->sample(100,100,1,1);
  // pbs->translate({8,0,0});
  // scenario->scene()->insert(pbs);
  // pbs->enablePartitionVisualizer(1, 1);




  // auto ebsu = new PSimpleSurf<double>(pbs, 6, 6);
  // ebsu->toggleDefaultVisualizer();
  // scenario->scene()->insert(ebsu);
  // auto surface_visualizer2 = new GMlib::PSurfNormalsVisualizer<double,3>;
  // ebsu->insertVisualizer(surface_visualizer2);
  // ebsu->translate({-8,0,0});
  // ebsu->sample(30,30,1,1);

     // GMlib::Point<double,3> bnb(1.2,2.33,1.867);
     // GMlib::HqMatrix<double,3> hm;
     // hm.translate(GMlib::Vector<double,3>(1,1,2));
     // hm.rotateXY(-90);

     // std::cout << "double : " << bnb << std::endl;
     // GMlib::Point<float,4> bnb2 = hm * bnb;
     // std::cout << "float : " << bnb2 << std::endl;




  //std::vector<GMlib::Point<float,3>> pts;



  //   auto ci_sp = new GMlib::PERBSCurve<float>(cusp, 5, 3);
  //   ci_sp->toggleDefaultVisualizer();
  //   ci_sp->setColor(GMlib::GMcolor::blue());
  //   ci_sp->sample(100,0);
  //   ci_sp->translate(GMlib::Vector<float,3>(0,-7,0));
  //   this->scene()->insert(ci_sp);


  //std::vector<GMlib::Point<float,3>> pt(12);

  //for(int i=1; i<7; i++) {
  //   pt[2*i-2] = GMlib::Point<float,3>(float(2*(i-1)), 0, 0);
  //   pt[2*i-1] = GMlib::Point<float,3>(float(2*(i-1)+1), 2/float(i+1.0), 0);
  //}

  //float dttt=0.2f;
  //pt[0] = GMlib::Point<float,3>(0, 0, 0);
  //for(int i=1; i<12; i++) {
  //   pt[i] = GMlib::Point<float,3>(float(i), ((i-1)*(i-1))*dttt, 0);
  //}

  //std::cout << pt << std::endl;

  //GMlib::CircleSpline<float>* csp = new GMlib::CircleSpline<float>(pt);
  //   csp->toggleDefaultVisualizer();
  //   csp->setColor(GMlib::GMcolor::blue());
  //   csp->sample(200,0);
  //   csp->translate(GMlib::Vector<float,3>(0,-7,0));
  //   this->scene()->insert(csp);




  //  ERBSEvaluator<long double> evaluator;
  //  evaluator.set(0,1);

  //  long double tt = 1.0/80200;
  //  for(int i=0; i<80201; i++)
  //  {
  //      long double t = tt*i;

  //      long double h = 1-2*t;
  //      long double s = 4*t*t*(1-t)*(1-t);
  //      long double a = evaluator(t);
  //      long double b = evaluator.getDer1();
  //      long double c = (3*h*h*h*h-1)/(2*s*s)*b;//evaluator.getDer2();
  //      long double d = (3*h*h*h*h-1)/(2*s*s)*getPhi(t);
  //      if(fabs(c-d) > 5e-4)
  //      std::cout << "t=" << t << ", " << c << ", " << d << ", " << fabs(c-d) << std::endl;
  //  }
  //h/s


  GMlib::PArc<float>* pcc = new GMlib::PArc<float>(1.0f,0.4f,0,1.0f);
    pcc->toggleDefaultVisualizer();
    pcc->setColor(GMlib::GMcolor::blue());

    auto pcc_vis_d = new GMlib::PCurveDerivativesVisualizer<float,3>();
    pcc_vis_d->setDerivative(1);
    pcc->insertVisualizer(pcc_vis_d);

    pcc_vis_d = new GMlib::PCurveDerivativesVisualizer<float,3>();
    pcc_vis_d->setDerivative(2);
    pcc_vis_d->setColor(GMlib::GMcolor::plum());
    pcc->insertVisualizer(pcc_vis_d);

    pcc->sample(10,2);
    pcc->translate(GMlib::Vector<float,3>(0,-7,0));
    scenario->scene()->insert(pcc);

    DVector<Vector<float,3>>  pcc_v = pcc->evaluate(0.0f, 3);
    std::cout << "eval:" << pcc_v << std::endl;

  GMlib::PBezierCurve<float>* pbc = new GMlib::PBezierCurve<float>(pcc_v);
  pbc->toggleDefaultVisualizer();
  pbc->setColor(GMlib::GMcolor::red());
  pbc->showSelectors(0.2f);
  pbc->sample(200,0);
    pcc->translate(GMlib::Vector<float,3>(0,0,0.01f));
  scenario->scene()->insert(pbc);

  GMlib::Point<float,2>  p1(0,2), p2(0,0), p3(2,0);
  GMlib::Point<float,2>  p = 0.5*(p1+p2);
  GMlib::Vector<float,2> d = (p2-p1).getNormal();
  GMlib::Vector<float,2> a = p-p1;
  GMlib::Vector<float,2> b = p-p3;

  float x = 0.5*(b*b-a*a)/((p3-p1)*d);
  GMlib::Point<float,2> c = p + x*d;
  float r = (c-p1).getLength();

  GMlib::Vector<float,2> d1 = p1-c;
  GMlib::Vector<float,2> d2 = p2-c;
  GMlib::Vector<float,2> d3 = p3-c;
  GMlib::Angle ang1 = acos((d1*d2)/(d1.getLength()*d2.getLength()));
  GMlib::Angle ang2 = acos((d2*d3)/(d2.getLength()*d3.getLength()));
  std::cout << "Vinkel 1 er: " << ang1.getDeg() << std::endl;
  std::cout << "Vinkel 2 er: " << ang2.getDeg() << std::endl;
  std::cout << "Radien er: " << r << std::endl;
  std::cout << "Senterpunktetl er: " << c << std::endl;


  GMlib::PCircle<float>* cuci2 = new GMlib::PCircle<float>(3.0f, 3.0f);
  cuci2->toggleDefaultVisualizer();
  cuci2->setColor(GMlib::GMcolor::cyan());
  cuci2->sample(60,0);
  //   cuci2->translate(Vector<float,3>(5,0,5));
  scenario->scene()->insert(cuci2);


  GMlib::DVector<GMlib::Vector<float,3>>  rpt(6);
  rpt[0] = {0,0,0};
  rpt[1] = {2,-6,0};
  rpt[2] = {4,0,0};
  rpt[3] = {7,-3,0};
  rpt[4] = {8,0,0};
  rpt[5] = {10,-6,0};
  GMlib::DVector<float>  wrpt(6);
  wrpt[0] = 1;
  wrpt[1] = 1;
  wrpt[2] = 1;
  wrpt[3] = 1;
  wrpt[4] = 1;
  wrpt[5] = 1;


  GMlib::DVector<GMlib::Vector<float,3>> rpg = cuci2->evaluate(1.4f,5);

  auto sptst = new GMlib::PSphere<float>(0.1f);
  sptst->toggleDefaultVisualizer();
  sptst->sample(10,10,1,1);
  sptst->translate(rpg[0]);
  scenario->scene()->insert(sptst);

  sptst = new GMlib::PSphere<float>(0.1f);
  sptst->toggleDefaultVisualizer();
  sptst->sample(10,10,1,1);
  sptst->translate((*cuci2)(0));
  scenario->scene()->insert(sptst);

  sptst = new GMlib::PSphere<float>(0.1f);
  sptst->toggleDefaultVisualizer();
  sptst->sample(10,10,1,1);
  sptst->translate((*cuci2)(3));
  scenario->scene()->insert(sptst);

  std::cout << "g(0) = " << rpg[0] << std::endl;

  auto rpbc = new GMlib::PRBezierCurve<float>(rpg, wrpt, 0, 1.4f, 3);
  rpbc->toggleDefaultVisualizer();
  rpbc->setColor(GMlib::GMcolor::red());
  rpbc->showSelectors(0.2f);
  rpbc->sample(30,0);
  rpbc->translate(GMlib::Vector<float,3>(0,-5,0));
  scenario->scene()->insert(rpbc);

  auto rpbc2 = new GMlib::PBezierCurve<float>(rpg, 0, 1.4f, 3);
  rpbc2->toggleDefaultVisualizer();
  rpbc2->setColor(GMlib::GMcolor::gold());
  rpbc2->showSelectors(0.2f);
  rpbc2->sample(30,0);
  rpbc2->translate(GMlib::Vector<float,3>(0,-5,0));
  scenario->scene()->insert(rpbc2);
  std::cout << "  Bez: " << rpbc2->getControlPoints() << std::endl;

  wrpt[2] = 0.3f;
  rpbc = new GMlib::PRBezierCurve<float>(rpg,wrpt,0,1.4f,3);
  rpbc->toggleDefaultVisualizer();
  rpbc->setColor(GMlib::GMcolor::blue());
  rpbc->showSelectors(0.2f);
  rpbc->sample(30,0);
  rpbc->translate(GMlib::Vector<float,3>(0,5.0f,0));
  scenario->scene()->insert(rpbc);

  wrpt[2] = 10;
  rpbc = new GMlib::PRBezierCurve<float>(rpg,wrpt,0,1.4f,3);
  rpbc->toggleDefaultVisualizer();
  rpbc->setColor(GMlib::GMcolor::brown());
  rpbc->showSelectors(0.2f);
  rpbc->sample(30,0);
  rpbc->translate(GMlib::Vector<float,3>(0,5.0f,0));
  scenario->scene()->insert(rpbc);



  /*************************************************************************
     * Eksempeler - gradsøkning                                              *
     *************************************************************************/

  // GMlib::DVector< GMlib::Vector<float,3> > c110(10);
  // c110[0] ={0,0,0}; c110[1] = {0,1,0};
  // c110[2] ={1,1,0}; c110[3] = {1,0,0};
  // c110[4] ={2,0,0}; c110[5] = {2,1,0};
  // c110[6] ={3,1,0}; c110[7] = {3,0,0};
  // c110[8] ={4,0,0}; c110[9] = {4,1,0};

  // DVector<float> t1(14);
  // t1[0] = t1[1] = t1[2] = t1[3] = 0;
  // t1[4] = 1.08f; t1[5] = 2; t1[6] = 2.8f; t1[7] = 4; t1[8] = 5.1f; t1[9] = 6.5f;
  // t1[10] = t1[11] = t1[12] = t1[13] = 7;
  //   t1[4] = 1; t1[5] = 2; t1[6] = 3; t1[7] = 4; t1[8] = 5; t1[9] = 6;
  //   t1[10] = t1[11] = t1[12] = t1[13] = 7;

  //   GMlib::PBSplineCurve<float>* cusp = new GMlib::PBSplineCurve<float>(c110, t1, 3);
  //   cusp->toggleDefaultVisualizer();
  //   cusp->setLineWidth(4);
  //   cusp->raiseDegree();
  //   cusp->sample(200,0);
  //   cusp->showSelectors(0.2f,true, GMlib::GMmaterial::blackPlastic(),GMlib::GMcolor::green());
  //   this->scene()->insert(cusp);

  //   GMlib::DVector< GMlib::Vector<float,3> > c111(17);
  //   DVector<float> t2(22);


  //   t2[0]  = t2[1]  = t2[2] = t2[3] = t2[4] = t1[0];
  //   t2[5]  = t2[6]  = t1[4];
  //   t2[7]  = t2[8]  = t1[5];
  //   t2[9]  = t2[10] = t1[6];
  //   t2[11] = t2[12] = t1[7];
  //   t2[13] = t2[14] = t1[8];
  //   t2[15] = t2[16] = t1[9];
  //   t2[17] = t2[18] = t2[19] = t2[20] = t2[21] = t1[13];
  ////   t2[7]  = t2[8]  = t1[5];
  //   t2[9]  = t2[10] = t1[6];
  //   t2[11] = t2[12] = t1[7];
  //   t2[13] = t2[14] = t1[8];
  //   t2[15] = t2[16] = t1[9];
  //   t2[17] = t2[18] = t2[19] = t2[20] = t2[21] = t1[13];


  //   for(int i=0,j=0; i<17; i+=2,j++){
  //     if(i<17){
  //       double x = (getW(t1,t1[j+2],j+1,3) + getW(t1,t1[j+3],j+1,3))/2;
  //       c111[i] = (1-x)*c110[j] + x*c110[j+1];
  //     } else {
  //       double x = (getW(t1,t1[j+2+1],j+1+1,3) + getW(t1,t1[j+3+1],j+1+1,3))/2;
  //       c111[i+1] = (1-x)*c110[j+1] + x*c110[j+2];
  //     }
  //   }

  //   for(int i=0; i<8; i++) {
  //     int j= 1;//i<3 ? 1: 0;
  //     double x = getW(t1,t1[i+3],i+1,3);
  //     double y = getW(t1,t1[i+3],i+2,3);
  //     c111[2*i+j] = ((1-x)*c110[i] + (3+x-y)*c110[i+1] + y*c110[i+2])/4;
  //   }

  //   auto cusp2 = new GMlib::PBSplineCurve<float>(c111, t2, 4);
  //   cusp2->toggleDefaultVisualizer();
  //   cusp2->setLineWidth(4);
  //   cusp2->setColor(GMlib::GMcolor::blue());
  //   cusp2->sample(300,0);
  //   cusp2->showSelectors(0.1f,true, GMlib::GMmaterial::brass(),GMlib::GMcolor::gold());
  //   this->scene()->insert(cusp2);

  //   std::cout << "Skjot vector:" << t2 << std::endl;
  //   std::cout << "DE-Kontroll punkt:" << c111 << std::endl;

  //   GMlib::DVector< GMlib::Vector<float,3> > q1(16);
  //   for(int i=0; i<8; i++) {
  //     double x = (1-getW(t1,t1[i+3],i+1,3))/2;
  //     q1[2*i]   =     x*c110[i]   + (1-x)*c110[i+1];
  //     x = getW(t1,t1[i+3],i+2,3)/2;
  //     q1[2*i+1] = (1-x)*c110[i+1] +     x*c110[i+2];
  //   }
  //   for(int i=0; i<q1.getDim(); i++) {
  //     auto sptst = new GMlib::PSphere<float>(0.05f);
  //     sptst->toggleDefaultVisualizer();
  //     sptst->sample(8,8,1,1);
  //     sptst->translate(q1[i]);
  //     this->scene()->insert(sptst);
  //   }
  //   std::cout << "Q - punktene:" << q1 << std::endl;


  //   for(int i=1; i<t1.getDim(); i++)
  //     if(t1[i]>t1[i-1] && t1[i]< t1.back()) {
  //       auto sptst = new GMlib::PSphere<float>(0.03f);
  //       sptst->toggleDefaultVisualizer();
  //       sptst->sample(8,8,1,1);
  //       sptst->translate(cusp2->getPosition(t1[i]));
  //       this->scene()->insert(sptst);
  //     }


  //   auto sumq = new GMlib::PBSplineCurve<float>(*cusp, t2, 4, 50);
  //   sumq->toggleDefaultVisualizer();
  //   sumq->setColor(GMlib::GMcolor::gold());
  //   sumq->sample(300,0);
  //   sumq->showSelectors(0.12f,true, GMlib::GMcolor::navy(),GMlib::GMcolor::plum());
  //   this->scene()->insert(sumq);
  //   std::cout << "MQ-Kontroll punkt:" << sumq->getControlPoints()<<std::endl;



  //   auto erbcu0 = new GMlib::PERBSCurve<float>(cusp, 5);
  //   erbcu0->toggleDefaultVisualizer();
  //   erbcu0->setColor(GMlib::GMcolor::blue());
  //   erbcu0->sample(100,0);
  //   erbcu0->translate(GMlib::Vector<float,3>(0,-7,0));
  //   this->scene()->insert(erbcu0);


  //***************************************************
  // Bruker lokale subkurver --  OK!!

  //   std::ifstream inn2B_Spl("data/data32.txt");
  //   GMlib::PBSplineCurve<float>* cusp1 = new GMlib::PBSplineCurve<float>(inn2B_Spl,1);
  //   inn2B_Spl.close();

  //   cusp1->toggleDefaultVisualizer();
  //   cusp1->setPartitionCriterion(2);
  //   cusp1->setClosed(true);
  //   cusp1->setLineWidth(4);
  //   cusp1->sample(100,0);
  //   cusp1->showSelectors(0.5);
  //   this->scene()->insert(cusp1);



  /* auto cusp1 = new GMlib::PLogSpiral<float>(1,0.2f,0,0,2);
   cusp1->toggleDefaultVisualizer();
   cusp1->setLineWidth(5);
   cusp1->sample(100,0);
   cusp1->showSelectors(0.5);
   this->scene()->insert(cusp1);
*/


  //  GMlib::DVector<GMlib::Vector<float,3>> pc_vec(5);
  //  pc_vec[0] = {0,0,0};
  //  pc_vec[1] = {1,0,0};
  //  pc_vec[2] = {1,1,0};
  //  pc_vec[3] = {2,1,0};
  //  pc_vec[4] = {3,0,0};


  //   GMlib::PBezierCurve<float>* pbc = new GMlib::PBezierCurve<float>(pc_vec);
  //   pbc->toggleDefaultVisualizer();
  //   pbc->setColor(GMlib::GMcolor::red());
  //   pbc->showSelectors(0.2f);
  //   pbc->sample(200,0);
  //   this->scene()->insert(pbc);


  /*
   GMlib::DVector<GMlib::Vector<float,3>> bz_v1(3);
   bz_v1[0] = {0, 55.92f, 0};       bz_v1[1] = {26.3f, 66.38f, 0};   bz_v1[2] = {55.34f, 56.09f, 0};
   GMlib::DVector<GMlib::Vector<float,3>> bz_v2(3);
   bz_v2[0] = {22.77f, 27.77f, 0};  bz_v2[1] = {56.08f, 10.93f, 0};  bz_v2[2] = {117.12f, 14.85f, 0};
   GMlib::DVector<GMlib::Vector<float,3>> bz_v3(3);
   bz_v3[0] = {54.88f, 38.34f, 0};  bz_v3[1] = {109.54f, 57.94f, 0}; bz_v3[2] = {139.28f, 46.72f, 0};
   GMlib::DVector<GMlib::Vector<float,3>> bz_v4(3);
   bz_v4[0] = {115.06f, 25.01f, 0}; bz_v4[1] = {151.07f, 0, 0};      bz_v4[2] = {185.76f, 40.37f, 0};
   bz_v1[0] *= 0.1; bz_v1[1] *= 0.1; bz_v1[2] *= 0.1;
   bz_v2[0] *= 0.1; bz_v2[1] *= 0.1; bz_v2[2] *= 0.1;
   bz_v3[0] *= 0.1; bz_v3[1] *= 0.1; bz_v3[2] *= 0.1;
   bz_v4[0] *= 0.1; bz_v4[1] *= 0.1; bz_v4[2] *= 0.1;

   DVector<PCurve<float,3>*> local_c(4);
   local_c[0] = new GMlib::PBezierCurve<float>(bz_v1);
   local_c[1] = new GMlib::PBezierCurve<float>(bz_v2);
   local_c[2] = new GMlib::PBezierCurve<float>(bz_v3);
   local_c[3] = new GMlib::PBezierCurve<float>(bz_v4);
//   local_c[0]->toggleDefaultVisualizer(); local_c[0]->sample( 30,0 ); this->scene()->insert(local_c[0]);
//   local_c[1]->toggleDefaultVisualizer(); local_c[1]->sample( 30,0 ); this->scene()->insert(local_c[1]);
//   local_c[2]->toggleDefaultVisualizer(); local_c[2]->sample( 30,0 ); this->scene()->insert(local_c[2]);
//   local_c[3]->toggleDefaultVisualizer(); local_c[3]->sample( 30,0 ); this->scene()->insert(local_c[3]);

   auto erbcu1 = new GMlib::PERBSCurve<float>(local_c);
   erbcu1->toggleDefaultVisualizer();
   erbcu1->setColor(GMlib::GMcolor::red());
   erbcu1->setLineWidth(5);
   erbcu1->sample(100,0);
   erbcu1->translate(GMlib::Vector<float,3>(-15.0f,0,0));
   this->scene()->insert(erbcu1);
//   pbc->translate(GMlib::Vector<float,3>(-3,0,0));
*/




  //***************************************************
  // Bruker lokale Bezierkurver --  OK!!

  //   GMlib::PCircle<float>* cuci1 = new GMlib::PCircle<float>(3.0f, 3.0f);
  //   cuci1->toggleDefaultVisualizer();
  //   cuci1->setColor(GMlib::GMcolor::red());
  //   cuci1->sample(100,0);
  ////   cuci1->translate(Vector<float,3>(-15,0,10));
  //   this->scene()->insert(cuci1);

  //   auto erbcu2 = new GMlib::PERBSCurve<float>(cuci1, 3);
  //   erbcu2->toggleDefaultVisualizer();
  //   erbcu2->setColor(GMlib::GMcolor::blue());
  //   erbcu2->sample(100,0);
  //   this->scene()->insert(erbcu2);

  //   GMlib::DVector<GMlib::PCurve<float,3>*> plo=erbcu2->getLocalCurves();
  //   for(int i=0; i< plo.getDim(); i++) {

  //     plo[i]->translate(0.5*plo[i]->getPos());
  //   }
  //   erbcu2->translate(Vector<float,3>(3.5f,0,0));
  //   erbcu2->rotate(GMlib::Angle(-30),Vector<float,3>(0,0,1));
  //   cuci1->translate(Vector<float,3>(-3.5f,0,0));


  //*******************************************************************
  // Bruker lokale sirkelbuer  --  OK!!


/*
   auto erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 6);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::red());
   erbcu3->setLineWidth(5);
   auto cpe  = erbcu3->getPos();
   auto lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->translate(0.5*(cpe - lcu6[0]->getPos()));
   lcu6[2]->translate(0.5*(cpe - lcu6[2]->getPos()));
   lcu6[4]->translate(0.5*(cpe - lcu6[4]->getPos()));
   erbcu3->sample(401,0);
//   erbcu3->translate(Vector<float,3>(7,0,0));
//   this->scene()->insert(erbcu3);

   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 6);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::red());
   erbcu3->setLineWidth(5);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->translate(1.0*(cpe - lcu6[0]->getPos()));
   lcu6[2]->translate(1.0*(cpe - lcu6[2]->getPos()));
   lcu6[4]->translate(1.0*(cpe - lcu6[4]->getPos()));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(7,0,0));
//   this->scene()->insert(erbcu3);

   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 6);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::red());
   erbcu3->setLineWidth(5);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->translate(2*(cpe - lcu6[0]->getPos()));
   lcu6[2]->translate(2*(cpe - lcu6[2]->getPos()));
   lcu6[4]->translate(2*(cpe - lcu6[4]->getPos()));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(14,0,0));
//   this->scene()->insert(erbcu3);

   // ****************************************************



   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 8);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::blue());
   erbcu3->setLineWidth(5);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->translate(0.5*(cpe - lcu6[0]->getPos()));
   lcu6[2]->translate(0.5*(cpe - lcu6[2]->getPos()));
   lcu6[4]->translate(0.5*(cpe - lcu6[4]->getPos()));
   lcu6[6]->translate(0.5*(cpe - lcu6[6]->getPos()));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(0,-6,0));
//   this->scene()->insert(erbcu3);

   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 8);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::blue());
   erbcu3->setLineWidth(5);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->translate(1.0*(cpe - lcu6[0]->getPos()));
   lcu6[2]->translate(1.0*(cpe - lcu6[2]->getPos()));
   lcu6[4]->translate(1.0*(cpe - lcu6[4]->getPos()));
   lcu6[6]->translate(1.0*(cpe - lcu6[6]->getPos()));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(7,-6,0));
//   this->scene()->insert(erbcu3);

   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 8);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::blue());
   erbcu3->setLineWidth(5);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->translate(2*(cpe - lcu6[0]->getPos()));
   lcu6[2]->translate(2*(cpe - lcu6[2]->getPos()));
   lcu6[4]->translate(2*(cpe - lcu6[4]->getPos()));
   lcu6[6]->translate(2*(cpe - lcu6[6]->getPos()));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(14,-6,0));
//   this->scene()->insert(erbcu3);

   // ********************************************************

   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 4);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::green());
   erbcu3->setLineWidth(5);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->rotate(Angle(30), Vector<float,3>(0,0,-1));
   lcu6[1]->rotate(Angle(30), Vector<float,3>(1,0,0));
   lcu6[2]->rotate(Angle(30), Vector<float,3>(-1,0,0));
   lcu6[3]->rotate(Angle(30), Vector<float,3>(0,0,1));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(0,6,0));
//   this->scene()->insert(erbcu3);

   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 4);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::green());
   erbcu3->setLineWidth(5);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->rotate(Angle(60), Vector<float,3>(0,0,1));
   lcu6[1]->rotate(Angle(60), Vector<float,3>(-1,0,0));
   lcu6[2]->rotate(Angle(60), Vector<float,3>(0,0,-1));
   lcu6[3]->rotate(Angle(60), Vector<float,3>(1,0,0));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(7,6,0));
//   this->scene()->insert(erbcu3);

   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 12);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::green());
   erbcu3->setLineWidth(10);
   cpe  = erbcu3->getPos();
   lcu6 = erbcu3->getLocalCurves();
   lcu6[0]->translate(-0.3*(cpe - lcu6[0]->getPos()));
   lcu6[0]->rotate(Angle(-90), Vector<float,3>(0,0,1));

   lcu6[9]->translate(-0.3*(cpe - lcu6[9]->getPos()));

//   lcu6[1]->rotate(Angle(90), Vector<float,3>(-1,0,0));
//   lcu6[2]->rotate(Angle(30), Vector<float,3>(0,1,0));
//   lcu6[3]->rotate(Angle(190), Vector<float,3>(-1,0,0));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(0,0,0));
//   this->scene()->insert(erbcu3);


   erbcu3 = new GMlib::PERBSCurve<float>(cuci2, 5);
   erbcu3->toggleDefaultVisualizer();
   erbcu3->setColor(GMlib::GMcolor::blue());
   erbcu3->setLineWidth(10);
   cpe  = erbcu3->getPos();
   auto lcu1 = erbcu3->getLocalCurves();
//   lcu1[0]->rotate(Angle(10), Vector<float,3>(0,1,0));
//   lcu1[1]->rotate(Angle(20), Vector<float,3>(0,-1,0));
//   lcu1[2]->rotate(Angle(20), Vector<float,3>(0,1,0));
   lcu1[0]->translate(Vector<float,3>(8,0,0));
//   lcu6[2]->rotate(Angle(30), Vector<float,3>(0,1,0));
//   lcu6[3]->rotate(Angle(190), Vector<float,3>(-1,0,0));
   erbcu3->sample(401,0);
   erbcu3->translate(Vector<float,3>(0,0,0));
//   this->scene()->insert(erbcu3);

*/



  //    auto sub_bez = new GMlib::PSubSurf<float>(pbz, 0.1f, 0.9f, 0.1f, 0.9f);

  //    sub_bez->toggleDefaultVisualizer();
  //    sub_bez->sample(80,80,1,1);
  ////    sub_bez->translate(GMlib::Vector<float,3>(0,5,0));
  //    this->scene()->insert(sub_bez);



  // *****************************************************************************
  //  Test på subtriangler og ERBS-triangler
  // *****************************************************************************


  // float p1 = 1.2;
  // auto pbs = new PBlendSplineSurfM<float>(su_nr, 3, 3); // 7 - 16, se spesielt  9 og 15
  // pbs->toggleDefaultVisualizer();
  // // auto* n_viz = new GMlib::PSurfNormalsVisualizer<float,3>;
  // // pbs->insertVisualizer(n_viz);
  // pbs->sample(30,30,1,1);
  // //    pbs->removeParLinePartial(2, 2, 4, false);
  // //    pbs->makeKnotMultiple(2, 2, 4, false);
  // scenario->scene()->insert(pbs);

  //   auto su10a = new PSphere<float>(0.06f);
  //   su10a->toggleDefaultVisualizer();
  //   su10a->sample(6,6,1,1);
  //   su10a->translate((*su9)(0,p1));
  //   this->scene()->insert(su10a);

  //   Vector<Point<float,2>,4> pt_a = {{0,0},{p1,0},{0,p1},{p1,p1}};
  //   Vector<Point<float,2>,3> pt_b = {{0,-0.2f},{2,-0.2f},{1,1}};

  //   auto* tra1 = new PSubTriangle<float>(su9, pt_a);
  //   tra1->toggleDefaultVisualizer();
  //   // auto* nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
  //   // tra1->insertVisualizer(nor_vis0);
  //   tra1->replot(6,1);
  //   this->scene()->insert(tra1);

  //   tra1 = new PSubTriangle<float>(su9, pt_a);
  //   tra1->toggleDefaultVisualizer();
  //   tra1->setMaterial(GMlib::GMmaterial::polishedGreen());
  //   tra1->translate(GMlib::Vector<float,3>(0.6f,0,0.0f));
  //   //  auto nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
  //   //  trat->insertVisualizer(nor_vis0);
  //   tra1->replot(10,1);
  //   this->scene()->insert(tra1);



  //  for(int i=0; i<5; i++){
  //    for(int j=0; j<(5-i); j++){
  //      float w = i/4.0f;
  //      float u = 4-i == 0 ? 0 : (1 - w)* j/(4.0f-i);
  //      float v = 1-u-w;
  //      std::cout << "(u,v,w) = (" << u << ", " << v << ", " << w << ")" << std::endl;
  //      DVector<Point<float,3>> p_0 = tra1->evaluateParent(u,v,0);
  //      auto sp = new PSphere<float>(0.06f);
  //      sp->toggleDefaultVisualizer();
  //      sp->translate(p_0[0]);
  //      sp->sample(12,12,1,1);
  //      if(v==1.0f)  sp->setMaterial(GMlib::GMmaterial::polishedGreen());
  //      else if(u==1.0f)  sp->setMaterial(GMlib::GMmaterial::polishedRed());
  //      else if(u<0.01f && v<0.01f)  sp->setMaterial(GMlib::GMmaterial::polishedSilver());
  //      else sp->setMaterial(GMlib::GMmaterial::polishedGold());
  //      this->scene()->insert(sp);
  //    }
  //  }

  //  auto* tra2 = new PSubTriangle<float>(su9, pt_a);
  // // tra2->translate(GMlib::Vector<float,3>(0.6f,0.0f,0.0f));

  //  auto* tra3 = new PSubTriangle<float>(su9, pt_a);
  // //  tra3->translate(GMlib::Vector<float,3>(-0.3f,0,-0.2f));
  // //  this->scene()->insert(tra1);

  //  auto peta = new PBlendTriangle<float>(tra1, tra2, tra3);
  //  peta->toggleDefaultVisualizer();
  //  peta->setMaterial(GMlib::GMmaterial::polishedRed());
  //  auto nor_vis = new GMlib::PTriangleNormalsVisualizer<float,3>;
  //  peta->insertVisualizer(nor_vis);
  //  peta->replot(10,1);
  //  this->scene()->insert(peta);


  //****************************************************************************

  //  auto sp_b = new CylinderBlend<float>(su7);
  //  auto sp_b = new SphereBlend<float>(su9);
  //  this->scene()->insert(sp_b);



  //  DMatrix<Point<float,2>> pt_sp(3,5);
  //  pt_sp[0][0] = {su9->getParStartU(),                             su9->getParStartV()};
  //  pt_sp[0][1] = {su9->getParStartU()+su9->getParDeltaU()/4,       su9->getParStartV()};
  //  pt_sp[0][2] = {su9->getParStartU()+su9->getParDeltaU()/2,       su9->getParStartV()};
  //  pt_sp[0][3] = {su9->getParStartU()+su9->getParDeltaU()*(3.0f/4),su9->getParStartV()};
  //  pt_sp[0][4] = {su9->getParEndU(),                               su9->getParStartV()};

  //  pt_sp[1][0] = {su9->getParStartU(),                             su9->getParStartV()+su9->getParDeltaV()/2};
  //  pt_sp[1][1] = {su9->getParStartU()+su9->getParDeltaU()/4,       su9->getParStartV()+su9->getParDeltaV()/2};
  //  pt_sp[1][2] = {su9->getParStartU()+su9->getParDeltaU()/2,       su9->getParStartV()+su9->getParDeltaV()/2};
  //  pt_sp[1][3] = {su9->getParStartU()+su9->getParDeltaU()*(3.0f/4),su9->getParStartV()+su9->getParDeltaV()/2};
  //  pt_sp[1][4] = {su9->getParEndU(),                               su9->getParStartV()+su9->getParDeltaV()/2};

  //  pt_sp[2][0] = {su9->getParStartU(),                             su9->getParEndV()};
  //  pt_sp[2][1] = {su9->getParStartU()+su9->getParDeltaU()/4,       su9->getParEndV()};
  //  pt_sp[2][2] = {su9->getParStartU()+su9->getParDeltaU()/2,       su9->getParEndV()};
  //  pt_sp[2][3] = {su9->getParStartU()+su9->getParDeltaU()*(3.0f/4),su9->getParEndV()};
  //  pt_sp[2][4] = {su9->getParEndU(),                               su9->getParEndV()};


  //  Vector<int,4> vi4;
  //  Vector<Point<float,2>,10> pt_s;
  //  pt_s[0] = pt_sp[1][0];
  //  pt_s[1] = pt_sp[1][1];
  //  pt_s[2] = pt_sp[1][2];
  //  pt_s[3] = pt_sp[1][3];
  //  pt_s[4] = pt_sp[1][4];
  //  pt_s[5] = pt_sp[2][0];
  //  pt_s[6] = pt_sp[2][1];
  //  pt_s[7] = pt_sp[2][2];
  //  pt_s[8] = pt_sp[2][3];
  //  pt_s[9] = pt_sp[2][4];
  //  auto str10 = new SphereVertex<float>(su9, pt_s, vi4, true);
  //  str10->translate(Vector<float,3>(0,0,1.3f));
  //  this->scene()->insert(str10);

  //  pt_s[0] = pt_sp[1][4];
  //  pt_s[1] = pt_sp[1][3];
  //  pt_s[2] = pt_sp[1][2];
  //  pt_s[3] = pt_sp[1][1];
  //  pt_s[4] = pt_sp[1][0];
  //  pt_s[5] = pt_sp[0][4];
  //  pt_s[6] = pt_sp[0][3];
  //  pt_s[7] = pt_sp[0][2];
  //  pt_s[8] = pt_sp[0][1];
  //  pt_s[9] = pt_sp[0][0];
  //  auto str11 = new SphereVertex<float>(su9, pt_s, vi4, true);
  //  str11->translate(Vector<float,3>(0,0,-1.3f));
  //  this->scene()->insert(str11);


  //  pt_s[0] = pt_sp[0][0];
  //  pt_s[1] = pt_sp[0][1];
  //  pt_s[2] = pt_sp[0][2];
  //  pt_s[3] = pt_sp[1][0];
  //  pt_s[4] = pt_sp[1][1];
  //  pt_s[5] = pt_sp[1][2];
  //  pt_s[6] = pt_sp[2][0];
  //  pt_s[7] = pt_sp[2][1];
  //  pt_s[8] = pt_sp[2][2];
  //  pt_s[9] = pt_sp[0][0];
  //  auto str12 = new SphereVertex<float>(su9, pt_s, vi4, false);
  //  str12->translate(Vector<float,3>(0,1.3f,0));
  //  this->scene()->insert(str12);

  //  pt_s[0] = pt_sp[0][1];
  //  pt_s[1] = pt_sp[0][2];
  //  pt_s[2] = pt_sp[0][3];
  //  pt_s[3] = pt_sp[1][1];
  //  pt_s[4] = pt_sp[1][2];
  //  pt_s[5] = pt_sp[1][3];
  //  pt_s[6] = pt_sp[2][1];
  //  pt_s[7] = pt_sp[2][2];
  //  pt_s[8] = pt_sp[2][3];
  //  pt_s[9] = pt_sp[0][0];
  //  auto str13 = new SphereVertex<float>(su9, pt_s, vi4, false);
  //  str13->translate(Vector<float,3>(-1.3f,0,0));
  //  this->scene()->insert(str13);

  //  pt_s[0] = pt_sp[0][2];
  //  pt_s[1] = pt_sp[0][3];
  //  pt_s[2] = pt_sp[0][4];
  //  pt_s[3] = pt_sp[1][2];
  //  pt_s[4] = pt_sp[1][3];
  //  pt_s[5] = pt_sp[1][4];
  //  pt_s[6] = pt_sp[2][2];
  //  pt_s[7] = pt_sp[2][3];
  //  pt_s[8] = pt_sp[2][4];
  //  pt_s[9] = pt_sp[0][0];
  //  auto str14 = new SphereVertex<float>(su9, pt_s, vi4, false);
  //  str14->translate(Vector<float,3>(0,-1.3f,0));
  //  this->scene()->insert(str14);

  //  pt_s[0] = pt_sp[0][3];
  //  pt_s[1] = pt_sp[0][4];
  //  pt_s[2] = pt_sp[0][1];
  //  pt_s[3] = pt_sp[1][3];
  //  pt_s[4] = pt_sp[1][4];
  //  pt_s[5] = pt_sp[1][1];
  //  pt_s[6] = pt_sp[2][3];
  //  pt_s[7] = pt_sp[2][4];
  //  pt_s[8] = pt_sp[2][1];
  //  pt_s[9] = pt_sp[0][1];
  //  auto str15 = new SphereVertex<float>(su9, pt_s, vi4, false);
  //  str15->translate(Vector<float,3>(1.3f,0,0));
  //  this->scene()->insert(str15);

  //  Vector<Point<float,2>,4> cpt;
  //  cpt[0] = pt_sp[1][0];
  //  cpt[1] = pt_sp[1][1];
  //  cpt[2] = pt_sp[2][0];
  //  cpt[3] = pt_sp[2][1];
  //  auto str9 = new PSubTriangle<float>(su9,cpt,1);
  //  str9->toggleDefaultVisualizer();
  //  auto* n_viz = new GMlib::PTriangleNormalsVisualizer<float,3>;
  //  n_viz->edgeOnly(true);
  //  str9->insertVisualizer(n_viz);
  //  str9->replot(20,1);
  //  this->scene()->insert(str9);

  //  cpt[0] = pt_sp[1][1];
  //  cpt[1] = pt_sp[1][2];
  //  cpt[2] = pt_sp[2][1];
  //  cpt[3] = pt_sp[2][2];
  //  str9 = new PSubTriangle<float>(su9,cpt,1);
  //  str9->toggleDefaultVisualizer();
  //  str9->replot(20,1);
  //  this->scene()->insert(str9);

  //  cpt[0] = pt_sp[1][2];
  //  cpt[1] = pt_sp[1][3];
  //  cpt[2] = pt_sp[2][2];
  //  cpt[3] = pt_sp[2][3];
  //  str9 = new PSubTriangle<float>(su9,cpt,1);
  //  str9->toggleDefaultVisualizer();
  //  str9->replot(20,1);
  //  this->scene()->insert(str9);

  //  cpt[0] = pt_sp[1][3];
  //  cpt[1] = pt_sp[1][4];
  //  cpt[2] = pt_sp[2][3];
  //  cpt[3] = pt_sp[2][4];
  //  str9 = new PSubTriangle<float>(su9,cpt,1);
  //  str9->toggleDefaultVisualizer();
  //  str9->replot(20,1);
  //  this->scene()->insert(str9);

  //  auto str100 = new PBlendTriangle<float>(str9,str9,str9);
  //  str100->toggleDefaultVisualizer();
  //  str100->replot(20,1);
  //  str100->translate(Vector<float,3>(1,0,0));
  //  this->scene()->insert(str100);






  //    GMlib::DVector< GMlib::Vector<float,3> > c11(8);
  //    c11[0]= GMlib::Vector<float,3>(0,0,0); c11[1]= GMlib::Vector<float,3>(1,1,0);
  //    c11[2]= GMlib::Vector<float,3>(2,0,0); c11[3]= GMlib::Vector<float,3>(3,2,0);
  //    c11[4]= GMlib::Vector<float,3>(4,1,0); c11[5]= GMlib::Vector<float,3>(5,1,0);
  //    c11[6]= GMlib::Vector<float,3>(6,2,0); c11[7]= GMlib::Vector<float,3>(7,0,0);

  //    GMlib::PBSplineCurve<float>* cusp0 = new GMlib::PBSplineCurve<float>(c11, 3, false);
  //    cusp0->toggleDefaultVisualizer();
  //    cusp0->sample(100,1);
  //    cusp0->showSelectors(0.4f);
  //    this->scene()->insert(cusp0);



  //    GMlib::PBSplineCurve<float>* cusp1 = new GMlib::PBSplineCurve<float>(*cir, 3, 4, 30);
  //    cusp1->toggleDefaultVisualizer();
  //    cusp1->sample(100,0);
  //    cusp1->setColor(GMlib::GMcolor::brown());
  //    cusp1->showSelectors(0.2);
  //    this->scene()->insert(cusp1);
}



#endif // EKSAMPEL_10_WORK_H
