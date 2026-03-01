/**********************************************************************************
**
** Copyright (C) 1994 Narvik University College
** Contact: GMlib Online Portal at http://episteme.hin.no
**
** This file is part of the Geometric Modeling Library, GMlib.
**
** GMlib is free software: you can redistribute it and/or modify
** it under the terms of the GNU Lesser General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** GMlib is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU Lesser General Public License for more details.
**
** You should have received a copy of the GNU Lesser General Public License
** along with GMlib.  If not, see <http://www.gnu.org/licenses/>.
**
**********************************************************************************/

#ifndef SPHEREBLEND_H
#define SPHEREBLEND_H


#include "subpatch.h"
#include "blendMatTriangle.h"
#include <parametrics/surfaces/gmpsphere.h>
#include <parametrics/curves/gmptriangcurve.h>


namespace GMlib {

  template <typename T>
  class SphereBlend : public SceneObject {
    GM_SCENEOBJECT(SphereBlend)
  public:
    SphereBlend( PSphere<T>* sp);

    virtual ~SphereBlend();

    //***************************************
    //****** Virtual public functions  ******
    //***************************************

  protected:

    PSphere<T>*                          _surf;
    Vector<SubPatch<float>*,6>           _sp;
    Vector<BlendMatTriangle<float,4>*,8> _et;

    // Help functions


  }; // END class PSimpleSurf






  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    SphereBlend<T>::SphereBlend( PSphere<T>* sp) {

      _surf = sp;
      DMatrix<Point<float,2>> pt_sp(3,5);
      pt_sp[0][0] = {sp->getParStartU(),                            sp->getParStartV()};
      pt_sp[0][1] = {sp->getParStartU()+sp->getParDeltaU()/4,       sp->getParStartV()};
      pt_sp[0][2] = {sp->getParStartU()+sp->getParDeltaU()/2,       sp->getParStartV()};
      pt_sp[0][3] = {sp->getParStartU()+sp->getParDeltaU()*(3.0f/4),sp->getParStartV()};
      pt_sp[0][4] = {sp->getParEndU(),                              sp->getParStartV()};

      pt_sp[1][0] = {sp->getParStartU(),                            sp->getParStartV()+sp->getParDeltaV()/2};
      pt_sp[1][1] = {sp->getParStartU()+sp->getParDeltaU()/4,       sp->getParStartV()+sp->getParDeltaV()/2};
      pt_sp[1][2] = {sp->getParStartU()+sp->getParDeltaU()/2,       sp->getParStartV()+sp->getParDeltaV()/2};
      pt_sp[1][3] = {sp->getParStartU()+sp->getParDeltaU()*(3.0f/4),sp->getParStartV()+sp->getParDeltaV()/2};
      pt_sp[1][4] = {sp->getParEndU(),                              sp->getParStartV()+sp->getParDeltaV()/2};

      pt_sp[2][0] = {sp->getParStartU(),                            sp->getParEndV()};
      pt_sp[2][1] = {sp->getParStartU()+sp->getParDeltaU()/4,       sp->getParEndV()};
      pt_sp[2][2] = {sp->getParStartU()+sp->getParDeltaU()/2,       sp->getParEndV()};
      pt_sp[2][3] = {sp->getParStartU()+sp->getParDeltaU()*(3.0f/4),sp->getParEndV()};
      pt_sp[2][4] = {sp->getParEndU(),                              sp->getParEndV()};



      //***********************************************************************************

      _sp[0] = new SubPatch<T>(sp, pt_sp[2][0]);
//      std::cout << _sp[0]->getMatrix() << std::endl;
      _sp[0]->translate(Vector<float,3>(0, 0, 10.6f));
//      std::cout << _sp[0]->getMatrix() << std::endl;
      _sp[0]->rotate(90, Vector<float,3>(0,0,1));
//      std::cout << _sp[0]->getMatrix() << std::endl;
//      this->insert(_sp[0]);



      _sp[1] = new SubPatch<T>(sp, pt_sp[1][0]);
//      _sp[1]->translate(Vector<float,3>(0.6f, 0, 0));
      _sp[1]->rotate(90, Vector<float,3>(0,-1,0));
//      this->insert(_sp[1]);

      _sp[2] = new SubPatch<T>(sp, pt_sp[1][1]);
//      _sp[2]->translate(Vector<float,3>(0, 0.6f, 0.1));
      _sp[2]->rotate(90, Vector<float,3>(1,0,0));
//      this->insert(_sp[2]);

      _sp[3] = new SubPatch<T>(sp, pt_sp[1][2]);
//      _sp[3]->translate(Vector<float,3>(-0.6f, 0, 0));
      _sp[3]->rotate(90, Vector<float,3>(0,1,0));
//      this->insert(_sp[3]);

      _sp[4] = new SubPatch<T>(sp, pt_sp[1][3]);
//      _sp[4]->translate(Vector<float,3>(0, -0.6f, 0));
      _sp[4]->rotate(90, Vector<float,3>(-1,0,0));
//      this->insert(_sp[4]);



      _sp[5] = new SubPatch<T>(sp, pt_sp[0][0]);
      _sp[5]->translate(Vector<float,3>(0, 0, -10.6f));
      _sp[5]->rotate(90, Vector<float,3>(0,0,1));
//      this->insert(_sp[5]);


//*************************************************************************************

      Vector<Point<T,2>,4>   p = { pt_sp[1][0], pt_sp[1][1], pt_sp[2][0], pt_sp[2][1] };
      Vector<SubPatch<T>*,3> s = { _sp[0],      _sp[2],      _sp[1] };
      _et[0] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[0]->toggleDefaultVisualizer();
      _et[0]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      auto nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[0]->insertVisualizer(nor_vis0);
      _et[0]->replot(30,1);
      this->insert(_et[0]);

//      Point<T,3> p1 = {1,0,0};
//      Point<T,3> p2 = {0,1,0};
//      Point<T,3> p3 = {0,0,1};
//      for(int i=0; i<7; i++) {
//        double r=i/6.0;
//        auto *trcu = new PTriangCurve<float>(_et[0], p1, r*p2+ (1.0-r)*p3);
//        trcu->toggleDefaultVisualizer();
//        trcu->setColor(GMcolor::blue());
//        trcu->sample(20,1);
//        this->insert(trcu);

//        auto *trcu = new PTriangCurve<float>(_et[0], p2, r*p3+ (1.0-r)*p1);
//        trcu->toggleDefaultVisualizer();
//        trcu->setColor(GMcolor::blue());
//        trcu->sample(20,1);
//        this->insert(trcu);

//        trcu = new PTriangCurve<float>(_et[0], p3, r*p1+ (1.0-r)*p2);
//        trcu->toggleDefaultVisualizer();
//        trcu->setColor(GMcolor::blue());
//        trcu->sample(20,1);
//        this->insert(trcu);
//      }


      p = { pt_sp[1][1], pt_sp[1][2], pt_sp[2][1], pt_sp[2][2] };
      s = { _sp[0],      _sp[3],      _sp[2] };
      _et[1] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[1]->toggleDefaultVisualizer();
      _et[1]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[1]->insertVisualizer(nor_vis0);
      _et[1]->replot(30,1);
      this->insert(_et[1]);

      p = { pt_sp[1][2], pt_sp[1][3], pt_sp[2][2], pt_sp[2][3] };
      s = { _sp[0],      _sp[4],      _sp[3] };
      _et[2] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[2]->toggleDefaultVisualizer();
      _et[2]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[2]->insertVisualizer(nor_vis0);
      _et[2]->replot(30,1);
      this->insert(_et[2]);

      p = { pt_sp[1][3], pt_sp[1][4], pt_sp[2][3], pt_sp[2][4] };
      s = { _sp[0],      _sp[1],      _sp[4] };
      _et[3] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[3]->toggleDefaultVisualizer();
      _et[3]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[3]->insertVisualizer(nor_vis0);
      _et[3]->replot(30,1);
      this->insert(_et[3]);

      //*************************************************************************************

      p = { pt_sp[1][4], pt_sp[1][3], pt_sp[0][4], pt_sp[0][3] };
      s = { _sp[5],      _sp[4],      _sp[1] };
      _et[4] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[4]->toggleDefaultVisualizer();
      _et[4]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[4]->insertVisualizer(nor_vis0);
      _et[4]->replot(30,1);
      this->insert(_et[4]);

      p = { pt_sp[1][3], pt_sp[1][2], pt_sp[0][3], pt_sp[0][2] };
      s = { _sp[5],      _sp[3],      _sp[4] };
      _et[5] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[5]->toggleDefaultVisualizer();
      _et[5]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[5]->insertVisualizer(nor_vis0);
      _et[5]->replot(30,1);
      this->insert(_et[5]);

      p = { pt_sp[1][2], pt_sp[1][1], pt_sp[0][2], pt_sp[0][1] };
      s = { _sp[5],      _sp[2],      _sp[3] };
      _et[6] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[6]->toggleDefaultVisualizer();
      _et[6]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[6]->insertVisualizer(nor_vis0);
      _et[6]->replot(30,1);
      this->insert(_et[6]);

      p = { pt_sp[1][1], pt_sp[1][0], pt_sp[0][1], pt_sp[0][0] };
      s = { _sp[5],      _sp[1],      _sp[2] };
      _et[7] = new BlendMatTriangle<float,4>( sp, p, s);
      _et[7]->toggleDefaultVisualizer();
      _et[7]->setMaterial(GMlib::GMmaterial::polishedCopper());
//      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
//      _et[7]->insertVisualizer(nor_vis0);
      _et[7]->replot(30,1);
      this->insert(_et[7]);


      //****************************************************************************



      Point<float,3> ppt(0,0,0);
      this->setSurroundingSphere(Sphere<float,3>(ppt,200.0));
//      this->setVisible(true);
//      this->setCollapsed(true);
    }




    template <typename T>
    SphereBlend<T>::~SphereBlend() {

    }

} // END namespace GMlib

#endif // SPHEREBLEND_H
