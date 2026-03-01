#ifndef GM_PARAMETRICS_CURVES_B_SPLINE_H
#define GM_PARAMETRICS_CURVES_B_SPLINE_H

#include <parametrics/gmpcurve.h>
#include <core/containers/gmdvector.h>
#include <vector>
#include <algorithm>

namespace GMlib {

template <typename T>
class My_BSpline2 : public PCurve<T,3> {
    GM_SCENEOBJECT(My_BSpline2)

public:
    My_BSpline2(std::vector<Point<T,3>>& c);
    My_BSpline2(DVector<Point<T,3>>& p, int n);

protected:
    void eval(T t,int d, bool l) const override;
    T getStartP() const override;
    T getEndP() const override;
private:
    void make_knot_vector();
    T b(T t ,int i,int b_index) const;
    T w(T t , int d,int i) const;
    int find_i(T t) const;
    DVector<Point<T,3>> _c;
    DVector<T> _t;
    int _d=2;
    int _n;
    int _m;
};

template<typename T>
inline My_BSpline2<T>::My_BSpline2(std::vector<Point<T,3>>& c)
    :PCurve<T,3>(20,0,0),_c(c),_n(c.size()-1),_m(_n+_d+1){

    make_knot_vector();
}
template<typename T>
inline My_BSpline2<T>::My_BSpline2(DVector<Point<T,3>>& p,int cp_num)
    :PCurve<T,3>(20,0,0){
    _n=cp_num-1;
    _m=_n+_d+1;
    make_knot_vector();

    int m = p.getDim();
    int n = cp_num;

    DMatrix<T> A(m,n,T(0));
    DVector<T> parametr_values(m);
    for (int i=0;i<m;i++){
        parametr_values[i]=T(i)/T(m-1);
    }


    for(int j=0;j<m;j++){
        T t=parametr_values[j];
        int i=find_i(t);
        if(i >= 2 && i < n) {
            A[j][i-2] = b(t,i,0);
            A[j][i-1] = b(t,i,1);
            A[j][i]   = b(t,i,2);
        }
    }
    DMatrix<T> A_T=A;
    A_T.transpose();
    DMatrix<T> A_T_A=A_T*A;
    A_T_A.invert() ;

    DVector<Point<T,3>> A_T_P_x = A_T * p;

    DVector<Point<T,3>> c = A_T_A * A_T_P_x;


    for(int i = 0; i < n; i++) {

        _c.push_back(c);
    }
}

template<typename T>
void My_BSpline2<T>::make_knot_vector() {
    T s=0;
    T e=1;
    _t.setDim(_m+1);

    for(int i=0;i<_d+1;i++){
        _t[i]=s;
    }
    T interval=(e-s)/(_n-_d+1);
    for(int i=_d+1;i<_m-_d;i++){
        _t[i]=_t[i-1]+interval;
    }

    for(int i=_m-_d;i<_m+1;i++){
        _t[i]=e;
    }
}

template<typename T>
int My_BSpline2<T>::find_i(T t) const{

    for(int i = _d; i < _m - _d; i++){
        if(t >= _t[i] && t < _t[i+1])
            return i;
    }
    return _m-_d-1;

}


template<typename T>
T My_BSpline2<T>::w(T t , int d,int i) const{

    T w_t=(t-_t[i])/(_t[i+d]-_t[i]);
    return w_t;
}

template<typename T>
T My_BSpline2<T>::b(T t,int i,int b_index) const{
    T w1=w(t,_d-1,i);
    T w2=w(t,_d,i);
    T w2_pre=w(t,_d,i-1);
    T b;
    if(b_index==0){
        return b=(1-w1)*(1-w2_pre);
    }
    else if(b_index==1){
        return b=((1-w1)*(w2_pre))+((w1)*(1-w2));
    }
    else
    {
        return b=(w1)*(w2);
    }
}

template<typename T>
inline void My_BSpline2<T>::eval(T t, int, bool) const {

    this->_p.setDim(1);


    int i=find_i(t);

    T b_0=b(t,i,0);
    T b_1=b(t,i,1);
    T b_2=b(t,i,2);


    this->_p[0] = b_0*_c[i-2] + b_1*_c[i-1] + b_2*_c[i];
}

template<typename T>
inline T My_BSpline2<T>::getStartP() const {
    return _t[_d];
}

template<typename T>
inline T My_BSpline2<T>::getEndP() const {
    return _t[_m-_d];
}


} // namespace GMlib
#endif
