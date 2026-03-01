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


#ifndef GM_PARAMETRICS_TRIANGLES_PSUBSPHVERTR_H
#define GM_PARAMETRICS_TRIANGLES_PSUBSPHVERTR_H


#include <parametrics/gmpsurf.h>
#include <parametrics/gmptriangle.h>
#include "SphereVertex.h"


namespace GMlib {

template <typename T>
class PSubSphVerTr : public PTriangle<T,3> {
  GM_SCENEOBJECT(PSubSphVerTr)
public:
  PSubSphVerTr( SceneObject* sv, PSurf<T,3>* s, Vector<Point<T,2>,3> p );
  PSubSphVerTr( SceneObject* sv, PSurf<T,3>* s, Vector<Point<T,2>,4> p, int t=1 );
  PSubSphVerTr( const PSubSphVerTr <T>& copy );
  virtual ~PSubSphVerTr ();


  void                  edit( SceneObject* d );
  void                  edit( int selector );

  void                  makeSample(int m, int d) const override;

  PTriangle<T,3>*       getTriangle() {return _t;}
protected:
  void                  eval( T u, T v, T w, int d ) const override;
  void                  eval( int i, int d ) const override;


private:

  int                                     _n;
  int                                     _m;
  PSurf<T,3>*                             _s;
  SceneObject*                            _sv;
  PTriangle<T,3>*                         _t;

  mutable DVector<Vector<Vector<T,3>,20>> _sp;

}; // END class PSubSphVerTr

} // END namespace GMlib



// Include PSubSphVerTr  class function implementations
#include "subSphVerTr.c"


#endif // GM_PARAMETRICS_TRIANGLES_PSUBSPHVERTR_H
