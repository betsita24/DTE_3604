/**********************************************************************************
**                                                                               **
** En enkel test på oppgave gitt som er bli gitt til studentene,                 **
** Minste kvadrater og vanlig opprettelse er implementert                        **                          **
**                                                                               **
**********************************************************************************/

#ifndef GM_PARAMETRICS_CURVES_Simple2DBsplCurve_H
#define GM_PARAMETRICS_CURVES_Simple2DBsplCurve_H


#include <parametrics/gmpcurve.h>

#include <stdvector.h>


using namespace GMlib;

  template <typename T>
  class Simple2DBsplCurve : public PCurve<T,3> {
    GM_SCENEOBJECT(Simple2DBsplCurve)
  public:
    Simple2DBsplCurve( const DVector<Vector<T,3>>& c);
    Simple2DBsplCurve( const DVector<Vector<T,3>>& p, int n);
    Simple2DBsplCurve( const DVector<Vector<T,3>>& p,
                       const std::vector<T>& t, const std::vector<T>& x, int n);

    virtual ~Simple2DBsplCurve();

  protected:
    // Virtual function from PCurve that has to be implemented locally
    void                eval(T t, int d, bool l) const override;
    T                   getStartP() const override;
    T                   getEndP()   const override;

    // Protected data for the curve
    DVector<Vector<T,3>>     _c;
    std::vector<T>           _t;

    // Help functions
    T    W(T t, int i, int d) const;
    void B( DVector<T>& v, T t, int j) const;

  }; // END class Simple2DBsplCurve






  //*****************************************
  // Constructors and destructor           **
  //*****************************************



  /*********************************************************************
   *********               Ordinær konstruktør             *************
   *********************************************************************/
    template <typename T>
    Simple2DBsplCurve<T>::Simple2DBsplCurve(  const DVector<Vector<T,3>>& c ) {

      _t.resize(c.getDim()+3);
      _t[0]=_t[1]=_t[2]=T(0);
      for(int i=3; i < c.getDim(); i++) _t[i]=T(i-2);
      _t[c.getDim()]=_t[c.getDim()+1]=_t[c.getDim()+2]=T(c.getDim());

      _c = c;
    }



  /*********************************************************************
   *********         Minste kvadratersr konstruktør          ***********
   *********************************************************************/
    template <typename T>
    Simple2DBsplCurve<T>::Simple2DBsplCurve( const DVector<Vector<T,3>>& p, int n) {

      _t.resize(n+3);
      _t[0]=_t[1]=_t[2]=T(0);
      for(int i=3; i < n; i++) _t[i]=T(i-2);
      _t[n]=_t[n+1]=_t[n+2]=_t[n-1]+1;

      DMatrix<T> A(p.getDim(),n);
      for(int i=0, j=2; i<p.getDim();i++) {
        T t = _t[n]*T(i)/T(p.getDim()-1);
        if(t>=_t[j+1] && j<n-1) j++;
        B(A[i],t,j);
      }

      DMatrix<T> AT = A;
      AT.transpose();
      DMatrix<T> AA = AT*A;
      AA.invert();
      DVector<Vector<T,3>> bb = AT*p;
      _c = AA*bb;
    }



    template <typename T>
    Simple2DBsplCurve<T>::Simple2DBsplCurve( const DVector<Vector<T,3>>& p,
                                             const std::vector<T>& t,
                                             const std::vector<T>& x, int n) {

      _t = t;

      DMatrix<T> A(p.getDim(),n, T(0));
      for(int i=0, j=2; i<p.getDim();i++) {
        T t = _t[n]*T(i)/T(p.getDim()-1);
        if(t>=_t[j+1] && j<n-1) j++;
        B(A[i],t,j);
      }

      DMatrix<T> AT = A;
      AT.transpose();
      DMatrix<T> AA = AT*A;
      AA.invert();
      DVector<Vector<T,3>> bb = AT*p;
      _c = AA*bb;
    }




    template <typename T>
    Simple2DBsplCurve<T>::~Simple2DBsplCurve() {

    }





    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************

    template <typename T>
    inline
    void Simple2DBsplCurve<T>::eval( T t, int d, bool /*l*/ ) const {

      this->_p.setDim( d + 1 );

      int i=2;
      for(; i< _c.getDim()-1; i++)
        if(t>= _t[i] && t < _t[i+1]) break;

      T wi1 = W(t,i,1);
      T wi2 = W(t,i,2);
      T wi12 = W(t,i-1,2);

      this->_p[0] = ((1-wi1)*(1-wi12))*_c[i-2] + ((1-wi1)*wi12 + wi1*(1-wi2))*_c[i-1] + (wi1*wi2)*_c[i];
    }


    template <typename T>
    T Simple2DBsplCurve<T>::getStartP() const {
      return _t[2];
    }


    template <typename T>
    T Simple2DBsplCurve<T>::getEndP() const {
      return _t[_t.size()-3];
    }


    //******************************************************
    // Help functions **
    //******************************************************

    template <typename T>
    inline
    T Simple2DBsplCurve<T>:: W(T t, int i, int d) const {
      return (t - _t[i])/(_t[i+d]-_t[i]);
    }

    template <typename T>
    inline
    void Simple2DBsplCurve<T>:: B( DVector<T>& v, T t, int j) const {

      for(int i=0; i<j-2; i++)
        v[i] = T(0);

      T wi1 = W(t,j,1);
      T wi2 = W(t,j,2);
      T wi12 = W(t,j-1,2);

      v[j-2] = (1-wi1)*(1-wi12);
      v[j-1] = (1-wi1)*wi12 + wi1*(1-wi2);
      v[j]   = wi1*wi2;

      for(int i=j+1; i<v.getDim(); i++)
        v[i] = T(0);
    }



#endif // GM_PARAMETRICS_CURVES_Simple2DBsplCurve_H
