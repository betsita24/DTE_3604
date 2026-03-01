/******************************************************************************
** Copyright (C) 1994 - 2025 UiT - The Arctic University of Norway
** Contact: online at -> <https://gmlib.online> or <https://gmlib.no>
**
** This file is part of the Geometric Modeling Library, GMlib.
**
** GMlib is free software: you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License as published
** by the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** GMlib is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU Lesser General Public License for more details.
**
** You should have received a copy of the GNU Lesser General Public License
** along with GMlib.  If not, see <http://www.gnu.org/licenses/>.
******************************************************************************/



#ifndef GM_PARAMETRICS_SURFACE_PARROW_H
#define GM_PARAMETRICS_SURFACE_PARROW_H


#include <parametrics/curves/gmpline.h>
#include <parametrics/surfaces/gmpcone.h>



namespace GMlib {

  template <typename T>
  class PArrow : public PLine<T> {
    GM_SCENEOBJECT(PArrow)
  public:
    PArrow( const Point<T,3>& p1 = {0,0,0}, const Point<T,3>& p2 = {1,0,0}, T r = 0.1 );
    PArrow( const PArrow<T>& copy );
    virtual ~PArrow();

    // Public local functions
    void          setPoint( const Point<T,3>& p1, bool first=true);


    //***************************************
    //****** Virtual public functions  ******
    //***************************************


  protected:
    // Virtual function from PSurf that has to be implemented locally
    // Arver fra PLine!!


    // Protected data for the surface
    PCone<T>*  _spiss;
    Point<T,3> _p1;
    Point<T,3> _p2;
    T          _r;

  }; // END class PArrow



  //*****************************************
  // Constructors and destructor           **
  //*****************************************


  template <typename T>
  inline
      PArrow<T>::PArrow(const Point<T,3>& p1, const Point<T,3>& p2, T r):PLine<T>({0,0,0},Vector<T,3>((p2-p1).getLength(),0,0)){
    _r  = r;
    _p1 = p1;
    _p2 = p2;

    this->_pos = _p1;
    this->updateOrientation( _p2 );
    this->basisChange(this->_side, this->_up, this->_dir, _p1);

    _spiss = new PCone<T>( _r/3, _r );
    _spiss->translateParent(this->_v);
    _spiss->setDomain(0, _r);
    _spiss->toggleDefaultVisualizer();
    _spiss->sample(10,10,1,1);
    _spiss->rotate(-90, {0,1,0});
    _spiss->setMaterial(GMmaterial::blackRubber());
    this->insert(_spiss);
  }



  template <typename T>
  inline
  PArrow<T>::PArrow( const PArrow<T>& copy ) : PLine<T>(copy) {
    _r = copy._r;
    _spiss = new PCone<T>(_r,_r);
    _spiss->translateParent(this->_pt + this->_v);
  }



  template <typename T>
  PArrow<T>::~PArrow() {}



  //*****************************************
  //            Local functons             **
  //*****************************************




  template <typename T>
  inline
  void PArrow<T>::setPoint( const Point<T,3>& p, bool first) {
    if(first)
      this->_pt = p;
    else
      this->_v = p - this->_pt;
  }


} // END namespace GMlib

#endif // GM_PARAMETRICS_SURFACE_PARROW_H


