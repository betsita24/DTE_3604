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

#ifndef GM_PARAMETRICS_SURFACES_PSimpleSurf_H
#define GM_PARAMETRICS_SURFACES_PSimpleSurf_H


#include <parametrics/gmpsurf.h>
#include <parametrics/surfaces/gmpsubsurf.h>

#include <stdvector.h>


namespace GMlib {

  template <typename T>
  class PSimpleSurf : public PSurf<T,3> {
    GM_SCENEOBJECT(PSimpleSurf)
  public:
    PSimpleSurf( PSurf<T,3>* cu, int n1, int n2);

    virtual ~PSimpleSurf();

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
    void localSimulate(double dt) override;

    // Protected data for the curve
    PSurf<T,3>*               _surf;
    DMatrix<PSurf<T,3>*>      _c;
    std::vector<T>            _u;
    std::vector<T>            _v;
    bool                      _closed_u;
    bool                      _closed_v;

    // Help functions
    Vector<T,3> B( T t, T s, int d ) const;

  }; // END class PSimpleSurf






  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    PSimpleSurf<T>::PSimpleSurf( PSurf<T,3>* surf, int n1, int n2) {

      _surf = surf;

      _closed_u = surf->isClosedU();
      _closed_v = surf->isClosedV();

      if(_closed_u) n1++;
      if(_closed_v) n2++;

      // Make knot vector u-dir
      _u.resize(n1+2);
      _u[0] = _u[1] = surf->getParStartU();
      for(int i=2; i < n1; i++)
        _u[i] = _u[1] + (i-1)*surf->getParDeltaU()/(n1-1);
      _u[n1+1] = _u[n1] = surf->getParEndU();
      if(_closed_u){
        _u[0] = 2*_u[1] - _u[2];
        _u[n1+1] = _u[n1] + _u[2] - _u[1];
      }

      // Make knot vector v-dir
      _v.resize(n2+2);
      _v[0] = _v[1] = surf->getParStartV();
      for(int i=2; i < n2; i++)
        _v[i] = _v[1] + (i-1)*surf->getParDeltaV()/(n2-1);
      _v[n2+1] = _v[n2] = surf->getParEndV();
      if(_closed_v){
        _v[0] = 2*_v[1] - _v[2];
        _v[n2+1] = _v[n2] + _v[2] - _v[1];
      }

      // Create the inner surface patches
      _c.setDim(n1,n2);
      int i, j;
      for( i = 0; i < n1-1; i++ ) {    // locals should be -1, and then later handle the edges.
        for( j = 0; j < n2-1; j++ ) {
          _c[i][j] = new PSubSurf<T>( _surf, _u[i], _u[i+2], _u[i+1], _v[j], _v[j+2], _v[j+1] );
          this->insert( _c[i][j] );
          _c[i][j]->toggleDefaultVisualizer();
          _c[i][j]->setMaterial(GMlib::GMmaterial::gold());
          _c[i][j]->sample(20,20,1,1);
          _c[i][j]->toggleCollapsed();
        }

        if( _closed_v )
          _c[i][j] = _c[i][0];
        else {
          _c[i][j] = new PSubSurf<T>( _surf, _u[i], _u[i+2], _u[i+1], _v[j], _v[j+2], _v[j+1] );
          this->insert( _c[i][j] );
          _c[i][j]->toggleDefaultVisualizer();
          _c[i][j]->setMaterial(GMlib::GMmaterial::gold());
          _c[i][j]->sample(20,20,1,1);
          _c[i][j]->toggleCollapsed();
        }
      }

      if( _closed_u )
        for( j = 0; j < n2; j++ )
          _c[i][j] = _c[0][j];
      else{
        for( j = 0; j < n2; j++ ) {
          _c[i][j] = new PSubSurf<T>( _surf, _u[i], _u[i+2], _u[i+1], _v[j], _v[j+2], _v[j+1] );
          this->insert( _c[i][j] );
          _c[i][j]->toggleDefaultVisualizer();
          _c[i][j]->setMaterial(GMlib::GMmaterial::gold());
          _c[i][j]->sample(20,20,1,1);
          _c[i][j]->toggleCollapsed();
        }
      }
  }




    template <typename T>
    PSimpleSurf<T>::~PSimpleSurf() {

    }





    //*************************************************
    // Overrided public virtual functons from PCurve **
    //*************************************************


    template <typename T>
    bool PSimpleSurf<T>::isClosedU()  const {
      return _closed_u;
    }


    template <typename T>
    bool PSimpleSurf<T>::isClosedV()  const {
      return _closed_v;
    }


    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************



    template <typename T>
    inline
    void PSimpleSurf<T>::eval( T u, T v, int d1, int d2, bool /*lu*/, bool /*lv*/) const {

      this->_p.setDim( d1+1, d2+1 );

      unsigned int i=1;
      for(; i<_u.size()-3; i++)
        if(u>= _u[i] && u<_u[i+1]) break;
      unsigned int j=1;
      for(; j<_v.size()-3; j++)
        if(v>= _v[j] && v<_v[j+1]) break;

      T su1 = 1/(_u[i+1]-_u[i]);
      T sv1 = 1/(_v[j+1]-_v[j]);
      T u1 = (u-_u[i])*su1;
      T v1 = (v-_v[j])*sv1;

      Vector<T,3> bu = B(u1,su1,d1);
      Vector<T,3> bv = B(v1,sv1,d2);

      DMatrix<Vector<T,3>> p11 = _c(i-1)(j-1)->evaluateParent( u, v, d1, d2 );
      DMatrix<Vector<T,3>> p12 = _c(i-1)(j)->evaluateParent( u, v, d1, d2 );
      DMatrix<Vector<T,3>> p21 = _c(i)(j-1)->evaluateParent( u, v, d1, d2 );
      DMatrix<Vector<T,3>> p22 = _c(i)(j)->evaluateParent( u, v, d1, d2 );

      this->_p[0][0] = ((1-bu[0])*(1-bv[0]))*p11[0][0] + ((1-bu[0])*(bv[0]))*p12[0][0] +
                         ((bu[0])*(1-bv[0]))*p21[0][0] +   ((bu[0])*(bv[0]))*p22[0][0];
      this->_p[0][1] = ((1-bu[0])*(1-bv[0]))*p11[0][1] + ((1-bu[0])*(bv[0]))*p12[0][1] +
                         ((bu[0])*(1-bv[0]))*p21[0][1] +   ((bu[0])*(bv[0]))*p22[0][1] +
                       ((1-bu[0])* (-bv[1]))*p11[0][0] + ((1-bu[0])*(bv[1]))*p12[0][0] +
                         ((bu[0])* (-bv[1]))*p21[0][0] +   ((bu[0])*(bv[1]))*p22[0][0];
      this->_p[1][0] = ((1-bu[0])*(1-bv[0]))*p11[1][0] + ((1-bu[0])*(bv[0]))*p12[1][0] +
                         ((bu[0])*(1-bv[0]))*p21[1][0] +   ((bu[0])*(bv[0]))*p22[1][0] +
                        ((-bu[1])*(1-bv[0]))*p11[0][0] +  ((-bu[1])*(bv[0]))*p12[0][0] +
                         ((bu[1])*(1-bv[0]))*p21[0][0] +   ((bu[1])*(bv[0]))*p22[0][0];
    }


    template <typename T>
    T PSimpleSurf<T>::getStartPU() const {
      return _u[1];
    }


    template <typename T>
    T PSimpleSurf<T>::getEndPU() const {
      return _u[_u.size()-2];
    }


    template <typename T>
    T PSimpleSurf<T>::getStartPV() const {
      return _v[1];
    }


    template <typename T>
    T PSimpleSurf<T>::getEndPV() const {
      return _v[_v.size()-2];
    }


    template <typename T>
    void PSimpleSurf<T>::localSimulate(double dt)  {

        _c[3][3]->rotateParent(dt,Vector<float,3>(0,0,1));
        this->setEditDone();
    }


    //******************************************************
    // Help functions **
    //******************************************************


    template <typename T>
    inline
    Vector<T,3> PSimpleSurf<T>:: B( T t, T s, int/* d*/) const {

      Vector<T,3> r;
      r[0] = 3*t*t - 2*t*t*t;
      r[1] = (6*t   - 6*t*t)*s;
      r[2] = (6 - 12*t)*s*s;
      return r;
    }

} // END namespace GMlib

#endif // GM_PARAMETRICS_SURFACES_PSimpleSurf_H
