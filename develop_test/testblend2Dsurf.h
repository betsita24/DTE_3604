#ifndef TESTBLEND2DSURF_H
#define TESTBLEND2DSURF_H


// gmlib
#include <parametrics/gmpsurf.h>
#include <parametrics/evaluators/gmbasisevaluator2D.h>


namespace GMlib {

template <typename T>
class Testblend2Dsurf : public PSurf<T,3> {
   GM_SCENEOBJECT(Testblend2Dsurf)
public:

   Testblend2Dsurf( PSurf<T,3>* s1, PSurf<T,3>* s2);
   Testblend2Dsurf( const Testblend2Dsurf<T>& copy );

   virtual ~Testblend2Dsurf();

   //***************************************
   //****** Virtual public functions  ******
   //***************************************

   // from PSurf
   bool          isClosedU() const override;
   bool          isClosedV() const override;

protected:
      // Virtual function from PSurf that has to be implemented locally
   void          eval(T u, T v, int d1, int d2, bool lu = true, bool lv = true ) const override;
   T             getStartPU() const override;
   T             getEndPU()   const override;
   T             getStartPV() const override;
   T             getEndPV()   const override;

   // Help function to ensure consistent initialization
   virtual void      init();

   // Protected data for the surface
   mutable BasisEvaluator2D<T> B;

   PSurf<T,3>*    _s1;
   PSurf<T,3>*    _s2;

}; // END class Testblend2Dsurf





//*****************************************
// Constructors and destructor           **
//*****************************************

  template <typename T>
  inline
  Testblend2Dsurf<T>::Testblend2Dsurf(PSurf<T,3>* s1, PSurf<T,3>* s2) {

    _s1 = s1;
    _s2 = s2;
    init();
  }


  template <typename T>
  inline
  Testblend2Dsurf<T>::Testblend2Dsurf( const Testblend2Dsurf<T>& copy ) : PSurf<T,3>( copy ) {
    _s1 = copy._s1;
    _s2 = copy._s2;
    init();
  }


  template <typename T>
  Testblend2Dsurf<T>::~Testblend2Dsurf() {}



  //**************************************************
  // Overrided (public) virtual functons from PSurf **
  //**************************************************


  template <typename T>
  bool Testblend2Dsurf<T>::isClosedU() const {
    return false;
  }


  template <typename T>
  bool Testblend2Dsurf<T>::isClosedV() const {
    return false;
  }


  //*****************************************************
  // Overrided (protected) virtual functons from PSurf **
  //*****************************************************

  template <typename T>
  void Testblend2Dsurf<T>::eval(T u, T v, int d1, int d2, bool /*lu*/, bool /*lv*/ ) const {

    this->_p.setDim( d1+1, d2+1 );


    this->_p = _s1->evaluate(u, v, d1, d2);

    DMatrix< Vector<T,3>> s2 = _s2->evaluate(u, v, d1, d2) - this->_p;



    this->_p[0][0] +=	B(v,u)*s2[0][0];

    if( this->_dm == GM_DERIVATION_EXPLICIT ) {

      if(d1) {                      //u
        this->_p[1][0] += B.dU(v,u)*s2[0][0] + B(v,u)*s2[1][0] ;
      }
      if(d1>1) {                    //uu
        this->_p[2][0] += B.dUU(v,u)*s2[2][0];
      }
      if(d2) {                      //v
        this->_p[0][1] += B.dV(v,u)*s2[0][0] + B(v,u)*s2[0][1];
      }
      if(d2>1) {                    //vv
        this->_p[0][2] += B.dVV(u,v)*s2[0][2];
      }
      if(d1 && d2) {                //uv
        this->_p[1][1] += B.dUV(u,v)*s2[1][1];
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
  T Testblend2Dsurf<T>::getStartPU() const {
    return T(0);
  }


  template <typename T>
  T Testblend2Dsurf<T>::getEndPU() const {
    return T(1);
  }


  template <typename T>
  T Testblend2Dsurf<T>::getStartPV() const {
    return T(0);
  }


  template <typename T>
  T Testblend2Dsurf<T>::getEndPV() const {
    return T(1);
  }



  //*****************************************
  //     Local (protected) functons        **
  //*****************************************

  template <typename T>
  void Testblend2Dsurf<T>::init() {

    this->_dm = GM_DERIVATION_EXPLICIT;
  }

} // END namespace GMlib

#endif // TESTBLEND2DSURF_H
