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
PSubCylinderTr<T>::PSubCylinderTr(  SceneObject* sv, PSurf<T,3>* s, Vector< Point<T,2>,3> p ) {

  _sv   = sv;
  _s    = s;
  _t    = new PSubTriangle<T>(_s, p);
}



template <typename T>
PSubCylinderTr<T>::PSubCylinderTr( const PSubCylinderTr <T>& copy ) : PTriangle<T,3>(copy) {

  _sv     = copy._sv;
  _s      = copy._s;
  _t      = dynamic_cast<PTriangle<T,3>*>(copy._t->makeCopy());
}



template <typename T>
PSubCylinderTr<T>::~PSubCylinderTr () {}



template <typename T>
inline
void PSubCylinderTr<T>::edit( SceneObject* d ) {
  //    cout << "Should I be here, and trying to edit SubTriangle in this way, via child : ";
  //    cout << d->getIdentity() << "\n";
}



template <typename T>
inline
void PSubCylinderTr<T>::edit( int selector ) {

  //    cout << "Should I be here, and trying to edit SubTriangle in this way, via selector <<"<<selector<<"\n";
  if( this->_parent )
    this->_parent->edit( this );

  this->replot();
}


template <typename T>
inline
void PSubCylinderTr<T>::eval( T u, T v, T w, int d ) const {

  this->_p = _t->evaluate(u,v,d);
}



template <typename T>
void PSubCylinderTr<T>::makeSample(int m, int d) const {

  if(m != _m) {
    int mm = this->_sum(m);
    T du = T(1)/(m-1);
    _sample_point.setDim(mm);
    for(int  i=0, k=0; i<m; i++)
      for(int j=0; j<=i; j++)
        _sample_point[k++] = _t->evaluate((i-j)*du, j*du, d);

    std::cout << "make sample - name: " << this->getName() << std::endl;
    this->_m = m;
  }
}



template <typename T>
void PSubCylinderTr<T>::eval( int i, int d ) const {

  int k = this->_dimEval(d);
  HqMatrix<float,3>& matrix = _sv->getMatrix();

  this->_p.setDim(k);
  for( int j = 0; j < k; j++ )
    this->_p[j] = matrix * _sample_point[i][j];
}


} // END namespace GMlib
