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




#ifndef GM_PARAMETRICS_SURFACES_Boks_H
#define GM_PARAMETRICS_SURFACES_Boks_H

// std includes+
#include <stdvector.h>

// GMlib includes+
#include <scene/gmsceneobject.h>
#include <parametrics/surfaces/gmpplane.h>




namespace GMlib {

template<typename T>
class Boks : public SceneObject {

  GM_SCENEOBJECT(Boks)
public:

  Boks( T p, T x, T y, T z);
  Boks( const Point<T,3>& pos, const Vector<T,3>& dx, const Vector<T,3>& dy, const Vector<T,3>& dz);
  Boks( const Boks& copy );

  virtual ~Boks();

  void     replot(int u, int v, const Material& m);

protected:

  // Beskyttet data for boksen

  std::vector<PPlane<T>*>   _side;

  Point<T,3>                _pos;
  Vector<T,3>               _dx;
  Vector<T,3>               _dy;
  Vector<T,3>               _dz;


}; // END class Boks




//*****************************************
// Constructors and destructor           **
//*****************************************

template<typename T>
inline
Boks<T>::Boks( T p, T x, T y, T z) {
  _pos = {-x/2,-y/2,p};
  _dx  = {x,0,0};
  _dy  = {0,y,0};
  _dz  = {0,0,z};
}



template<typename T>
inline
Boks<T>::Boks(const Point<T,3>& pos, const Vector<T,3>& dx, const Vector<T,3>& dy, const Vector<T,3>& dz) {
  _pos = pos;
  _dx  = dx;
  _dy  = dy;
  _dz  = dz;
}



template<typename T>
inline
Boks<T>::Boks( const Boks<T>& copy ) {
  _pos = copy._pos;
  _dx  = copy._dx;
  _dy  = copy._dy;
  _dz  = copy._dz;
}



template<typename T>
Boks<T>::~Boks() {
  while(_side.size()>0){
    remove(_side.back());
    delete _side.back();
    _side.pop_back();
  }
}




template<typename T>
inline
void  Boks<T>::replot(int u, int v, const Material& m) {

  while(_side.size()>0){
    remove(_side.back());
    delete _side.back();
    _side.pop_back();
  }
  _side.push_back(new PPlane<T>(_pos,      _dy, _dx));
  _side.push_back(new PPlane<T>(_pos,      _dx, _dz));
  _side.push_back(new PPlane<T>(_pos,      _dz, _dy));
  _side.push_back(new PPlane<T>(_pos +_dx, _dy, _dz));
  _side.push_back(new PPlane<T>(_pos +_dy, _dz, _dx));
  _side.push_back(new PPlane<T>(_pos +_dz, _dx, _dy));
  for(int i=0; i<6; i++){
    _side[i]->setMaterial(m);
    _side[i]->toggleDefaultVisualizer();
    _side[i]->sample(u,v,1,1);
    insert(_side[i]);
  }
  setSurroundingSphere(Sphere<float,3>(_pos, _dz));
}




} // END namepace GMlib


#endif // GM_PARAMETRICS_SURFACES_Boks_H

