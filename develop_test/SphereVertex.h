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

#ifndef SPHEREVERTEX_H
#define SPHEREVERTEX_H


#include <parametrics/surfaces/gmpsphere.h>
//#include <parametrics/triangles/gmpsubtriangle.h>
#include "subSphVerTr.h"



namespace GMlib {

  template <typename T>
  class SphereVertex : public SceneObject {
    GM_SCENEOBJECT(SphereVertex)
  public:
    SphereVertex( PSphere<T>* sp, const Vector<Point<T,2>,10>& pt, const Vector<int,4>& ind, bool pole=false);

    virtual ~SphereVertex();

    PTriangle<T,3>* getSub(int i) {return _triangle[i];}

  protected:

    bool                       _pole;
    PSphere<T>*                _surf;
    Vector<Point<T,2>,10>      _pt;
    Vector<int,4>              _index;
    Vector<PTriangle<T,3>*,4>  _triangle;

    // Help functions


    // Virtual function from SceneObject
    void localSimulate(double dt) override;

  }; // END class PSimpleSurf






  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    SphereVertex<T>::SphereVertex( PSphere<T>* sp, const Vector<Point<T,2>,10>& pt, const Vector<int,4>& ind, bool pole) {

      _pole  = pole;
      _pt    = pt;
      _index = ind;
      _surf  = sp;
      bool glu=false;
      Vector<Point<T,2>,4> p;
      Vector<Point<T,2>,3> q;
      DVector<Material> material(4);
      material[0] = GMlib::GMmaterial::polishedGold();
      material[1] = GMlib::GMmaterial::polishedCopper();
      material[2] = GMlib::GMmaterial::polishedRed();
      material[3] = GMlib::GMmaterial::polishedGreen();

      if(pole){
        for(int i=0; i<4; i++) {
          p[0] = _pt[i]; p[1] = _pt[i+1]; p[2] = _pt[i+5]; p[3] = _pt[i+6];
          _triangle[i] = new PSubSphVerTr<T>(this, _surf, p);
          _triangle[i]->toggleDefaultVisualizer();
          auto nor_vis = new GMlib::PTriangleNormalsVisualizer<float,3>;
          _triangle[i]->insertVisualizer(nor_vis);
          _triangle[i]->setMaterial(material[i]);
          _triangle[i]->replot(10,1);
          _triangle[i]->setVisible(true);
          _triangle[i]->setEditDone();
          this->insert(_triangle[i]);
        }
      } else {
        if(_pt[1][0] == sp->getParEndU()) {
          glu = true;
          q[0] = _pt[1]; q[0][0] -= sp->getParDeltaU();
          q[1] = _pt[4]; q[1][0] -= sp->getParDeltaU();
          q[2] = _pt[7]; q[2][0] -= sp->getParDeltaU();
        }
        for(int i=0; i<4; i++) {
          if(i==0)   {p[0] = _pt[4]; p[1] = _pt[3]; p[2] = _pt[1]; p[3] = _pt[0];}
          if(glu){
            if(i==1) {p[0] = _pt[5]; p[1] =   q[1]; p[2] = _pt[2]; p[3] =   q[0];}
            if(i==2) {p[0] =  q[1];  p[1] = _pt[5]; p[2] =   q[2]; p[3] = _pt[8];}
          } else {
            if(i==1) {p[0] = _pt[5]; p[1] = _pt[4]; p[2] = _pt[2]; p[3] = _pt[1];}
            if(i==2) {p[0] = _pt[4]; p[1] = _pt[5]; p[2] = _pt[7]; p[3] = _pt[8];}
          }
          if(i==3)   {p[0] = _pt[3]; p[1] = _pt[4]; p[2] = _pt[6]; p[3] = _pt[7];}
          _triangle[i] = new PSubSphVerTr<T>(this, _surf, p);
          _triangle[i]->toggleDefaultVisualizer();
          _triangle[i]->setMaterial(material[i]);
          auto nor_vis = new GMlib::PTriangleNormalsVisualizer<float,3>;
          _triangle[i]->insertVisualizer(nor_vis);
          _triangle[i]->replot(10,1);
          this->insert(_triangle[i]);
        }
      }

      Point<float,3> ppt(0,0,0);
      this->setSurroundingSphere(Sphere<float,3>(ppt,100.0));
      this->setVisible(true);
//      this->setCollapsed(true);
      setEditDone();
    }




    template <typename T>
    SphereVertex<T>::~SphereVertex() {

    }





    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************


    template <typename T>
    void SphereVertex<T>::localSimulate(double dt)  {

//        _c[3][3]->rotateParent(dt,Vector<float,3>(0,0,1));
//        this->setEditDone();
    }


    //******************************************************
    // Help functions **
    //******************************************************




} // END namespace GMlib

#endif // SPHEREVERTEX_H
