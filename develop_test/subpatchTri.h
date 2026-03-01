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




#ifndef GM_PARAMETRICS_SURFACES_SUBPATCHTRI_H
#define GM_PARAMETRICS_SURFACES_SUBPATCHTRI_H



// GMlib includes+
#include <parametrics/gmptriangle.h>
#include <parametrics/gmpsurf.h>


namespace GMlib {


  template <typename T>
  class SubPatchTri : public PTriangle<T,3> {
    GM_SCENEOBJECT(SubPatchTri)
  public:
    SubPatchTri( PSurf<T,3>* s, const Point<T,2>& p );
    SubPatchTri( const SubPatchTri<T>& copy );

    virtual ~SubPatchTri();

//**  Funksjoner arvet fra Sceneobjekt som bør brukes  **

//  HqMatrix<float,3>& getMatrix();
//  void               setParent(SceneObject* obj);

    void         translate(const Vector<float,3>& trans_vector, bool propagate = true ) override;
    void         rotate(Angle a, const Vector<float,3>& rot_axel, bool propagate = true ) override;
    void         rotate(Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool propagate = true ) override;

  protected:

    void         eval( T u, T v, T w, int d ) const override;

    // Protected data for the patch
    PSurf<T,3>*  _s;
    Point<T,2>   _par_point;
    Point<T,3>   _center;

  }; // END class SubPatchTri





  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    inline
    SubPatchTri<T>::SubPatchTri( PSurf<T,3>* s, const Point<T,2>& p) {

      _s         = s;
      _par_point = p;
      _center    = s->getPosition(p[0], p[1]);

      // Set local coordinate system
//      this->translateParent(_center);
    }



    template <typename T>
    inline
    SubPatchTri<T>::SubPatchTri( const SubPatchTri<T>& copy ) {
      _s         = copy._s;
      _par_point = copy._par_point;
      _center    = _s->getPosition(_par_point[0], _par_point[1]);

      // Set local coordinate system
//      this->translateParent(_center);
    }



    template <typename T>
    SubPatchTri<T>::~SubPatchTri() {}



    template <typename T>
    void SubPatchTri<T>::translate(const Vector<float,3>& trans_vector, bool propagate ) {

      SceneObject::translate( trans_vector, propagate );
      _center += trans_vector;
    }



    template <typename T>
    void SubPatchTri<T>::rotate( Angle a, const Vector<float,3>& rot_axel, bool propagate ) {

      SceneObject::rotate( a, _center, rot_axel, propagate );
    }



    template <typename T>
    void SubPatchTri<T>::rotate( Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool propagate ) {

      SceneObject::rotate( a, p, d, propagate );
    }


    template <typename T>
    inline
    DMatrix<Vector<T,3>>&  PSubTriangle<T>::_evaluateParent(T u, T v, T w, int d) const{

      if(_quad){
        Point<T,2> h;
        if(GMutils::compValueF(u,T(1))){
          DMatrix<Vector<T,3>> pr = _s->evaluateParent(_q[2], d );
          _pr = _s->evaluateParent(_q3, d );
          _pr[1][0] = pr[0][1];
        } else {
          _vv = v/(v+w);
          _ww = w/(v+w);
        _pr = _s->evaluateParent( w*_q[0] + v*_q[1] + u*(_ww*_q[2]+_vv*_q3), d );
        }
      } else
        _pr = _s->evaluateParent( u*_q[0] + v*_q[1] + w*_q[2], d );

      return _pr;
    }



    template <typename T>
    inline
    void PSubTriangle<T>::eval( T u, T v, T w, int d ) const {

      if(d==0)         this->_p.setDim(1);
      else if(d==1)    this->_p.setDim(4);
      else if(d==2)    this->_p.setDim(10);
      else             this->_p.setDim(20); // d==3

      DMatrix<Vector<T,3>>& p = _evaluateParent(u, v, w, d);

      this->_p[0] = p[0][0];

      if(d>0)
      {
        if(_quad && !GMutils::compValueF(u,T(1))){
          T ww = _ww/(w+v), vv = _vv/(w+v);
          this->_p[1] = dS(p[1][0], p[0][1], _ww*_q[2]+_vv*_q3 );
          this->_p[2] = dS(p[1][0], p[0][1], _q[1]-(u*ww)*_q[2]+(u*ww)*_q3 );
          this->_p[3] = dS(p[1][0], p[0][1], _q[0]-(u*vv)*_q[2]+(u*vv)*_q3 );
        } else {
          this->_p[1] = dS(p[1][0], p[0][1], _q[2]); // dS(h_u)
          this->_p[2] = dS(p[1][0], p[0][1], _q[1]); // dS(h_v)
          this->_p[3] = dS(p[1][0], p[0][1], _q[0]); // dS(h_w)
        }
      }
    }

} // END namepace GMlib


#endif // GM_PARAMETRICS_SURFACES_SUBPATCHTRI_H

