#ifndef ERBSCOPY_TEST_H
#define ERBSCOPY_TEST_H

#include <parametrics/surfaces/gmpcylinder.h>
#include <parametrics/surfaces/gmpseashell.h>
#include <parametrics/surfaces/gmptrianguloidtrefoil.h>
#include <parametrics/surfaces/gmpbenthorns.h>
#include <parametrics/surfaces/gmpsphere.h>
#include <parametrics/surfaces/gmpenneperssurface.h>
#include <parametrics/surfaces/gmpplane.h>
#include <parametrics/surfaces/gmpblendsplinesurf.h>

#include <parametrics/visualizers/gmpsurfnormalsvisualizer.h>

#include "../scenario.h"

/***************************************************************************
   *                                                                         *
   * ERBSsurf copy given surface - test   (under work)                       *
   *                                                                         *
   ***************************************************************************/

template<typename T>
void test_ERBSsurf(Scenario* scenario, int ex=1, int nu=3, int nv=3, bool normal=false, GMlib::Vector<float,3> tr_v={0,0,0}) {

    GMlib::PSurf<T,3>* s;

    switch (ex){
    case 1:
        s = new GMlib::PCylinder<T>(1,1,6);
        break;
    case 2:
        s = new GMlib::PSeashell<T>();
        break;
    case 3:
        s = new GMlib::PTrianguloidTrefoil<T>();
        break;
    case 4:
        s = new GMlib::PBentHorns<T>();
        break;
    case 5:
        s = new GMlib::PSphere<T>();
        break;
    case 6:
        s = new GMlib::PEnnepersSurface<T>();
        break;
    case 7:
        s = new GMlib::PPlane<T>({0,0,0},{2,0,0},{0,2,0});
    }

    auto erb = new GMlib::PBlendSplineSurf<T>(s,nu,nv);
    erb->toggleDefaultVisualizer();
    if(normal){
        auto* n_viz = new GMlib::PSurfNormalsVisualizer<T,3>;
        erb->insertVisualizer(n_viz);
    }
    erb->sample(80,80,1,1);
//    erb->translate(tr_v);
    scenario->scene()->insert(erb);
}

#endif // ERBSCOPY_TEST_H
