#ifndef BUTTERFLY_CURVE_H
#define BUTTERFLY_CURVE_H

#include <parametrics/gmpcurve.h>
using namespace GMlib;

template <typename T>
class Butterfly : public PCurve<T,3> {
  GM_SCENEOBJECT(Butterfly)     // Nødvendig for makro i baseklassen
public:
  Butterfly( );                 // Default konstruktør er tom
  Butterfly( const Butterfly<T>& copy );      // kopi-konstruktør

  // Virtual og public funksjon fra PCurve
  bool          isClosed() const override;    // syklisk eller ikke?
protected:
  // Virtual og protected funksjoner fra PCurve
  void          eval(T t, int d, bool l) const override;
  T             getStartP() const override;          // Domene-start
  T             getEndP()   const override;          // Domene-slutt
}; // END class Butterfly

// Default-konstruktør
//**********************
template <typename T>
inline
Butterfly<T>::Butterfly():PCurve<T,3>(20,0,2) {
  // Merk at den siste parameteren i PCurve-konstruktøren er 2, dette
  // fordi bare 1te og 2re deriverte er implementert i eval() !!!!
}

// Kopi-konstruktør
//*******************
template <typename T>
inline
Butterfly<T>::Butterfly(const Butterfly<T>& copy):PCurve<T,3>(copy) {}

// Denne kurven er syklisk
//*************************
template <typename T>
bool Butterfly<T>::isClosed() const { return true; }

// Implementering av formelen for kurven
//****************************************************
template <typename T>
void Butterfly<T>::eval( T t, int d, bool /*l*/ ) const {
  this->_p.setDim( d + 1 );
  const T ct  = cos(t);
  const T st  = sin(t);
  const T ct2 = cos(t/12);
  const T st2 = sin(t/12);
                               // Posisjonen:    c(t)  = this->_p[0]
  const T a   = exp(ct) - 2*cos(4*t) - pow(st2,5);
  this->_p[0] = { ct*a,  st*a,  fabs(st*a)/2 };
  if( d > 0 ) {                // 1te deriverte: c'(t) = this->_p[1]
    const T  b  = -exp(ct)*st + 8*sin(4*t) - 5*pow(st2,4)*ct2/12;
    this->_p[1] = { ct*b-st*a, st*b+ct*a, fabs(st*b+ct*a)/2 };
    if( d > 1 ) {              // 2re deriverte: c"(t) = this->_p[2]
      const T  c  = exp(ct)*st*st - exp(ct) * ct + 8*4*cos(4*t) -
                     5*(pow(st2,3)*pow(ct2,2)/3 - pow(st2,5)/12)/12;
      this->_p[2] = { ct*c-ct*a-st*b-st*b, st*c-st*a+ct*b+ct*b,
                                      fabs(st*c-st*a+ct*b+ct*b)/2 };
    }
  }
}

// Domenet til kurven i henhold til formelen implementert i eval()
//******************************************************************
template <typename T>
T Butterfly<T>::getStartP() const { return T(0); }

template <typename T>
T Butterfly<T>::getEndP() const   { return T(24*M_PI); }

#endif // BUTTERFLY_CURVE_H
