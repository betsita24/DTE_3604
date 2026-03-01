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


#include"blendMatTriangle.h"

namespace GMlib {

template <typename T, int n>
DVector<Vector<Vector<T,3>,20>> BlendMatTriangle<T,n>::_ba;




template <typename T, int n>
inline
BlendMatTriangle<T,n>::BlendMatTriangle(PSurf<T,3>* s, const Vector<Point<T,2>,n>& p,
                                        const Vector<SubPatch<T>*,3>& sp, BasisTriangleType t) {

  _B  = new BasisTriangleERBS<T>(t);
  _s  = s;
  _pt = p;
  _sp = sp;
  _make_sample = false;
}



template <typename T, int n>
BlendMatTriangle<T,n>::~BlendMatTriangle() {

  if( _B )  delete _B;
}



template <typename T, int n>
inline
void BlendMatTriangle<T,n>::edit( SceneObject *obj ) {

  for( int i = 0; i < 3; i++ )
    if( _sp[i] == obj )
      goto edit_loop_break;
  return;

edit_loop_break:
  this->replot();
}




template <typename T, int n>
inline
void BlendMatTriangle<T,n>::resetBasis(BasisTriangleType t) {

  if(_B)    delete _B;
  _B = new BasisTriangleERBS<T>(t);
}



template <typename T, int n>
Vector<Point<T,3>,3>  BlendMatTriangle<T,n>::getPoints() const {

  Vector<Point<T,3>,3> a;
  a[0]= this->getPosition(1,0);
  a[1]= this->getPosition(0,1);
  a[2]= this->getPosition(0,0);
  return a;
}



template <typename T, int n>
void BlendMatTriangle<T,n>::eval( T u, T v, T w, int d ) const { // d can be: 0,1,2,3

  this->_p.setDim(this->_dimEval(d));

  if(n==3)
    map(_s->evaluate(u*_pt[0] + v*_pt[1] + w*_pt[2], d));
  else // n==4
    map(u, v, w, d);
  if(!_make_sample)
    comp(this->_p, _sp[0]->getMatrix(), _sp[1]->getMatrix(), _sp[2]->getMatrix(), _B->eval(u, v, w), d);
}



template <typename T, int n>
void BlendMatTriangle<T,n>::eval( int i, int d ) const { // d can be: 0,1,2,3

  this->_p.setDim(this->_dimEval(d));
  comp(this->_sample_point[i], _sp[0]->getMatrix(), _sp[1]->getMatrix(), _sp[2]->getMatrix(), _ba[i], d);
}



template <typename T, int n>
void BlendMatTriangle<T,n>::resample( DVector<DVector<Point<T,3>>>& p, int m, int d ) {

  int _m = this->_sum(m);
  if( _ba.getDim() != _m )
    _presampleBasis( m, _m, d);

  _make_sample = true;
  this->makeSample(m, d);
  _make_sample = false;

  for(int i=0; i<_m; i++) {
    eval(i,d);
    p[i] = this->_p;
  }
}



template <typename T, int n>
inline
void BlendMatTriangle<T,n>::comp(const DVector<Point<T,3>>& sp, const HqMatrix<float,3>& m1, const HqMatrix<float,3>& m2, const HqMatrix<float,3>& m3, Vector<Vector<T,3>,20>& B, int d ) const {

  HqMatrix<float,3> m = m1*B[0][0] + m2*B[0][1] + m3*B[0][2];
  this->_p[0] = m*sp[0];              // S
  if(d>0) {
    HqMatrix<float,3> mu = m1*B[1][0] + m2*B[1][1] + m3*B[1][2];
    this->_p[1] = mu*sp[0] + m*sp[1]; // S_u
    HqMatrix<float,3> mv = m1*B[2][0] + m2*B[2][1] + m3*B[2][2];
    this->_p[2] = mv*sp[0] + m*sp[2]; // S_v
    HqMatrix<float,3> mw = m1*B[3][0] + m2*B[3][1] + m3*B[3][2];
    this->_p[3] = mw*sp[0] + m*sp[3]; // S_w
  }
}




template <typename T, int n>
inline
Point<T,3> BlendMatTriangle<T,n>::dS(const Vector<T,3>& Su, const Vector<T,3>& Sv, const Point<T,2>& p) const {
  return Su*p(0) + Sv*p(1);
}



template <typename T, int n>
inline
void BlendMatTriangle<T,n>::map(const DMatrix<Vector<T,3>>& m) const {

  this->_p[0] =    m(0)(0);
  this->_p[1] = dS(m(1)(0), m(0)(1), _pt[0]);
  this->_p[2] = dS(m(1)(0), m(0)(1), _pt[1]);
  this->_p[3] = dS(m(1)(0), m(0)(1), _pt[2]);
}



template <typename T, int n>
inline
void BlendMatTriangle<T,n>::map(T u, T v, T w, int d) const { // n == 4

  if(GMutils::compValueF(u,T(1))) { //Pol
    DMatrix<Vector<T,3>> p = _s->evaluateParent(_pt[2], d );
    DMatrix<Vector<T,3>> p2 = _s->evaluateParent(_pt[3], d );
    p[1][0] = p2[0][1];
    map(p);
  } else {
    T vw = v + w;
    T vv = v/vw;
    T ww = w/vw;
    T uw = u*ww/vw;
    T uv = u*vv/vw;
    Vector<T,3> p32 = _pt[3] - _pt[2];
    DMatrix<Vector<T,3>> p = _s->evaluateParent( w*_pt[0] + v*_pt[1] + u*(ww*_pt[2] + vv*_pt[3]), d );
    this->_p[0] = p[0][0];
    this->_p[1] = dS(p[1][0], p[0][1], ww*_pt[2] + vv*_pt[3]);
    this->_p[2] = dS(p[1][0], p[0][1], _pt[1] + uw*p32);
    this->_p[3] = dS(p[1][0], p[0][1], _pt[0] - uv*p32);
  }
}



template <typename T, int n>
inline
void BlendMatTriangle<T,n>::_presampleBasis(int m, int _m, int d) const {

  T du = T(1)/(m-1);
  _ba.setDim(_m);
  for(int k=0,i=0; i<m; i++)
    for(int j=0; j<=i; j++){
      _ba[k++] = _B->eval((i-j)*du, j*du, 1-i*du);
    }
}


} // END namespace GMlib

