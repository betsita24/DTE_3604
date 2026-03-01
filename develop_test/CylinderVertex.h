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

#ifndef CYLINDERVERTEX_H
#define CYLINDERVERTEX_H


#include <parametrics/surfaces/gmpcylinder.h>
//#include <parametrics/triangles/gmpsubtriangle.h>
#include "subCylinderTr.h"



namespace GMlib {

  template <typename T>
  class CylinderVertex : public SceneObject {
    GM_SCENEOBJECT(CylinderVertex)
  public:
    CylinderVertex( PCylinder<T>* sp, const DVector<Point<T,2>>& pt, int no_triangle, int type);

    virtual ~CylinderVertex();

    PTriangle<T,3>* getSub(int i) {return _triangle[i];}

  protected:

    PCylinder<T>*              _surf;
    DVector<Point<T,2>>        _pt;
    DVector<PTriangle<T,3>*>   _triangle;
    int                        _no_triangle;

    // Help functions

    void insertLocal(int i, const Vector<Point<T,2>,3>& p, const Material& m);

    // Virtual function from SceneObject
    void localSimulate(double dt) override;

  }; // END class PSimpleSurf




  template <typename T>
  inline
  void CylinderVertex<T>::insertLocal (int i, const Vector<Point<T,2>,3>& p, const Material& m)  {
    _triangle[i] = new PSubCylinderTr<T>(this, _surf, p);
    _triangle[i]->toggleDefaultVisualizer();
    _triangle[i]->setMaterial(m);
//        auto nor_vis = new GMlib::PTriangleNormalsVisualizer<float,3>;
//        _triangle[i]->insertVisualizer(nor_vis);
    _triangle[i]->replot(20,1);
//    _triangle[i]->setVisible(true);
//    _triangle[i]->setEditDone();
    this->insert(_triangle[i]);
  }



  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    CylinderVertex<T>::CylinderVertex( PCylinder<T>* sp, const DVector<Point<T,2>>& pt, int no_triangle, int type) {

      _surf  = sp;
      _pt    = pt;
      _no_triangle = no_triangle;
      _triangle.setDim(_no_triangle);

      Vector<Point<T,2>,3> p;
      DVector<Material> material(6);
      material[0] = GMlib::GMmaterial::polishedGold();
      material[1] = GMlib::GMmaterial::polishedCopper();
      material[2] = GMlib::GMmaterial::polishedRed();
      material[3] = GMlib::GMmaterial::polishedGreen();
      material[4] = GMlib::GMmaterial::polishedSilver();
      material[5] = GMlib::GMmaterial::polishedBronze();

//      std::cout << "type: " << type << " name: " << this->getName() << std:: endl;
      if(type == 1){ // start boudary
        p[0] = pt[4]; p[1] = pt[3]; p[2] = pt[2];   insertLocal( 0, p, material[0] );
        p[0] = pt[2]; p[1] = pt[1]; p[2] = pt[0];   insertLocal( 1, p, material[1] );
        p[0] = pt[2]; p[1] = pt[3]; p[2] = pt[1];   insertLocal( 2, p, material[2] );
      } else if(type == 2){
        p[0] = pt[6]; p[1] = pt[5]; p[2] = pt[4];   insertLocal( 0, p, material[0] );
        p[0] = pt[2]; p[1] = pt[1]; p[2] = pt[0];   insertLocal( 1, p, material[1] );
        p[0] = pt[2]; p[1] = pt[3]; p[2] = pt[1];   insertLocal( 2, p, material[2] );
      } else if(type == 3){
        p[0] = pt[3]; p[1] = pt[2]; p[2] = pt[1];   insertLocal( 0, p, material[0] );
        p[0] = pt[3]; p[1] = pt[4]; p[2] = pt[2];   insertLocal( 1, p, material[1] );
        p[0] = pt[1]; p[1] = pt[2]; p[2] = pt[0];   insertLocal( 2, p, material[2] );
      } else if(type == 4){
        p[0] = pt[5]; p[1] = pt[4]; p[2] = pt[3];   insertLocal( 0, p, material[0] );
        p[0] = pt[5]; p[1] = pt[6]; p[2] = pt[4];   insertLocal( 1, p, material[1] );
        p[0] = pt[1]; p[1] = pt[2]; p[2] = pt[0];   insertLocal( 2, p, material[2] );
      } else if(type == 5){
        p[0] = pt[5]; p[1] = pt[3]; p[2] = pt[2];   insertLocal( 0, p, material[0] );
        p[0] = pt[5]; p[1] = pt[6]; p[2] = pt[3];   insertLocal( 1, p, material[1] );
        p[0] = pt[6]; p[1] = pt[4]; p[2] = pt[3];   insertLocal( 2, p, material[2] );
        p[0] = pt[2]; p[1] = pt[3]; p[2] = pt[0];   insertLocal( 3, p, material[3] );
        p[0] = pt[3]; p[1] = pt[1]; p[2] = pt[0];   insertLocal( 4, p, material[4] );
        p[0] = pt[3]; p[1] = pt[4]; p[2] = pt[1];   insertLocal( 5, p, material[5] );
      } else if(type == 6){
        p[0] = pt[8]; p[1] = pt[6]; p[2] = pt[5];   insertLocal( 0, p, material[0] );
        p[0] = pt[8]; p[1] = pt[9]; p[2] = pt[6];   insertLocal( 1, p, material[1] );
        p[0] = pt[9]; p[1] = pt[7]; p[2] = pt[6];   insertLocal( 2, p, material[2] );
        p[0] = pt[2]; p[1] = pt[3]; p[2] = pt[0];   insertLocal( 3, p, material[3] );
        p[0] = pt[3]; p[1] = pt[1]; p[2] = pt[0];   insertLocal( 4, p, material[4] );
        p[0] = pt[3]; p[1] = pt[4]; p[2] = pt[1];   insertLocal( 5, p, material[5] );
      }

      Point<float,3> ppt(0,0,0);
      this->setSurroundingSphere(Sphere<float,3>(ppt,100.0));
      this->setVisible(true);
//      this->setCollapsed(true);
      setEditDone();
    }




    template <typename T>
    CylinderVertex<T>::~CylinderVertex() {

    }








    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************



    template <typename T>
    void CylinderVertex<T>::localSimulate(double dt)  {

//        _c[3][3]->rotateParent(dt,Vector<float,3>(0,0,1));
//        this->setEditDone();
    }


    //******************************************************
    // Help functions **
    //******************************************************




} // END namespace GMlib

#endif // CYLINDERVERTEX_H
