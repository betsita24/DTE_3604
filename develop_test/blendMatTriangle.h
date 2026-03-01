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




#ifndef GM_PARAMETRICS_TRIANGLES_BLENDMATTRIANGLE_H
#define GM_PARAMETRICS_TRIANGLES_BLENDMATTRIANGLE_H


#include <parametrics/gmptriangle.h>
#include <parametrics/evaluators/gmbasistriangleerbs.h>


namespace GMlib {

  template <typename T, int n>
  class BlendMatTriangle : public PTriangle<T,3> {
    GM_SCENEOBJECT(BlendMatTriangle)
  public:
    BlendMatTriangle( PSurf<T,3>* s, const Vector<Point<T,2>,n>& p, const Vector<SubPatch<T>*,3>& sp, BasisTriangleType t = BFBS_2 );
    virtual ~BlendMatTriangle();

    void                          edit( SceneObject *obj ) override;
    void                          resetBasis( BasisTriangleType type );

    /* virtual from PTriangle */
    Vector<Point<T,3>,3>          getPoints() const override;

  protected:
    PSurf<T,3>*                   _s;
    Vector<Point<T,2>,n>          _pt;
    Vector<SubPatch<T>*, 3>       _sp;
    BasisTriangleERBS<T>*         _B;

    void                          eval( T u, T v, T w, int d ) const override;
    void                          eval( int i, int d ) const override;


    void                          resample(DVector<DVector<Point<T,3>>> &p, int m, int d) override;
    void                          comp(const DVector<Point<T,3>>& sp, const HqMatrix<float,3>& m1, const HqMatrix<float,3>& m2, const HqMatrix<float,3>& m3,
                                       Vector<Vector<T,3>,20>& B, int d ) const;

    Point<T,3>                    dS(const Vector<T,3>& Su, const Vector<T,3>& Sv, const Point<T,2>& p) const;
    void                          map(const DMatrix<Vector<T,3>>& m) const;
    void                          map(T u, T v, T w, int d) const;

    bool                          _make_sample;
    static DVector<Vector<Vector<T,3>,20>> _ba;

    void                          _presampleBasis(int m, int _m, int d) const;

  }; // END class BlendMatTriangle


} // END namespace GMlib

// Include BlendMatTriangle class function implementations
#include "blendMatTriangle.c"

#endif // GM_PARAMETRICS_TRIANGLES_BLENDMATTRIANGLE_H
