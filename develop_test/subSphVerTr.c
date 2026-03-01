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


#include <parametrics/triangles/gmpsubtriangle.h>


namespace GMlib {

template <typename T>
PSubSphVerTr<T>::PSubSphVerTr(  SceneObject* sv, PSurf<T,3>* s, Vector< Point<T,2>,3> p ) {

  _sv   = sv;
  _s    = s;
  _t    = new PSubTriangle<T>(_s, p);
}


template <typename T>
PSubSphVerTr<T>::PSubSphVerTr(  SceneObject* sv, PSurf<T,3>* s, Vector< Point<T,2>,4> p, int t ) {

  _sv   = sv;
  _s    = s;
  _t    = new PSubTriangle<T>(_s, p);
}


template <typename T>
PSubSphVerTr<T>::PSubSphVerTr( const PSubSphVerTr <T>& copy ) : PTriangle<T,3>(copy) {

  _sv     = copy._sv;
  _s      = copy._s;
  _t      = dynamic_cast<PTriangle<T,3>*>(copy._t->makeCopy());
}


template <typename T>
PSubSphVerTr<T>::~PSubSphVerTr () {}



template <typename T>
inline
void PSubSphVerTr<T>::edit( SceneObject* d ) {
  //    cout << "Should I be here, and trying to edit SubTriangle in this way, via child : ";
  //    cout << d->getIdentity() << "\n";
}



template <typename T>
inline
void PSubSphVerTr<T>::edit( int selector ) {

  //    cout << "Should I be here, and trying to edit SubTriangle in this way, via selector <<"<<selector<<"\n";
  if( this->_parent )
    this->_parent->edit( this );

  this->replot();
}



template <typename T>
inline
void PSubSphVerTr<T>::eval( T u, T v, T w, int d ) const {

  this->_p = _t->evaluate(u,v,d);
}





template <typename T>
void PSubSphVerTr<T>::makeSample(int m, int d) const
{
  this->_sample_point.setDim(this->_sum(m));
  T u,v,du = T(1)/(m-1);
  for(int k=0,i=0; i<m; i++) {
    for(int j=0; j<=i; j++)
    {
      v = j*du;
      u = (i-j)*du;
      this->_sample_point[k++] = _t->evaluate(u, v, d);
    }
  }
}


template <typename T>
void PSubSphVerTr<T>::eval( int i, int d ) const {
  HqMatrix<float,3>& matrix = _sv->getMatrix(); // this->_matrix;
  int k = this->_dimEval(d);
  this->_p.setDim(k);
  for( int j = 0; j < k; j++ )
    this->_p[j] = matrix * this->_sample_point[i][j];
}



} // END namespace GMlib
