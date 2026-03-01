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


#include "SphereVertex.h"
#include <parametrics/triangles/gmpblendtriangle.h>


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

    PSphere<T>*                      _surf;
    Vector<SphereVertex<float>*,6>   _sp;
    Vector<PBlendTriangle<float>*,8> _et;

    // Help functions


    // Virtual function from SceneObject
    void localSimulate(double dt) override;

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



      Vector<int,4> vi4;
      Vector<Point<float,2>,10> pt_s;
      pt_s[0] = pt_sp[1][0];
      pt_s[1] = pt_sp[1][1];
      pt_s[2] = pt_sp[1][2];
      pt_s[3] = pt_sp[1][3];
      pt_s[4] = pt_sp[1][4];
      pt_s[5] = pt_sp[2][0];
      pt_s[6] = pt_sp[2][1];
      pt_s[7] = pt_sp[2][2];
      pt_s[8] = pt_sp[2][3];
      pt_s[9] = pt_sp[2][4];
      _sp[0] = new SphereVertex<float>(sp, pt_s, vi4, true);
     _sp[0]->translate(Vector<float,3>(0,0,1.3f));
//     _sp[0]->rotate(90, Vector<float,3>(0,0,1));
      this->insert(_sp[0]);
//     std::cout << "Navn -0-:" << _sp[0]->getName();
//     for(int i=0; i<4; i++)
//       std::cout << "  -- Sub(" << i << ") = " << _sp[0]->getSub(i)->getName();
//     std::cout << std::endl;
//     for(int i=0; i<4; i++)
//       this->insert(_sp[0]->getSub(i));

      pt_s[0] = pt_sp[1][4];
      pt_s[1] = pt_sp[1][3];
      pt_s[2] = pt_sp[1][2];
      pt_s[3] = pt_sp[1][1];
      pt_s[4] = pt_sp[1][0];
      pt_s[5] = pt_sp[0][4];
      pt_s[6] = pt_sp[0][3];
      pt_s[7] = pt_sp[0][2];
      pt_s[8] = pt_sp[0][1];
      pt_s[9] = pt_sp[0][0];
      _sp[1] = new SphereVertex<float>(sp, pt_s, vi4, true);
//      _sp[1]->translate(Vector<float,3>(0,0,-1.3f));
//      _sp[1]->rotate(90, Vector<float,3>(0,0,1));
//      this->insert(_sp[1]);


      pt_s[0] = pt_sp[0][0];
      pt_s[1] = pt_sp[0][1];
      pt_s[2] = pt_sp[0][2];
      pt_s[3] = pt_sp[1][0];
      pt_s[4] = pt_sp[1][1];
      pt_s[5] = pt_sp[1][2];
      pt_s[6] = pt_sp[2][0];
      pt_s[7] = pt_sp[2][1];
      pt_s[8] = pt_sp[2][2];
      pt_s[9] = pt_sp[0][0];
      _sp[2] = new SphereVertex<float>(sp, pt_s, vi4, false);
//      _sp[2]->translate(Vector<float,3>(0,1.3f,0));
//      this->insert(_sp[2]);

      pt_s[0] = pt_sp[0][1];
      pt_s[1] = pt_sp[0][2];
      pt_s[2] = pt_sp[0][3];
      pt_s[3] = pt_sp[1][1];
      pt_s[4] = pt_sp[1][2];
      pt_s[5] = pt_sp[1][3];
      pt_s[6] = pt_sp[2][1];
      pt_s[7] = pt_sp[2][2];
      pt_s[8] = pt_sp[2][3];
      pt_s[9] = pt_sp[0][0];
      _sp[3] = new SphereVertex<float>(sp, pt_s, vi4, false);
//      _sp[3]->translate(Vector<float,3>(-1.3f,0,0));
//      this->insert(_sp[3]);

      pt_s[0] = pt_sp[0][2];
      pt_s[1] = pt_sp[0][3];
      pt_s[2] = pt_sp[0][4];
      pt_s[3] = pt_sp[1][2];
      pt_s[4] = pt_sp[1][3];
      pt_s[5] = pt_sp[1][4];
      pt_s[6] = pt_sp[2][2];
      pt_s[7] = pt_sp[2][3];
      pt_s[8] = pt_sp[2][4];
      pt_s[9] = pt_sp[0][0];
      _sp[4] = new SphereVertex<float>(sp, pt_s, vi4, false);
//      _sp[4]->translate(Vector<float,3>(0,-1.3f,0));
//      this->insert(_sp[4]);

      pt_s[0] = pt_sp[0][3];
      pt_s[1] = pt_sp[0][4];
      pt_s[2] = pt_sp[0][1];
      pt_s[3] = pt_sp[1][3];
      pt_s[4] = pt_sp[1][4];
      pt_s[5] = pt_sp[1][1];
      pt_s[6] = pt_sp[2][3];
      pt_s[7] = pt_sp[2][4];
      pt_s[8] = pt_sp[2][1];
      pt_s[9] = pt_sp[0][1];
      _sp[5] = new SphereVertex<float>(sp, pt_s, vi4, false);
//      _sp[5]->translate(Vector<float,3>(1.3f,0,0));
//      this->insert(_sp[5]);
/*
//      _et[0] = new PBlendTriangle<T>(_sp[2]->getSub(3), _sp[0]->getSub(0), _sp[5]->getSub(2));
      _et[0] = new PBlendTriangle<T>(_sp[0]->getSub(0), _sp[5]->getSub(2), _sp[2]->getSub(3));
      _et[0]->toggleDefaultVisualizer();
      _et[0]->setMaterial(GMlib::GMmaterial::polishedRed());
      auto nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
      _et[0]->insertVisualizer(nor_vis0);
      _et[0]->replot(20,1);
      this->insert(_et[0]);

//      _et[1] = new PBlendTriangle<T>(_sp[3]->getSub(3), _sp[0]->getSub(1), _sp[2]->getSub(2));
      _et[1] = new PBlendTriangle<T>(_sp[0]->getSub(1), _sp[2]->getSub(2), _sp[3]->getSub(3));
      _et[1]->toggleDefaultVisualizer();
      _et[1]->setMaterial(GMlib::GMmaterial::polishedGreen());
      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
      _et[1]->insertVisualizer(nor_vis0);
      _et[1]->replot(20,1);
      this->insert(_et[1]);

//      _et[2] = new PBlendTriangle<T>(_sp[4]->getSub(3), _sp[0]->getSub(2), _sp[3]->getSub(2));
      _et[2] = new PBlendTriangle<T>(_sp[0]->getSub(2), _sp[3]->getSub(2), _sp[4]->getSub(3));
      _et[2]->toggleDefaultVisualizer();
      _et[2]->setMaterial(GMlib::GMmaterial::polishedCopper());
      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
      _et[2]->insertVisualizer(nor_vis0);
      _et[2]->replot(20,1);
      this->insert(_et[2]);

//      _et[3] = new PBlendTriangle<T>(_sp[5]->getSub(3), _sp[0]->getSub(3), _sp[4]->getSub(2));
      _et[3] = new PBlendTriangle<T>(_sp[0]->getSub(3), _sp[4]->getSub(2), _sp[5]->getSub(3));
      _et[3]->toggleDefaultVisualizer();
      _et[3]->setMaterial(GMlib::GMmaterial::polishedGold());
      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
      _et[3]->insertVisualizer(nor_vis0);
      _et[3]->replot(20,1);
      this->insert(_et[3]);

      //*************************************************************************************

      _et[4] = new PBlendTriangle<T>(_sp[4]->getSub(1), _sp[1]->getSub(0), _sp[5]->getSub(0));
      _et[4] = new PBlendTriangle<T>(_sp[1]->getSub(0), _sp[5]->getSub(0), _sp[4]->getSub(1));
      _et[4]->toggleDefaultVisualizer();
      _et[4]->setMaterial(GMlib::GMmaterial::pewter());
      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
      _et[4]->insertVisualizer(nor_vis0);
      _et[4]->replot(20,1);
      this->insert(_et[4]);

      _et[5] = new PBlendTriangle<T>(_sp[3]->getSub(1), _sp[1]->getSub(1), _sp[4]->getSub(0));
      _et[5] = new PBlendTriangle<T>(_sp[1]->getSub(1), _sp[4]->getSub(0), _sp[3]->getSub(1));
      _et[5]->toggleDefaultVisualizer();
      _et[5]->setMaterial(GMlib::GMmaterial::pearl());
      nor_vis0 = new GMlib::PTriangleNormalsVisualizer<float,3>;
      _et[5]->insertVisualizer(nor_vis0);
      _et[5]->replot(20,1);
      this->insert(_et[5]);

      _et[6] = new PBlendTriangle<T>(_sp[2]->getSub(1), _sp[1]->getSub(2), _sp[3]->getSub(0));
      _et[6] = new PBlendTriangle<T>(_sp[1]->getSub(2), _sp[3]->getSub(0), _sp[2]->getSub(1));
      _et[6]->toggleDefaultVisualizer();
      _et[6]->setMaterial(GMlib::GMmaterial::silver());
      _et[6]->replot(20,1);
      this->insert(_et[6]);

      _et[7] = new PBlendTriangle<T>(_sp[5]->getSub(1), _sp[1]->getSub(3), _sp[2]->getSub(0));
      _et[7] = new PBlendTriangle<T>(_sp[1]->getSub(3), _sp[2]->getSub(0), _sp[5]->getSub(1));
      _et[7]->toggleDefaultVisualizer();
      _et[7]->setMaterial(GMlib::GMmaterial::obsidian());
      _et[7]->replot(20,1);
      this->insert(_et[7]);

*/
      //****************************************************************************
//       PSubSphVerTr<T>* pts = dynamic_cast<PSubSphVerTr<T>*>(_sp[4]->getSub(1));
//         PTriangle<T,3>* pt = pts->getTriangle();
//         pt->toggleDefaultVisualizer();
//         pt->setMaterial(GMlib::GMmaterial::polishedGreen());
//         pt->replot(20,1);
//         this->insert(pt);



      Point<float,3> ppt(0,0,0);
      this->setSurroundingSphere(Sphere<float,3>(ppt,200.0));
      this->setVisible(true);
      this->setCollapsed(true);
    }




    template <typename T>
    SphereBlend<T>::~SphereBlend() {

    }








    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************



    template <typename T>
    void SphereBlend<T>::localSimulate(double dt)  {

//        _c[3][3]->rotateParent(dt,Vector<float,3>(0,0,1));
//        this->setEditDone();
    }


    //******************************************************
    // Help functions **
    //******************************************************




} // END namespace GMlib

#endif // SPHEREBLEND_H
