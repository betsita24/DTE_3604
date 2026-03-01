#ifndef TESTSURF_2_H
#define TESTSURF_2_H


// gmlib

#include <parametrics/gmpsurf.h>
#include <parametrics/gmpcurve.h>
#include <parametrics/evaluators/gmbasisevaluator2D.h>

using namespace GMlib;

template <typename T>
class TestSurface_2 : public GMlib::PSurf<T,3> {
    GM_SCENEOBJECT(TestSurface_2)
  public:
    TestSurface_2( );
    TestSurface_2( const TestSurface_2<T>& copy );
    virtual ~TestSurface_2();

    //***************************************
    //****** Virtual public functions  ******
    //***************************************

    // from PSurf
    bool          isClosedU() const override;
    bool          isClosedV() const override;

  protected:

    mutable BasisEvaluator2D<T> B;

    // Virtual function from PSurf that has to be implemented locally
    void          eval(T u, T v, int d1, int d2, bool lu = true, bool lv = true ) const override;
    T             getStartPU() const override;
    T             getEndPU()   const override;
    T             getStartPV() const override;
    T             getEndPV()   const override;

  private:

    // Help function to ensure consistent initialization
    virtual void      init();

}; // END class TestSurface_2


//*****************************************
// Constructors and destructor           **
//*****************************************

  template <typename T>
  inline
  TestSurface_2<T>::TestSurface_2( ) {

    init();
  }


  template <typename T>
  inline
  TestSurface_2<T>::TestSurface_2( const TestSurface_2<T>& copy ) : PSurf<T,3>( copy ) {
    init();
  }


  template <typename T>
  TestSurface_2<T>::~TestSurface_2() {}



  //**************************************************
  // Overrided (public) virtual functons from PSurf **
  //**************************************************


  template <typename T>
  bool TestSurface_2<T>::isClosedU() const {
    return false;
  }


  template <typename T>
  bool TestSurface_2<T>::isClosedV() const {
    return false;
  }


  //*****************************************************
  // Overrided (protected) virtual functons from PSurf **
  //*****************************************************

  template <typename T>
  void TestSurface_2<T>::eval(T u, T v, int d1, int d2, bool /*lu*/, bool /*lv*/ ) const {

    this->_p.setDim( d1+1, d2+1 );

    this->_p[0][0] =	Vector<T,3>(u,v,B(u,v));

    if( this->_dm == GM_DERIVATION_EXPLICIT ) {

      if(d1) {                      //u
        this->_p[1][0] = Vector<T,3>(1, 0, B.dU(u,v));
      }
      if(d1>1) {                    //uu
        this->_p[2][0] = Vector<T,3>(0, 0, B.dUU(u,v));
      }
      if(d2) {                      //v
        this->_p[0][1] = Vector<T,3>(0, 1, B.dV(u,v));
      }
      if(d2>1) {                    //vv
        this->_p[0][2] = Vector<T,3>(0, 0, B.dVV(u,v));
      }
      if(d1 && d2) {                //uv
        this->_p[1][1] = Vector<T,3>(0, 0, B.dUV(u,v));
      }
      if(d1>1 && d2) {              //uuv
        this->_p[2][1] = Vector<T,3>(T(0));
      }
      if(d1 && d2>1) {              //uvv
        this->_p[1][2] = Vector<T,3>(T(0));
      }
      if(d1>1 && d2>1) {            //uuvv
        this->_p[2][2] = Vector<T,3>(T(0));
      }
    }
  }


  template <typename T>
  T TestSurface_2<T>::getStartPU() const {
    return T(0);
  }


  template <typename T>
  T TestSurface_2<T>::getEndPU() const {
    return T(1);
  }


  template <typename T>
  T TestSurface_2<T>::getStartPV() const {
    return T(0);
  }


  template <typename T>
  T TestSurface_2<T>::getEndPV() const {
    return T(1);
  }



  //*****************************************
  //     Local (protected) functons        **
  //*****************************************

  template <typename T>
  void TestSurface_2<T>::init() {

    this->_dm = GM_DERIVATION_EXPLICIT;
  }
#endif // TESTSURF_2_H
