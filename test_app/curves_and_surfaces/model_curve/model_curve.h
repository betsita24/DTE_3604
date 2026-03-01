#ifndef GM_PARAMETRICS_CURVES_ASTROID_H
#define GM_PARAMETRICS_CURVES_ASTROID_H

#include <parametrics/gmpcurve.h>
#include <cmath>

namespace GMlib {

template <typename T>
class Model_curve : public PCurve<T,3> {
    GM_SCENEOBJECT(Model_curve)

public:
    Model_curve();


protected:
    void eval(T t, int d, bool left) const override;
    T getStartP() const override;
    T getEndP() const override;
    bool isClosed() const override;

private:

};

template<typename T>
Model_curve<T>::Model_curve():PCurve<T,3>(20,0,0){}



template <typename T>
void Model_curve<T>::eval(T t, int d, bool left) const{
 // const T x=std::pow(std::cos(t),3);
 // const T y=std::pow(std::sin(t),3);
 const T x=std::cos(4*t)*std::cos(t);
 const T y=std::cos(4*t)*std::sin(t);
 // const T x=std::cos(t);
 // const T y=std::sin(t);
 const T z=T(0);
 this->_p.setDim(1);
 this->_p[0] = Point<T,3>(x, y, z);
}
template <typename T>
T Model_curve<T>::getStartP()const {return T(0);}
template <typename T>
T Model_curve<T>::getEndP() const{return T(M_2PI);}
template <typename T>
bool Model_curve<T>::isClosed() const {
    return true;
}
} // namespace GMlib


#endif // ASTROID_H
