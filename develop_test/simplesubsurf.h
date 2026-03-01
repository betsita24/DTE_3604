/**********************************************************************************
**
** Copyright (C) 1994 2017 UiT - The Arctic University of Norway
** Contact: GMlib Online Portal
**
** This file is not a part of the Geometric Modeling Library, GMlib.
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


#ifndef GM_PARAMETRICS_SURFACES_PSUBSURF_H
#define GM_PARAMETRICS_SURFACES_PSUBSURF_H


#include <parametrics/gmpsurf.h>


namespace GMlib {

  template <typename T>
  class PSubSurf : public GMlib::PSurf<T,3> {
    GM_SCENEOBJECT(PSubSurf)
  public:
  // Constructors and destructor
    PSubSurf( GMlib::PSurf<T,3>* s, T su, T eu, T sv, T ev);
    PSubSurf( GMlib::PSurf<T,3>* s, T su, T u, T eu, T sv, T v, T ev);
    PSubSurf( const PSubSurf<T>& copy );

    virtual ~PSubSurf() {}

    //****************************************
    //****** Virtual public functions   ******
    //****************************************

    // from SceneObject
    // The functions below are not meant for public use, they are for editing on the curve
    void                edit(SceneObject* lp) override;

    // from PCurve
    bool                isClosed() const override;
    void                updateMat() const override;

  protected:
    // Virtual functions from PSurf, which have to be implemented locally
    void          eval(T u, T v, int d1, int d2, bool lu = true, bool lv = true ) const override;
    T             getStartPU() const override;
    T             getEndPU()   const override;
    T             getStartPV() const override;
    T             getEndPV()   const override;


    // Protected data for the surface
    GMlib::PSurf<T,3>*     _s;  // The original surface
    T                      _su; // Start parameter value in u-direction
    T                      _sv; // Start parameter value in v-direction
    T                      _eu; // End parameter value in u-direction
    T                      _ev; // End parameter value in v-direction
    T                      _u;  // Center parameter value in u-direction
    T                      _v;  // Center parameter value in v-direction
    GMlib::Vector<float,3> _trans;// Translation so center is origin in local coordinate system

  private:

    // Private help functions
    void    set(GMlib::PSurf<T,3>* s, T su, T eu, T u, T sv, T ev, T v);

  }; // END class PSubSurf






  //*************************************************************************
  //*************************************************************************
  //******    Include PSubSurf class function implementations    ******
  //******    sometimes located in a simplesubsurf.c file              ******
  //*************************************************************************
  //*************************************************************************

  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    inline
    PSubSurf<T>::PSubSurf( GMlib::PSurf<T,3>* s, T su, T eu, T sv, T ev )
    {
      set(s, su, eu, (su+eu)/2, sv, ev, (sv+ev)/2);
      // Set local coordinate system, origin in center point
      _trans = _s->getPosition(_u, _v);
      this->translateParent(_trans);
    }


    template <typename T>
    inline
    PSubSurf<T>::PSubSurf( PSurf<T,3>* s, T su, T u, T eu, T sv, T v, T ev )
    {
      set(s, su, eu, u, sv, ev, v);
      // Set local coordinate system, origin in center point
      _trans = _s->getPosition(_u, _v);
      this->translateParent( _trans );
    }


    template <typename T>
    inline
    PSubSurf<T>::PSubSurf( const PSubSurf<T>& copy ) : GMlib::PSurf<T,3>( copy )
    {
      set(copy._s, copy._su, copy._eu, copy._u, copy._sv, copy._ev, copy._v);
      // Set local coordinate system, origin in center point
      _trans = copy._trans;
    }





    /*! void PSubSurf<T>::updateMat() const
     *  To update _mat to be equal _matrix
     *  This is due to converting between float and double
     *  The specific implementation for SubSurfaces is the revers translation, see the constructors.
     */
    template <typename T>
    void PSubSurf<T>::updateMat() const {
       this->_mat = this->_matrix.template toType<T>();
       this->_mat.translate(-_trans);
    }



    //*****************************************************
    // Overrided (protected) virtual functons from PSurf **
    //*****************************************************

    template <typename T>
    void PSubSurf<T>::eval( T u, T v, int d1, int d2, bool /*lu*/, bool /*lv*/) const {

      this->_p.setDim(3,3);
      this->_p = _s->evaluate( u, v, d1, d2 );
      this->_p[0][0] -=  _trans;
    }


    template <typename T>
    T PSubSurf<T>::getStartPU() const {
      return _su;
    }


    template <typename T>
    T PSubSurf<T>::getEndPU() const {
      return _eu;
    }


    template <typename T>
    T PSubSurf<T>::getStartPV() const {
      return _sv;
    }


    template <typename T>
    T PSubSurf<T>::getEndPV() const {
      return _ev;
    }



    //***************************
    // Private help functions  **
    //***************************

    template <typename T>
    inline
    void PSubSurf<T>::set(GMlib::PSurf<T,3>* s, T su, T eu, T u, T sv, T ev, T v) {
      _s  = s;
      _su = su;
      _sv = sv;
      _eu = eu;
      _ev = ev;
      _u  = u;
      _v  = v;
    }

} // END namespace GMlib

#endif // GM_PARAMETRICS_SURFACES_PSUBSURF_H
