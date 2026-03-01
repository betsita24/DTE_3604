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

#ifndef GM_RGBKUBE_H
#define GM_RGBKUBE_H


#include <parametrics/surfaces/gmpcylinder.h>
#include <parametrics/surfaces/gmpsphere.h>



namespace GMlib {


class  RGBkube: public SceneObject {
  GM_SCENEOBJECT(RGBkube)
public:
  RGBkube(float size = 20, float scale = 0.01f);
  ~RGBkube();

  void setSize(float size);

private:
  float ls;
  float ss;

  Vector<PCylinder<float>*,3> _rgb;
  Vector<PCylinder<float>*,9> _grey;

  PSphere<float>*             _center;
  Vector<PSphere<float>*,3>   _rgbS;
  Vector<PSphere<float>*,4>   _greyS;

  void    init();
  void    remove();

}; // END class RGBkube



  RGBkube::RGBkube(float size, float scale) {
    ss = scale;
    ls = size;
    init();
    Sphere<float,3> sp({ls/2,ls/2,ls/2}, ls/2);
    setSurroundingSphere(sp);
  }



  RGBkube::~RGBkube() {
    remove();
  }



  void RGBkube::setSize( float size ){
    remove();
    ls = size;
    init();
  }



  void RGBkube::remove() {
    SceneObject::remove(_center);
    delete(_center);
    for(int i=0; i<3; i++){
      SceneObject::remove(_rgb[i]);
      SceneObject::remove(_rgbS[i]);
      delete(_rgb[i]);
      delete(_rgbS[i]);
    }
    for(int i=0; i<9; i++){
      SceneObject::remove(_grey[i]);
      delete(_grey[i]);
    }
    for(int i=0; i<4; i++){
      SceneObject::remove(_greyS[i]);
      delete(_greyS[i]);
    }
  }



  void RGBkube::init(){
    float sss = 1.5*ss;
    Point<float,3> pzer{0,0,0};       // sentrum
    DVector<Point<float,3>> pnt{{ls,0,0},{ls,ls,0},{0,ls,0},{0,0,ls},{ls,0,ls},{ls,ls,ls},{0,ls,ls}};
    int sidx[3] = {1,4,6};
    int irgb[3] = {0,2,3};
    int ikus[4] = {1, 4, 5, 6};
    int idx[3][3] = {{0,2,5},{0,3,5},{2,3,5}};
    DVector<Material> materials{GMmaterial::polishedRed(),GMmaterial::polishedGreen(),GMmaterial::sapphire()};
    // Senterkule i gull
    _center = new PSphere<float>(1.1*sss*ls);
    _center->translate(pzer);
    _center->toggleDefaultVisualizer();
    _center->sample(12,10,1,1);
    _center->setMaterial(GMmaterial::gold());
    insert(_center);
    // RGB - sylindrene med tilhørend kule (samme materiale) i enden.
    for(int i=0; i<3; i++){
      _rgb[i] = new PCylinder<float>(pzer, pnt[irgb[i]], sss*ls);
      _rgb[i]->toggleDefaultVisualizer();
      _rgb[i]->setMaterial(materials[i]);
      _rgb[i]->sample(10,20,1,1);
      insert(_rgb[i]);
      _rgbS[i] = new PSphere<float>(sss*ls);
      _rgbS[i]->translate(pnt[irgb[i]]);
      _rgbS[i]->toggleDefaultVisualizer();
      _rgbS[i]->sample(12,10,1,1);
      _rgbS[i]->setMaterial(materials[i]);
      insert(_rgbS[i]);
    }
    // De resterende 9 sylindrene i grått
    for(int j=0; j<3; j++)
      for(int i=0; i<3; i++){
        _grey[3*j+i] = new PCylinder<float>(pnt[sidx[j]], pnt[idx[j][i]], ss*ls);
        _grey[3*j+i]->toggleDefaultVisualizer();
        _grey[3*j+i]->setMaterial(GMmaterial::polishedSilver());
        _grey[3*j+i]->sample(5,10,1,1);
        insert(_grey[3*j+i]);
      }
    // Kulene som forbinder 3 grå sylindere
    for(int i=0; i<4; i++){
      _greyS[i] = new PSphere<float>(ss*ls);
      _greyS[i]->translate(pnt[ikus[i]]);
      _greyS[i]->toggleDefaultVisualizer();
      _greyS[i]->sample(12,10,1,1);
      _greyS[i]->setMaterial(GMmaterial::polishedSilver());
      insert(_greyS[i]);
    }
  }

}   // END namespace GMlib

#endif // GM_RGBKUBE_H
