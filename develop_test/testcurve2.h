/**********************************************************************************
**                                                                               **
** En enkel test p? oppgave gitt som kan bli gitt til studentene,                **
**                                                                               **
**********************************************************************************/

#ifndef GM_PARAMETRICS_CURVES_TESTCURVE2_H
#define GM_PARAMETRICS_CURVES_TESTCURVE2_H


#include <parametrics/gmpcurve.h>


using namespace GMlib;

  template <typename T>
  class TestCurve2 : public PCurve<T,3> {
    GM_SCENEOBJECT(TestCurve2)
  public:
    TestCurve2();

  protected:
    // Virtual function from PCurve that has to be implemented locally
    void                eval(T t, int d, bool l) const override;
    T                   getStartP() const override;
    T                   getEndP()   const override;

  }; // END class TestCurve2



  //*****************************************
  // Constructors and destructor            *
  //*****************************************

    template <typename T>
    TestCurve2<T>::TestCurve2() : PCurve<T,3>(0, 0, 3) {
      // 3 betyr at 3 deriverte er implementert, se ::eval() funksjonen nedenfor
    }




    //***************************************************************
    // Overrided virtual functons from PCurve, must be implemented  *
    //***************************************************************

    template <typename T>
    inline
    void TestCurve2<T>::eval( T t, int d, bool /*l*/ ) const {

      this->_p.setDim(d+1);

      this->_p[0] = {cos(t), sin(t), 0.8*cos(2*t)};   // funksjonverdien

      if(d>0)
        this->_p[1] = {-sin(t),  cos(t), -1.6*sin(2*t)}; // 1. deriverte
      if(d>1)
        this->_p[2] = {-cos(t), -sin(t), -3.2*cos(2*t)}; // 2. deriverte
      if(d>2)
        this->_p[3] = { sin(t), -cos(t),  6.4*sin(2*t)}; // 3. deriverte
    }


    template <typename T>
    T TestCurve2<T>::getStartP() const {
      return 0;
    }


    template <typename T>
    T TestCurve2<T>::getEndP() const {
      return M_2PI;
    }



#endif // GM_PARAMETRICS_CURVES_TESTCURVE2_H
