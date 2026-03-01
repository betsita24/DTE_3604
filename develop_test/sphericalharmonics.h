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

#ifndef GM_PARAMETRICS_SURFACES_PSPHERICALHARMONICS_H
#define GM_PARAMETRICS_SURFACES_PSPHERICALHARMONICS_H

#include <parametrics/gmpsurf.h>


namespace GMlib {

template <typename T>
class PSphericalHarmonics : public PSurf<T,3> {
  GM_SCENEOBJECT(PSphericalHarmonics)
public:
  PSphericalHarmonics(const std::vector<T>& m = {6,12,2,6,1,8,4,15});

  // Virtuelle funksjoner fra PSurf må implementeres lokalt

  bool          isClosedU()  const override;
  bool          isClosedV()  const override;
protected:
  void          eval(T u, T v, int d1, int d2, bool lu = true, bool lv = true)const override;
  T             getStartPU() const override;
  T             getEndPU()   const override;
  T             getStartPV() const override;
  T             getEndPV()   const override;

  // Data og hjelpefunksjoner

  std::vector<T> m;
  double        r( T theta, T phi ) const;
  double        r_u( T theta ) const;
  double        r_v( T phi ) const;
}; // END class PSphericalHarmonics



//****             Kostruktør          ****
template <typename T>
PSphericalHarmonics<T>::PSphericalHarmonics(const std::vector<T>& m) {
  this->m = m;
}


//***   Overrided virtuaelle funksjoner fra PCurve  ***

template <typename T>
bool PSphericalHarmonics<T>::isClosedU()  const { return true; }


template <typename T>
bool PSphericalHarmonics<T>::isClosedV()  const { return false; }


template <typename T>
void PSphericalHarmonics<T>::eval(T u, T v, int d1, int d2, bool,bool) const {
  this->_p.setDim( d1+1, d2+1 );
  Vector<T,3> a  { sin(v) * cos(u),  cos(v), sin(v) * sin(u)};
  Vector<T,3> au {-sin(v) * sin(u),       0, sin(v) * cos(u)};
  Vector<T,3> av { cos(v) * cos(u), -sin(v), cos(v) * sin(u)};
  double _r  = r(u,v);
  this->_p[0][0] = _r*a;
  this->_p[1][0] = _r*au + r_u(u)*a;
  this->_p[0][1] = _r*av + r_v(v)*a;
}


template <typename T>
T PSphericalHarmonics<T>::getStartPU() const { return 0; }


template <typename T>
T PSphericalHarmonics<T>::getEndPU()   const { return M_2PI; }


template <typename T>
T PSphericalHarmonics<T>::getStartPV() const { return 0; }


template <typename T>
T PSphericalHarmonics<T>::getEndPV()   const { return M_PI; }



//***************    Helpefunksjoner   *****************

template <typename T>
inline
double PSphericalHarmonics<T>::r( T theta, T phi ) const {
  return pow(sin(m[0]*phi),m[1]) +
         pow(cos(m[2]*phi),m[3]) +
         pow(sin(m[4]*theta),m[5]) +
         pow(cos(m[6]*theta),m[7]);
}


template <typename T>
inline
double PSphericalHarmonics<T>::r_u( T theta ) const {
  return (m[4]*cos(m[4]*theta) * m[5]*pow(sin(m[4]*theta),m[5]-1)) -
         (m[6]*sin(m[6]*theta) * m[7]*pow(cos(m[6]*theta),m[7]-1));
}


template <typename T>
inline
double PSphericalHarmonics<T>::r_v( T phi ) const {
  return (m[0]*cos(m[0]*phi) * m[1]*pow(sin(m[0]*phi),m[1]-1)) -
         (m[2]*sin(m[2]*phi) * m[3]*pow(cos(m[2]*phi),m[3]-1));
}

} // END namespace GMlib

#endif // GM_PARAMETRICS_SURFACES_PSPHERICALHARMONICS_H
