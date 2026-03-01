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

#ifndef GM_PARAMETRICS_CURVES_SubDivCu_H
#define GM_PARAMETRICS_CURVES_SubDivCu_H


#include <parametrics/gmpcurve.h>

#include <stdvector.h>


using namespace GMlib;

  template <typename T>
  class SubDivCu : public PCurve<T,3> {
    GM_SCENEOBJECT(SubDivCu)
  public:
    SubDivCu( const DVector<Vector<T,3>>& c);

    virtual ~SubDivCu();

    bool                isClosed() const override;
    void                sample(int k, int d=0) override;

  protected:
    // Virtual function from PCurve that has to be implemented locally
    void                eval(T t, int d, bool l) const override;
    T                   getStartP() const override;
    T                   getEndP()   const override;

    // Protected data for the curve
    DVector<Vector<T,3>>     _c;


    // Help functions
    void laneRF(const DVector<Vector<T,3>>& p, int k, int d);
    int  doublePart( std::vector<DVector<Vector<T,3>>>& p, int n);
    void smoothPCl( std::vector<DVector<Vector<T,3>>>& p, int n, int d);
  }; // END class SubDi vCu






  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    SubDivCu<T>::SubDivCu(  const DVector<Vector<T,3>>& c ) {
      _c = c;
    }





    template <typename T>
    SubDivCu<T>::~SubDivCu() {

    }





    template <typename T>
    bool SubDivCu<T>::isClosed() const{
      return true;
    }


    template <typename T>
    void SubDivCu<T>::sample(int k, int d){

      _visu.resize(2);
      laneRF(_c, int k, int d);

      SceneObject::replot();
      this->setEditDone();
    }


    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************

    template <typename T>
    void SubDivCu<T>::eval( T t, int d, bool /*l*/ ) const {

      this->_p.setDim( d + 1 );

    }


    template <typename T>
    T SubDivCu<T>::getStartP() const {
      return 0;
    }


    template <typename T>
    T SubDivCu<T>::getEndP() const {
      return 1;
    }


    //******************************************************
    // Help functions **
    //******************************************************



    template <typename T>
    void SubDivCu<T>::laneRF(const DVector<Vector<T,3>>& p, int k, int d){

      int n = p.getDim();
      int m = pow(2,k)*n+1;

      std::vector<DVector<Vector<T,3>>>& g = _visu[0].sample_val;
      for(int i=0; i<n; i++)
        g[i][0] = p[i];
      g[n++] = p[0][0];

      for(int i=0; i<k; i++){
        n = doublePart(g, n);
        smoothPCl(g, n, d);
      }

      for(int i=0; i<m;i++)
        _visu[0].sur_sphere += g[i][0];
      SceneObject::setSurroundingSphere(_visu[0].sur_sphere);
    }



    template <typename T>
    int SubDivCu<T>::doublePart( std::vector<DVector<Vector<T,3>>>& p, int n){
      for(int i=n-1; i>0; i--){
        p[2*i][0] = p[i][0];
        p[2*i-1][0] = (p[i][0]+p[i+1][0])/2;
      }
      return 2*n-1;
    }




    template <typename T>
    void SubDivCu<T>::smoothPCl(std::vector<DVector<Vector<T,3>>>& p, int n, int d){
      for(int j=1; j<d; j++){
        for(int i=0; i<n-1; i++)
          p[i][0] = (p[i]+p[i+1])/2;
        p[n-1] = p[0];
      }
    }





#endif // GM_PARAMETRICS_CURVES_SubDivCu_H
