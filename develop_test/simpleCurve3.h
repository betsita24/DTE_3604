/**********************************************************************************
**                                                                               **
** En enkel test på oppgave gitt som kan bli gitt til studentene,                **
** Bruk av sub-curver er implementert                                            **
** Åpene og lukkede kurver er også implementert                                  **
** I dette eksemplet lages kurvene på yttersiden                                 **
**                                                                               **
**********************************************************************************/

#ifndef GM_PARAMETRICS_CURVES_SimpleCurve3_H
#define GM_PARAMETRICS_CURVES_SimpleCurve3_H


#include <parametrics/gmpcurve.h>
#include <parametrics/curves/gmpsubcurve.h>

#include <stdvector.h>


using namespace GMlib;

  template <typename T>
  class SimpleCurve3 : public PCurve<T,3> {
    GM_SCENEOBJECT(SimpleCurve3)
  public:
    SimpleCurve3( PCurve<T,3>* cu, int n);

    virtual ~SimpleCurve3();

    void edit( SceneObject *obj ) override;

    // virtual from PCurve
    bool                isClosed() const override;


  protected:
    // Virtual function from PCurve that has to be implemented locally
    void                eval(T t, int d, bool l) const override;
    T                   getStartP() const override;
    T                   getEndP()   const override;

    // Virtual function from SceneObject
    void localSimulate(double dt) override;

    // Protected data for the curve
    PCurve<T,3>*              _cu;
    DVector<PCurve<T,3>*>     _lc;
    std::vector<T>            _t;
    bool                      _closed;

    // Help functions

    T B( T t, int d ) const;


  }; // END class SimpleCurve3






  //*****************************************
  // Constructors and destructor           **
  //*****************************************

    template <typename T>
    SimpleCurve3<T>::SimpleCurve3( PCurve<T,3>* cu, int n) {

      _closed = cu->isClosed();

      if(_closed) n++;

      // Make knot vector
      _t.resize(n+2);
      _t[0] = _t[1] = cu->getParStart();
      for(int i=2; i < n; i++)
        _t[i] = _t[1] + (i-1)*cu->getParDelta()/(n-1);
      _t[n+1] = _t[n] = cu->getParEnd();
      if(_closed){
        _t[0] = 2*_t[1] - _t[2];
        _t[n+1] = _t[n] + _t[2] - _t[1];
      }

      // Make local curves
      _lc.setDim(n);
      for(int i=0; i<n-1; i++) {
        _lc[i]= new PSubCurve<T>(cu,_t[i],_t[i+2],_t[i+1]);
      }
      if(_closed)
        _lc[n-1]= _lc[0];
      else
        _lc[n-1]= new PSubCurve<T>(cu,_t[n-1],_t[n+1],_t[n]);

      for(int i=0; i<n-1; i++) {
        this->insert(_lc[i]);
        _lc[i]->toggleDefaultVisualizer();
        _lc[i]->setColor(GMlib::GMcolor::darkOrange());
        _lc[i]->sample(50,1);
      }
      _cu = cu;
    }




    template <typename T>
    SimpleCurve3<T>::~SimpleCurve3() {

    }




    template <typename T>
    void SimpleCurve3<T>::edit( SceneObject *obj )
    {
       this->resample();
       this->setEditDone();
    }

    //*************************************************
    // Overrided public virtual functons from PCurve **
    //*************************************************


    template <typename T>
    bool SimpleCurve3<T>::isClosed()  const {
      return _closed;
    }


    //******************************************************
    // Overrided (protected) virtual functons from PCurve **
    //******************************************************



    template <typename T>
    inline
    void SimpleCurve3<T>::eval( T t, int d, bool /*l*/ ) const {

      this->_p.setDim( d + 1 );

      unsigned int i=1;
      for(; i<_t.size()-3; i++)
        if(t>= _t[i] && t<_t[i+1]) break;

     T t1 = (t-_t[i])/(_t[i+1]-_t[i]);
     T b = B(t1,d);
     this->_p  = (1-b)*_lc[i-1]->evaluateParent(t,d);
     this->_p += b*_lc[i]->evaluateParent(t,d);


    }


    template <typename T>
    T SimpleCurve3<T>::getStartP() const {
      return _t[1];
    }


    template <typename T>
    T SimpleCurve3<T>::getEndP() const {
      return _t[_t.size()-2];
    }


    template <typename T>
    void SimpleCurve3<T>::localSimulate(double dt)  {

      for(int i=0; i< _lc.getDim()-1; i++)
        _lc[i]->rotateParent(dt,Vector<float,3>(0,0,1));
      this->setEditDone();
    }


    //******************************************************
    // Help functions **
    //******************************************************


    template <typename T>
    inline
    T SimpleCurve3<T>:: B( T t, int/* d*/) const {

      return 3*t*t - 2*t*t*t;
    }



#endif // GM_PARAMETRICS_CURVES_SimpleCurve3_H
