#ifndef Examples1_H
#define Examples1_H

#include <parametrics/surfaces/gmpcone.h>
#include <scene/sceneobjects/gmlines.h>
#include <scene/sceneobjects/gmpathtrack.h>
#include <scene/sceneobjects/gmpathtrackarrows.h>

#include "testSurface_1.h"
#include "kameraSim.h"
#include "scenario.h"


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
