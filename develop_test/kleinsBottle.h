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

#ifndef GM_PARAMETRICS_SURFACES_KleinsBottle_H
#define GM_PARAMETRICS_SURFACES_KleinsBottle_H


#include <parametrics/gmpsurf.h>



namespace GMlib {

  template <typename T>
  class KleinsBottle : public PSurf<T,3> {
    GM_SCENEOBJECT(KleinsBottle)
  public:
    KleinsBottle();

    virtual ~KleinsBottle();

    //***************************************
    //****** Virtual public functions  ******
    //***************************************

    // from PSurf
    bool          isClosedU()  const override;
    bool          isClosedV()  const override;

  protected:
    // Virtual functions from PSurf, which have to be implemented locally
    void          eval(T u, T v, int d1, int d2, bool lu = true, bool lv = true ) const override;
    T             getStartPU() const override;
    T             getEndPU()   const override;
    T             getStartPV() const override;
    T             getEndPV()   const override;


    // Virtual function from SceneObject

    // Protected data for the curve

    // Help functions
    void          eval1(T u, T v) const;
    void          eval2(T u, T v) const;
//    void          eval3(T u, T v) const;

  }; // END class KleinsBottle






  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    KleinsBottle<T>::KleinsBottle() {

      this->_dm = GM_DERIVATION_DD;
  }




    template <typename T>
    KleinsBottle<T>::~KleinsBottle() {

    }





    //*************************************************
    // Overrided public virtual functons from PCurve **
    //*************************************************


    template <typename T>
    bool KleinsBottle<T>::isClosedU()  const {
      return true;
    }


    template <typename T>
    bool KleinsBottle<T>::isClosedV()  const {
      return true;
    }


    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************


    template <typename T>
    void KleinsBottle<T>::eval( T u, T v, int d1, int d2, bool /*lu*/, bool /*lv*/) const {

      this->_p.setDim( d1+1, d2+1 );
      eval1(u,v);
    }


    template <typename T>
    inline
    void KleinsBottle<T>::eval1( T u, T v) const {

      double a  = 1.0/15;
      double a2 = 2*a;
      double cu = cos(u);
      double cv = cos(v);
      double su = sin(u);
      double sv = sin(v);
      double cv2 = cv*cv;
      double cu2 = cu*cu;
      double cu3 = cu*cu2;
      double cu4 = cu*cu3;
      double cu5 = cu*cu4;
      double cu6 = cu*cu5;
      double cu7 = cu*cu6;

      this->_p[0][0][0] =	-a2*cu*(3*cv - 30*su + 90*cu4*su - 60*cu6*su + 5*cu*cv*su);
      this->_p[0][0][1] =	-a*su*(3*cv - 3*cu2*cv - 48*cu4*cv + 48*cu6*cv - 60*su + 5*cu*cv*su - 5*cu3*cv*su - 80*cu5*cv*su + 80*cu7*cv*su);
      this->_p[0][0][2] =	 a2*(3+5*cu*su)*sv;
    }


    template <typename T>
    inline
    void KleinsBottle<T>::eval2( T u, T v) const {

      const double a = 3;
      const double b = 4;
      const double c = 2;
      double cu = cos(u);
      double cv = cos(v);
      double su = sin(u);
      double sv = sin(v);
      double ru = c*(1-cu/2);

      if(u<M_PI){
        this->_p[0][0][0] =	(a*(1+su) + ru*cv)*cu;
        this->_p[0][0][1] =	(b+ru*cv)*su;
        this->_p[0][0][2] =	ru*sv;
      } else {
        this->_p[0][0][0] =	a*(1+su)*cu - ru*cv;
        this->_p[0][0][1] =	b*su;
        this->_p[0][0][2] =	ru*sv;
      }
    }




    template <typename T>
    T KleinsBottle<T>::getStartPU() const {
      return 0;
    }


    template <typename T>
    T KleinsBottle<T>::getEndPU() const {
      return M_PI;
    }


    template <typename T>
    T KleinsBottle<T>::getStartPV() const {
      return 0;
    }


    template <typename T>
    T KleinsBottle<T>::getEndPV() const {
      return M_2PI;
    }





    //******************************************************
    // Help functions **
    //******************************************************




} // END namespace GMlib

#endif // GM_PARAMETRICS_SURFACES_KleinsBottle_H
