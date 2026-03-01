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


#include "circlespline.h"

#include <parametrics/evaluators/gmevaluatorstatic.h>


//#include "gmparc.h"
//#include "gmpbeziercurve.h"
//#include "gmpsubcurve.h"

#include <core/utils/gmcolor.h>


namespace GMlib {


//*****************************************
// Constructors and destructor           **
//*****************************************


  template <typename T>
  inline
  CircleSpline<T>::CircleSpline(){

    init(false);
  }



  /*! CircleSpline<T>::CircleSpline( PCurve<T,3>* g, int n, bool cu_len)
   *  \brief Constructor copy curve g, using SubCurves
   *
   *  Making an ordinary blending-spline curve (ERBS)
   *
   *  \param g      The original curve to copy
   *  \param n      The number of local curves to use
   *  \param cu_len Whether we use uniform sampling (false - default value), or curve length sampling (true)
   */
  template <typename T>
  inline
  CircleSpline<T>::CircleSpline(PCurve<T,3>* g, int n) {

    g->setDerived(this);
    _origin     = g;
    init(g->isClosed());

    // Make sample points
    T dt = g->getParDelta()/(n-1);
    int n1 = g->isClosed()? n-1 : n;
    std::vector<Point<T,3>> p(n1);

    for(int i=0; i<n1; i++)
      p[i] = (*g)(g->getParStart() + i*dt);

    // Make local curves.
    _a.resize(p.size());
    ArcData& a = _a[0];
    if(!_cl)
      makeArc(p[0], p[0], p[1], a.c, a.d1[0], a.d2[0], a.d1[1], a.d2[1], a.r, a.k, a.a[0], a.a[1]);
    else
      makeArc(p.back(), p[0], p[1], a.c, a.d1[0], a.d2[0], a.d1[1], a.d2[1], a.r, a.k, a.a[0], a.a[1]);

    for( int i = 1; i < p.size()-1; i++ ) {
      ArcData& b = _a[i];
      makeArc(p[i-1], p[i], p[i+1], b.c, b.d1[0], b.d2[0], b.d1[1], b.d2[1], b.r, b.k, b.a[0], b.a[1]);
    }

    ArcData& c = _a[p.size()-1];
    if(!_cl)
      makeArc(p[p.size()-2], p.back(), p.back(), c.c, c.d1[0], c.d2[0], c.d1[1], c.d2[1], c.r, c.k, c.a[0], c.a[1]);
    else
      makeArc(p[p.size()-2], p.back(), p[0], c.c, c.d1[0], c.d2[0], c.d1[1], c.d2[1], c.r, c.k, c.a[0], c.a[1]);

    generateKnotVector(g, n, isClosed());
  }




  /*! CircleSpline<T>::CircleSpline(PCurve<T,3>* g, int n, int d, bool cu_len)
   *  \brief Constructor copy curve g, using BezierCurves
   *
   *  Making an ordinary blending-spline curve (ERBS)
   *
   *  \param g      The original curve to copy
   *  \param n      The number of local curves to use
   *  \param n      The polynomial degree of the Bezier curves
   *  \param cu_len Whether we use uniform sampling (false), or curve length sampling (true)
   */
  template <typename T>
  inline
  CircleSpline<T>::CircleSpline( const std::vector<Point<T,3>>& p, bool closed ) {

    _pt = p;
    _origin = nullptr;
    init(closed);


    // Make local curves.
    _a.resize(p.size());
    ArcData& a = _a[0];
    if(!closed)
      makeArc(p[0], p[0], p[1], a.c, a.d1[0], a.d2[0], a.d1[1], a.d2[1], a.r, a.k, a.a[0], a.a[1]);
    else
      makeArc(p.back(), p[0], p[1], a.c, a.d1[0], a.d2[0], a.d1[1], a.d2[1], a.r, a.k, a.a[0], a.a[1]);
//std::cout << std::setprecision(2) << a << std::endl;

    for( int i = 1; i < p.size()-1; i++ ) {
      ArcData& b = _a[i];
      makeArc(p[i-1], p[i], p[i+1], b.c, b.d1[0], b.d2[0], b.d1[1], b.d2[1], b.r, b.k, b.a[0], b.a[1]);
//std::cout << b << std::endl;
    }

    ArcData& c = _a[p.size()-1];
    if(!closed)
      makeArc(p[p.size()-2], p.back(), p.back(), c.c, c.d1[0], c.d2[0], c.d1[1], c.d2[1], c.r, c.k, c.a[0], c.a[1]);
    else
      makeArc(p[p.size()-2], p.back(), p[0], c.c, c.d1[0], c.d2[0], c.d1[1], c.d2[1], c.r, c.k, c.a[0], c.a[1]);
//std::cout << c << std::endl;

    generateKnotVector(_t, _a, closed);

for( int i = 0; i < _pt.size(); i++ )
        this->insert( new Selector<T,3>(_pt[i], i, this, 0.5, GMcolor::aquaMarine()));


  }






  /*! CircleSpline<T>::CircleSpline(int n, PCurve<T,3>* g, bool cu_len)
   *  \brief The copy constructor.
   *
   *  Making an ordinary blending-spline curve (ERBS)
   *
   *  \param copy   The CircleSpline to copy
   */
  template <typename T>
  inline
  CircleSpline<T>::CircleSpline( const CircleSpline<T>& copy ) : PCurve<T,3>( copy ) {

      init(copy._cl);
      _origin = copy._origin;
      _pt     = copy._pt;
      _t      = copy._t;
      _a      = copy._a;
  }





  template <typename T>
  CircleSpline<T>::~CircleSpline() {

    if( _evaluator )
      delete _evaluator;
  }




  //*********************************
  //**   Public local functons     **
  //*********************************





  template <typename T>
  inline
  void CircleSpline<T>::edit( SceneObject *obj )
  {
//      if(obj->getName() == _origin->getName()) {
//          int m = this->getNumSamples();
//          int d = this->getNumDerivatives();
//          if(_origin->isClosed() != this->isClosed()) { // from closed to open etc.
//              _origin->sample(m, d);
//              _cl = _origin->isClosed();
//              generateKnotVector(_origin, _c.getDim(), isClosed());
//              // Now - uppdate local curves.
//              for( int i = 0; i < _c.getDim(); i++ )
//                  _c[i]->openClosedChanged(_t[i], _t[i+1], _t[i+2]);
//          }
//          sample(m, d);
//          for(int j=0; j<_c.getDim(); j++)
//              _c[j]->edit(obj);
//      }
//      else {
//          int i = obj->getNumber();
//          if(i >= 0) {
//              for(uint j=0; j<_local_change.size(); j++)
//                  if(i == _local_change[j]) return;
//              _local_change.push_back(i);
//              this->setEditDone();
//          }
//          if( this->_parent && !(obj->getName() == _origin->getName()))
//              this->_parent->edit( this );
//      }
  }





  // This function is not meant for public use

  /*! void CircleSpline<T>::replot()
   *  \brief Not for public use
   *
   *  To replot after object editing or shape changing else,
   *  therefor, this function is not meant for public use
   */
  template <typename T>
  void CircleSpline<T>::replot() const {

//      updateSamples();
      PCurve<T,3>::replot();
  }




  /*! void CircleSpline<T>::scale(const Point<float,3>& scale_factor)
   *  \brief Pending Documentation
   *
   *  ( Only geometry )
   */
  template <typename T>
  void CircleSpline<T>::scale(const Point<float,3>& scale_factor, bool propagate) {

    _scale %= scale_factor;

    if(propagate) {
      if(this->_parent )
        this->_parent->edit( this );
    }
    _is_scaled        = true;
    this->_dir_length = -1;
  }



  //*****************************************************
  // Overrided (protected) virtual functons from PSurf **
  //*****************************************************



  template <typename T>
  void CircleSpline<T>::eval( T t, int d, bool left ) const
  {
    this->_p.setDim( d + 1 );

    int k = EvaluatorStatic<T>::knotIndex(_t, t, 1, left);

    T dt = _t[k+1] - _t[k];
    T tl = (t - _t[k])/dt;

    // Evaluating first Local Arc
    DVector<Vector<T,3>> c0 = evalArc(_a[k-1], tl, d, 1);

    // If t == _t[k], the sample is at the knot, set the values to the values of the first Arc.
    if(std::abs(tl) < 1e-4) { this->_p = c0; return; }

    // Evaluating second Local Arc @
    DVector<Vector<T,3>> c1 = evalArc(_a[k], tl, d, 0);

    // Blend c0 and c1
    Vector<T,3>& B = getB(t, k, d);
    Vector<T,3> a = c1[0] - c0[0];
    this->_p[0] = c0[0]+B[0]*a;
    if(d>0) {
      Vector<T,3> b = c1[1] - c0[1];
      this->_p[1] = (c0[1] + B[1]*a + B[0]*b)/dt;
      if(d>1)
        this->_p[2] = (c0[2] + B[2]*a + (2*B[1])*b + B[0]*(c1[2] - c0[2]))/(dt*dt);
    }
  }




  template <typename T>
  inline
  DVector<Vector<T,3>>& CircleSpline<T>::evalArc(ArcData ad, T t, int d, int j) const {

    static DVector<Vector<T,3>> c;
    c.setDim(d+1);

    T r   = ad.a[j].getRad();
    T ang = t * r;

    if(ad.r<0) {                      //straight line
      c[0] = ad.c+ang*ad.d2[j];
      if(d >0) {
        c[1] = ad.d2[j]/r;
        if(d>1)
          c[2] = {0,0,0};
      }
    } else {                          // Arc
      T ca = cos(ang);
      T sa = sin(ang);
      T b1 = ad.r*sa;
      c[0] = ad.c - ca*ad.d1[j] + b1*ad.d2[j];
      if(d >0) {
        T b2 = ad.r*ca;
        c[1] = (sa*ad.d1[j] + b2*ad.d2[j])/r;
        if(d>1)
          c[2] = ca*ad.d1[j] - b1*ad.d2[j]/(r*r);
      }
    }
    return c;
  }




  template <typename T>
  inline
  Vector<T,3>& CircleSpline<T>::getB(T t, int k, int d) const {

    static Vector<T,3> B;

    _evaluator->set( _t[k], _t[k+1] - _t[k] );
    B[0] = (*_evaluator)(t);
    switch(d) {
      case 2: B[2] = _evaluator->getDer2();
      case 1: B[1] = _evaluator->getDer1();
    }
    return B;
  }




  template <typename T>
  T CircleSpline<T>::getStartP() const {
    return _t[1];
  }



  template <typename T>
  T CircleSpline<T>::getEndP() const {
    return _t.back();
  }





  template <typename T>
  inline
  bool CircleSpline<T>::isClosed() const {

    return _cl;
  }





  template <typename T>
  inline
  void CircleSpline<T>::generateKnotVector(std::vector<T>& t, const std::vector<ArcData>& a, bool closed) {

    int n = a.size();
    _t.resize(n+2);
    _cl = closed;

    if(closed) {
      _t[1] = T(0);                               // Set the start knot
      for(int i = 2; i <= n; i++) {
        T a1 = (a[i-2].r >0 ? a[i-2].r : T(1))  * a[i-2].a[1].getRad();
        T a2 = (a[i-1].r >0 ? a[i-1].r : T(1))  * a[i-1].a[0].getRad();
            _t[i] = _t[i-1] + (a1+a2)/2;          // Set the "step"-knots
      }
      T a1 = (a[n-1].r >0 ? a[n-1].r : T(1))  * a[n-1].a[1].getRad();
      T a2 = (a[0].r   >0 ? a[0].r   : T(1))  *   a[0].a[0].getRad();
          _t[0]   = _t[1] - (a1+a2)/2;            // Set the first knot
      _t[n+1] = _t[n] + (a1+a2)/2;                // Set the end knot
    }
    else {
      _t[0] = _t[1] = T(0);                       // Set the start knots
      for(int i = 2; i < n; i++) {
        T a1 = (a[i-2].r >0 ? a[i-2].r : T(1))  * a[i-2].a[1].getRad();
        T a2 = (a[i-1].r >0 ? a[i-1].r : T(1))  * a[i-1].a[0].getRad();
            _t[i] = _t[i-1] + (a1+a2)/2;          // Set the "step"-knots
      }
      T a1 = (a[n-2].r >0 ? a[n-2].r : T(1))  * a[n-2].a[1].getRad();
      T a2 = (a[n-1].r >0 ? a[n-1].r : T(1))  * a[n-1].a[0].getRad();
          _t[n] = _t[n+1] = _t[n-1] + (a1+a2)/2;  // Set the end knots
    }
  }





  //**************************************************
  // Overrided (public) virtual functons from PSurf **
  //**************************************************


  /*! void CircleSpline<T>::sample( int m, int d )
   *  To sample and plot the curve.
   *
   *  \param  m  The number of samples to make
   *  \param  d  The number of derivatives to compute
   */
//  template <typename T>
//  void CircleSpline<T>::sample(int m, int d) {

//    this->_checkSampleVal( m, d );

//    for(unsigned int i=1; i < this->_visu.size(); i++)
//       this->cleanVisualizers(i);

//      // Make partitions, the parameter values and pre-evaluated b-functions for each partition
//    makePartition( m );
////    prepareSampling(d);
//    preSample(d);
//    this->prepareVisualizers();
//    this->setEditDone();
//  }








  /*! void  CircleSpline<T>::updateSamples() const
   *  \brief Private, not for public use
   *
   *  Update affected sample points for all partitions when some local curves has mover or rotated ...
   */
  template <typename T>
  void  CircleSpline<T>::updateSamples() const {
//      if(_local_change.size() > 0) {
//          int k = _local_change.back();
//          std::vector<CpIndex> ind;
//          ind.resize(_pre_basis.size());
//          for(unsigned int i=0; i<ind.size(); i++) // for all partisions
//            if(_cp_index[k][i][1]>=0)
//                ind[i].push_back(_cp_index[k][i]);
//          _c[k]->updateMat();
//          _local_change.pop_back();
//          while(!_local_change.empty()) { // for all changed curves
//              k = _local_change.back();
//              CpIndex lc_ind = _cp_index[k];
//              for(unsigned int i=0; i<ind.size(); i++){ // for all partisions
//                  if(_cp_index[k][i][1]>=0) {
//                      if(ind[i].getDim()==0)
//                          ind[i].push_back(_cp_index[k][i]);
//                      else {
//                          int r = ind[i].getDim();
//                          for(int j=0; j<r; j++) { //for all interval i partision
//                              int s = isIntersecting(ind[i][j], lc_ind[i]);
//                              if(s==0) ind[i].push_back(lc_ind[i]);
//                              else if(s==2) ind[i][j]    = lc_ind[i];
//                              else if(s==3) ind[i][j][0] = lc_ind[i][0];
//                              else if(s==4) ind[i][j][1] = lc_ind[i][1];
//                          }
//                      }
//                  }
//              }
//              _c[k]->updateMat();
//              _local_change.pop_back();
//          }
//          for(unsigned int i=0; i<this->_visu.size(); i++) {  // for all partisions
//              for(int j=0; j<ind[i].getDim(); j++){
//                  for(int k = ind[i][j][0]; k <= ind[i][j][1]; k++){
//                      multEval( this->_visu[i].sample_val[k], _pre_basis[i][k].B, _pre_basis[i][k].ind, k, i);
//                  }
//              }
//          }
//      }
  }





    //***************************************
    //**   Local (private) help functons   **
    //***************************************

  /*! void  CircleSpline<T>::init(bool closed)
   *  \brief Private, not for public use
   *
   *  Default initiation for the constructors
   *
   *  \param[in]  closed   whether the curve is closed or not
   */
  template <typename T>
  void CircleSpline<T>::init(bool closed) {

    this->_type_id = GM_SO_TYPE_CURVE_BLENDSPLINE;
    _cl            = closed;
    _evaluator     = new ERBSEvaluator<long double>();
  }






  /*! void  CircleSpline<T>::makeArc(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3, Point<T,3>& c, Vector<T,3>& d1, Vector<T,3>& d2, Vector<T,3>& n1, Vector<T,3>& n2, T& r, T& k, Angle& a1, Angle& a2)
   *  \brief Private, for constructor
   *
   *  Default initiation for the constructors
   *
   *  \param[in]   p1   First point
   *  \param[in]   p2   Second point
   *  \param[in]   p3   Third point
   *  \param[out]  d1   First radius vector(p1 to center point)
   *  \param[out]  d2   Orthonormal vector to first radius vector
   *  \param[out]  d1   Second radius vector(p2 to center point)
   *  \param[out]  d2   Orthonormal vector to second radius vector
   *  \param[out]  r    Radius (negative if infinity)
   *  \param[out]  k    Square of curvature
   *  \param[out]  a1   domain of first segment (angle - p1 to p2)
   *  \param[out]  a2   domain of second segment (angle - p2 to p3)
   */
  template <typename T>
  inline
  void CircleSpline<T>::makeArc(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3,
                              Point<T,3>& c, Vector<T,3>& d1, Vector<T,3>& d2, Vector<T,3>& n1, Vector<T,3>& n2,
                              T& r, T& k, Angle& a1, Angle& a2) {

    if(p1 == p2)
      makeArc1(p2,p3,n1,n2,r,k,a2,c);
    else if(p2==p3)
      makeArc1(p1,p2,d1,d2,r,k,a1,c);
    else if(isOnLine(p1,p2,p3))
      makeArc2(p1,p2,p3,c,d1,d2,n1,n2,r,k,a1,a2);
    else {
      Point<T,3>  p = 0.5*(p1+p2);
      d2  = (p2-p1);
      d1  = (p3-p2);
      d1 -= ((d1*d2)/(d2*d2))*d2;
      Vector<T,3> a = p-p1;
      Vector<T,3> b = p-p3;
      float x = 0.5*(b*b-a*a)/((p3-p1)*d1);
      c  = p + x*d1;                        // Center point of Arc

      d1 = c-p1;                            // First radius vector
      r  = d1*d1;                           // Radius square of arcs
      d2 -= ((d1*d2)/r)*d1;
      d2.normalize();                       // Unit vector normal to first radius vector

      n1 = c-p2;                            // Second radius vector
      n2 = p3-p2;
      n2 -= ((n1*n2)/r)*n1;                 // Unit vector normal to second radius vector
      n2.normalize();

      k  = 1/r;                             // Kurvature square of arcs
      r  = sqrt(r);                         // Radius of Arc

      UnitVector<T,3> r1 = p1-c;
      UnitVector<T,3> r2 = p2-c;
      UnitVector<T,3> r3 = p3-c;
      a1 = acos(r1*r2);                     // domain of first part
      a2 = acos(r2*r3);                     // domain of second part
    }
  }




  /*! void  CircleSpline<T>::makeArc1(const Point<T,3>& p1, const Point<T,3>& p2, Vector<T,3>& d1, Vector<T,3>& d2, T& r, T& k, Angle& a, Point<T,3>& c)
   *  \brief Private, for constructor
   *
   *  Default initiation for the constructors
   *
   *  \param[in]   p1   First point
   *  \param[in]   p2   Second point
   *  \param[out]  d1   Radius vector
   *  \param[out]  d2   Orthonormal vector to radius vector
   *  \param[out]  r    Radius (negative if infinity)
   *  \param[out]  k    Square of curvature
   *  \param[out]  a    domain (angle)
   */
  template <typename T>
  inline
  void CircleSpline<T>::makeArc1(const Point<T,3>& p1, const Point<T,3>& p2,
                                 Vector<T,3>& d1, Vector<T,3>& d2, T& r, T& k, Angle& a, Point<T,3>& c) {

    r  = -T(1);                         // Radius of Arc (mark that it is infinity)
    k  =  T(0);                         // Kurvature square of arcs

    c   = p1;
    d2  = (p2-p1);
    d1  = Point<T,3>(T(0), T(0), T(0)); // Radius vector (zero)
    a   = d2.getLength();               // domain
    d2.normalize();                     // Unit vector normal to  radius vector
  }





  /*! void  CircleSpline<T>::makeArc2(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3, Point<T,3>& c, Vector<T,3>& d1, Vector<T,3>& d2, Vector<T,3>& n1, Vector<T,3>& n2, T& r, T& k, Angle& a1, Angle& a2, Point<T,3>& c)
   *  \brief Private, for constructor
   *
   *  Default initiation for the constructors
   *
   *  \param[in]   p1   First point
   *  \param[in]   p2   Second point
   *  \param[in]   p3   Third point
   *  \param[out]  d1   First radius vector(p1 to center point)
   *  \param[out]  d2   Orthonormal vector to first radius vector
   *  \param[out]  d1   Second radius vector(p2 to center point)
   *  \param[out]  d2   Orthonormal vector to second radius vector
   *  \param[out]  r    Radius (negative if infinity)
   *  \param[out]  k    Square of curvature
   *  \param[out]  a1   domain of first segment (p1 to p2)
   *  \param[out]  a2   domain of second segment (p2 to p3)
   */
  template <typename T>
  inline
  void CircleSpline<T>::makeArc2(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3,
                              Point<T,3>& c, Vector<T,3>& d1, Vector<T,3>& d2, Vector<T,3>& n1, Vector<T,3>& n2,
                              T& r, T& k, Angle& a1, Angle& a2) {

    r  = -T(1);                          // Radius of Arc (mark that it is infinity)
    k  = T(0);                           // Kurvature square of arcs

    c   = p1;
    d2  = (p2-p1);
    d1  = Point<T,3>(T(0), T(0), T(0));  // First radius vector (zero)
    a1  = d2.getLength();                // domain of first part
    d2.normalize();                      // Unit vector normal to first radius vector

    n2  = (p3-p2);
    n1  = Point<T,3>(T(0), T(0), T(0));  // Second radius vector (zero)
    a2  = n2.getLength();                // domain of second part
    n2.normalize();                      // Unit vector normal to second radius vector
  }




  /*! bool CircleSpline<T>::isOnLine(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3)
   *  \brief Private, for constructor
   *
   *  Default initiation for the constructors
   *
   *  \param[in]  p1   First point
   *  \param[in]  p2   Second point
   *  \param[in]  p3   Third point
   */
  template <typename T>
  inline
  bool CircleSpline<T>::isOnLine(const Point<T,3>& p1, const Point<T,3>& p2, const Point<T,3>& p3) {

      UnitVector<T,3> d1  = (p2-p1);
      UnitVector<T,3> d2  = (p3-p2);

      double co = fabs(d1*d2);

      if(co > 0.999)
        return true;
      else
        return false;
  }

} // END namespace GMlib


