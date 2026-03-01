/**********************************************************************************
**                                                                               **
** En enkel test p? oppgave gitt som kan bli gitt til studentene,                **
**                                                                               **
**********************************************************************************/

#ifndef GM_PARAMETRICS_CURVES_TESTCURVE1_H
#define GM_PARAMETRICS_CURVES_TESTCURVE1_H


#include <parametrics/gmpcurve.h>


using namespace GMlib;

  template <typename T>
  class testCurve1 : public PCurve<T,3> {
    GM_SCENEOBJECT(testCurve1)
  public:
    testCurve1(void);
    virtual ~testCurve1();

  protected:
    // Virtual function from PCurve that has to be implemented locally
    void                eval(T t, int d, bool l) const override;
    T                   getStartP() const override;
    T                   getEndP()   const override;

  }; // END class testCurve1



  //*****************************************
  // Constructors and destructor            *
  //*****************************************

    template <typename T>
    testCurve1<T>::testCurve1() : PCurve<T,3>(0, 0, 3) {
      // 3 betyr at 3 deriverte er implementert, se ::eval() funksjonen nedenfor
    }


    template <typename T>
    testCurve1<T>::~testCurve1() {
    }



    //***************************************************************
    // Overrided virtual functons from PCurve, must be implemented  *
    //***************************************************************

    template <typename T>
    inline
    void testCurve1<T>::eval( T t, int d, bool /*l*/ ) const {

      this->_p.setDim(d+1);

      this->_p[0] = {cos(t), sin(t), sin(2*t)};   // funksjonverdien

      if(d>0)
        this->_p[1] = {-sin(t),  cos(t),  2*cos(2*t)}; // 1. deriverte
      if(d>1)
        this->_p[2] = {-cos(t), -sin(t), -4*sin(2*t)}; // 2. deriverte
      if(d>2)
        this->_p[3] = { sin(t), -cos(t),  8*cos(2*t)}; // 3. deriverte
    }


    template <typename T>
    T testCurve1<T>::getStartP() const {
      return 0;
    }


    template <typename T>
    T testCurve1<T>::getEndP() const {
      return M_2PI;
    }



#endif // GM_PARAMETRICS_CURVES_TESTCURVE1_H
