/**********************************************************************************
**
** Copyright (C) 1994 - 2017 University of Tromsø - The Arctic University of Norway
** Contact: GMlib Online Portal at https://source.uit.no/gmlib/gmlib/wikis/home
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




#ifndef GM_PARAMETRICS_CURVES_CircleSpline_H
#define GM_PARAMETRICS_CURVES_CircleSpline_H


#include <parametrics/gmpcurve.h>

#include <parametrics//evaluators/gmerbsevaluator.h>


namespace GMlib {


  template <typename T>
  class CircleSpline : public PCurve<T,3> {
    GM_SCENEOBJECT(CircleSpline)

    struct PreBas  {
        Vector<T,3>   B;     //!< The B-function for a given sample value
        Vector<int,2> ind;   //!< The indices of the two arcs to compute
    };


    struct CpIndex : public std::vector<Vector<int,2>> {
    };                      //!<Indices of sample points affected by a given point


  public:
    struct ArcData {
      Point<T,3>           c;       // Center points for Arc (control curves)
      Vector<T,3>          d1[2];   // Angles, span of each intervall for two arcs
      Vector<T,3>          d2[2];   // Angles, span of each intervall for two arcs
      T                    r;       // Radius of the arcs
      T                    k;       // Kurvature square of arc
      Angle                a[2];    // Angles of each part of the arc.
    };

    friend
    std::ostream& operator<<(std::ostream& o, CircleSpline<T>::ArcData& ar)
    {o << " c: " << ar.c << " d1:" << ar.d1[0] << ", " << ar.d1[1] <<
                           " d2:" << ar.d2[0] << ", " << ar.d2[1] <<
                           " a:"  << ar.a[0] << ", " << ar.a[1] <<
                           " r:"  << ar.r << " k " << ar.k; return o;}

    CircleSpline(); // Dummy
    CircleSpline( PCurve<T,3>* g, int n);
    CircleSpline( const std::vector<Point<T,3>>& p, bool closed=false);
    CircleSpline( const CircleSpline<T>& copy );
    virtual ~CircleSpline();


    //****************************************
    //****** Virtual public functions   ******
    //****************************************

    // from SceneObject
    // The two first functions below are not meant for public use, they are for editing on the curve
    void                   edit( SceneObject *obj ) override;
    void                   replot() const override;
    void                   scale(const Point<float,3>& scale_factor, bool propagate = true ) override;

    // from PCurve
    bool                   isClosed() const override;
//    void                   sample(int m, int d) override;

  protected:

    // Protected intrinsic data for the curve

    PCurve<T,3>*                  _origin;     //!< Optional - Original curve (to copy)
    std::vector<Point<T,3>>       _pt;         //!< The points for Arc (3 point for each control curves)
    std::vector<T>                _t;          //!< knot vector

    std::vector<ArcData>          _a;          //!< Arc data conected to each point, _pt[i]
    bool                          _cl;         //!< closed (or open) curve?

    BasisEvaluator<long double>*  _evaluator;  //!< Evaluator for Expo-rational B-functions

    // Pre-evaluation and visualization
    mutable CpIndex               _cp_index;   //!< Indices of sample points affected by the local arc curves.
                                               //!< I.e. _cp_index[local curve nr.][start, end - index in _visu]
    mutable std::vector<int>      _local_change; //!< The index of the points that has changed

    // Pre-evaluated B-function at sample points
    mutable std::vector<PreBas>   _pre_basis;  //!< Pre evaluated b-functions

    // Special action to handle interactive scaling
    bool                          _is_scaled {false};
    Vector<float,3>               _scale;


    // Virtual functions from PCurve, which have to be implemented locally
    void                   eval( T t, int d = 0, bool l = false ) const override;
    T                      getEndP()   const override;
    T                      getStartP() const override;

    // Local help functions
    Vector<T,3>&           getB(T t, int k, int d) const;


  private:
    // Local help functions

    DVector<Vector<T,3>>&  evalArc(ArcData ad, T t, int d, int j) const;

    void                   makeArc( const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3,
                                    Point<T,3>& c, Vector<T,3>& d1, Vector<T,3>& d2, Vector<T,3>& n1, Vector<T,3>& n2,
                                    T& r, T&k, Angle& a1, Angle& a2);
    void                   makeArc1(const Point<T,3>& p1, const Point<T,3>& p2,
                                    Vector<T,3>& d1, Vector<T,3>& d2, T& r, T& k, Angle& a, Point<T,3>& c);
    void                   makeArc2(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3,
                                    Point<T,3>& c, Vector<T,3>& d1, Vector<T,3>& d2, Vector<T,3>& n1, Vector<T,3>& n2,
                                    T& r, T& k, Angle& a1, Angle& a2);
    bool                   isOnLine(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3);

    void                   generateKnotVector(std::vector<T>& t, const std::vector<ArcData>& a, bool closed);

    void                   updateSamples() const;

    void                   init(bool closed);

  }; // END class CircleSpline




} // END namepace GMlib

// Include CircleSpline class function implementations
#include "circlespline.c"


#endif // GM_PARAMETRICS_CURVES_CircleSpline_H


