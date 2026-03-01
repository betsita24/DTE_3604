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

#ifndef GM_PARAMETRICS_CURVES_SimpleCurve2_H
#define GM_PARAMETRICS_CURVES_SimpleCurve2_H



#include <parametrics/gmpcurve.h>



using namespace GMlib;

  template <typename T>
  class SimpleCurve2 : public PCurve<T,3> {
    GM_SCENEOBJECT(SimpleCurve2)
  public:
    SimpleCurve2( PCurve<T,3>* c1, PCurve<T,3>* c2, T x);

    virtual ~SimpleCurve2();



  protected:
    // Virtual function from PCurve that has to be implemented locally
    void                eval(T t, int d, bool l) const override;
    T                   getStartP() const override;
    T                   getEndP()   const override;

    // Protected data for the curve
    PCurve<T,3>*            _c1;
    PCurve<T,3>*            _c2;
    T                       _x;

    // Help variables
    T _s1;
    T _e1;
    T _d1;
    T _s2;
    T _e2;
    T _d2;

    // Help functions

    T B( T t, int d ) const;

  }; // END class SimpleCurve2






  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    SimpleCurve2<T>::SimpleCurve2( PCurve<T,3>* c1, PCurve<T,3>* c2, T s ) {

      _c1 = c1;
      _c2 = c2;
      _x  = s;

      _s1 = _c1->getParStart();
      _e1 = _c1->getParEnd();
      _d1 = _c1->getParDelta();
      _s2 = _c2->getParStart();
      _e2 = _c2->getParEnd();
      _d2 = _c2->getParDelta();

    }





    template <typename T>
    SimpleCurve2<T>::~SimpleCurve2() {

    }





    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************

    template <typename T>
    inline
    void SimpleCurve2<T>::eval( T t, int d, bool /*l*/ ) const {

      this->_p.setDim( d + 1 );

      if(t <= _e1-_x*_d1)
        this->_p = _c1->evaluateParent(t,d);
      else if(t <= _e1) {
        T t2 = _s2 + (t-_e1+_x*_d1)*_d2/_d1;
        T b = B(t,d);
        this->_p  = (1-b)*_c1->evaluateParent(t,d);
        this->_p +=     b*_c2->evaluateParent(t2,d);
      }
      else
        this->_p = _c2->evaluateParent(_s2 + _x*_d2 + t -_d1,d);
    }




    template <typename T>
    T SimpleCurve2<T>::getStartP() const {
      return _s1;
    }


    template <typename T>
    T SimpleCurve2<T>::getEndP() const {
      return _e1 + (1-_x)*_d2;
    }


    //******************************************************
    // Help functions **
    //******************************************************



    template <typename T>
    inline
    T SimpleCurve2<T>:: B( T t, int/* d*/) const {

      T s = (t - _e1 + _x*_d1)/(_x*_d1);
      return 3*s*s - 2*s*s*s;
    }



#endif // GM_PARAMETRICS_CURVES_SimpleCurve2_H
