#ifndef CHAIKINSD_CURVE_H
#define CHAIKINSD_CURVE_H

#include <subdivision/gmsubdivcurve.h>
using namespace GMlib;

template <typename T>
class ChaikinSD : public SubDivCurve<T> {
  GM_SCENEOBJECT(ChaikinSD)     // Nødvendig for makro i baseklassen
public:
  ChaikinSD( const std::vector<Point<T,3>>& p );// Hoved-konstruktør
  ChaikinSD( const ChaikinSD<T>& copy );        // Kopi-konstruktør

  // Virtual og public funksjon fra SubDivCurve
  void sample(int k, int d = 0);                // Generere punktsett
private:
  void resample( std::vector<DVector<Vector<T,3>>>& p, int d) const;
}; // END class ChaikinSD

// Default-konstruktør
//**********************
template <typename T>
inline
ChaikinSD<T>::ChaikinSD(const std::vector<Point<T,3>>& p)
                                          :SubDivCurve<T>(p,true) {}

// Kopi-konstruktør
//*******************
template <typename T>
inline
ChaikinSD<T>::ChaikinSD(const ChaikinSD<T>& copy):SubDivCurve<T>(copy){
}

// Vi lager det endelige punksettet, samplingen
//**********************************************
template <typename T>
void ChaikinSD<T>::sample(int k, int /* d=0 */){
  if(k<1 || k>9){
    std::cout << "Ulovlig med" << k << " doblinger" << std::endl;
    return;
  }
  resample( this->_visu._p, k );
  this->setEditDone();
}

template <typename T>
void ChaikinSD<T>::resample( std::vector<DVector<Vector<T,3>>>& p, int d) const {
  int n = this->_pt.size();
  int m = (1<<d)*n+1;
  p.resize(m);
  for(int i=0; i < m; i++)
    p[i].setDim(1);
  for(int i=0; i < n; i++)
    p[i][0]= this->_pt[i];
  p[n] = p[0];
  for(int j=0; j < d; j++) {
    for(int i = n-1; i >= 0 ; i--) {
      p[2*i+1][0] = (p[i][0] + 3.0*p[i+1][0])*0.25;
      p[2*i][0]   = (3.0*p[i][0] + p[i+1][0])*0.25;
    }
    p[n*=2] = p[0];
  }
}

#endif // CHAIKINSD_CURVE_H
