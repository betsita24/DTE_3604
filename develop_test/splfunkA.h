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

#ifndef GM_FOCALCONVERTER_H
#define GM_FOCALCONVERTER_H


#include <stdvector.h>
#include <core/types/gmpoint.h>
#include <core/containers/gmdmatrix.h>


namespace GMlib {


  class  FocalConverter {
  public:
    FocalConverter();
   ~FocalConverter(){}

   Angle operator()(double b) const;

  protected:
    // Orginaldata
    DVector<double> br; // brennpunktverdier
    DVector<double> vi; // vinkelverdier

    std::vector<double> _t; // n+4 skjøtverdier (d=3)
    DVector<double>     _c; // n kontrollpunkt

    double            compAngle(double t) const;
    int               finnIndex( double t ) const;
    double            W( double, int i, int d ) const;
    Vector<double,4>  B( double t, int j ) const;
  }; // END class FocalConverter



  FocalConverter::FocalConverter():
    br{ 14,20,24,28,35,50,70,80,85,100,135,200,300,400,500,600},
    vi{114,94,84,75,63,46,34,30,28, 24, 18, 12,  8,  6,  5,  4}
  {
    _t = {14, 14, 14, 14, 24, 44, 70, 100, 150, 250, 400, 600, 600, 600, 600}; // 11+4=15 -> n=11

    DMatrix<double> A(16, 11, 0.0);
    _c.setDim(11);

    for(int i=0; i<br.getDim();i++) {
      double t = br[i];
      int j = finnIndex(t);
      Vector<double,4> b = B(t,j);
      A[i].insert(b,j-3);
    }

    DMatrix<double> AT = A;
    AT.transpose();
    DMatrix<double> AA = AT*A;
    AA.invert();
    DVector<double> bb = AT*vi;
    _c = AA*bb;
    std::cout << _c << std::endl;
  }


  double FocalConverter::compAngle( double t ) const{
    int i =  finnIndex(t);
    Vector<double,4> b = B(t, i);
    return _c[i-3]*b[0] + _c[i-2]*b[1] + _c[i-1]*b[2] + _c[i]*b[3];
  }


  Angle FocalConverter::operator()( double t ) const{
    return compAngle(t)*M_PI_180;
  }


  int FocalConverter:: finnIndex( double t ) const {
    int n = _c.getDim();
    for(int i=3; i<n; i++)
      if(t>=_t[i] && t<_t[i+1])
        return i;
    return n-1;
  }




  double FocalConverter:: W( double t, int i, int d ) const {
    return (t - _t[i])/(_t[i+d]-_t[i]);
  }



  Vector<double,4> FocalConverter:: B( double t, int i ) const {

    Vector<double,4> v;

    double w1i  = W(t,i,1);
    double w2i  = W(t,i,2);
    double w3i  = W(t,i,3);
    double w2i1 = W(t,i-1,2);
    double w3i1 = W(t,i-1,3);
    double w3i2 = W(t,i-2,3);

    double a = (1-w1i)*(1-w2i1);
    double b = (1-w1i)*w2i1 + w1i*(1-w2i);
    double c = w1i*w2i;

    v[0] = a*(1-w3i2);
    v[1] = a*w3i2 + b*(1-w3i1);
    v[2] = b*(w3i1) + c*(1-w3i);
    v[3] = c*w3i;

    return v;
  }

}   // END namespace GMlib

#endif // GM_FOCALCONVERTER_H
