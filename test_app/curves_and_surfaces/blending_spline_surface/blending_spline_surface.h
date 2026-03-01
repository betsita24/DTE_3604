#ifndef BLENDING_SPLINE_SURFACE_H
#define BLENDING_SPLINE_SURFACE_H

#include <parametrics/gmpsurf.h>
#include <parametrics/surfaces/gmpsubsurf.h>
#include <cmath>
#include <algorithm>
namespace GMlib {

template <typename T>
class Blending_Spline_Surface : public PSurf<T,3> {
    GM_SCENEOBJECT(Blending_Spline_Surface)

public:
    Blending_Spline_Surface(PSurf<T,3>* _model_s,int x,int y); 

protected:
    void eval(T u, T v, int d1, int d2, bool lu = true, bool lv = true ) const override;
    T getStartPU() const override;
    T getEndPU()   const override;
    T getStartPV() const override;
    T getEndPV()   const override;
    bool isClosedU() const override;
    bool isClosedV() const override;
    void localSimulate(double dt) override;


private:
    int _d=1;
    DVector<T> _u;
    DVector<T> _v;
    mutable  DMatrix<PSubSurf<T>*> _s;
    PSurf<T,3>* _model_s;
    int n_u;
    int n_v;
    T b_function(T t) const;
    T derivative_b_function(T t) const;

    T w(T t ,int i,const DVector<T>& _t) const;
    T derivative_w(T t ,int i,const DVector<T>& _t) const;

    int find_i(T t,const DVector<T>& _t) const;

    T basis_function (T t ,int i,const DVector<T>& _t) const;
    T derivative_basis_function(T t , int i,const DVector<T>& _t) const;

    void parameter_partition(DVector<T>& _t,int n, T s, T e, bool isClosed);


};

template<typename T>
inline Blending_Spline_Surface<T>::Blending_Spline_Surface(PSurf<T,3>* model_s,int u,int v)
    : PSurf<T,3>(20,20),_model_s(model_s),n_u(u),n_v(v){

    const T us=_model_s->getParStartU();
    const T vs=_model_s->getParStartV();
    const T ue=_model_s->getParEndU();
    const T ve=_model_s->getParEndV();

    auto u_closed = _model_s->isClosedU();
    auto v_closed = _model_s->isClosedV();
    parameter_partition(_u,n_u,us,ue,u_closed);
    parameter_partition(_v,n_v,vs,ve,v_closed);

    _s.setDim(n_u,n_v);
    for(int i=0;i<n_u;i++){
        for(int j=0;j<n_v;j++){
            //   PSubSurf( GMlib::PSurf<T,3>* s, T su, T u, T eu, T sv, T v, T ev);
            _s[i][j]=new PSubSurf<T>(_model_s,_u[i],_u[i+1],_u[i+2],
                                       _v[j],_v[j+1],_v[j+2]);

            _s[i][j]->toggleDefaultVisualizer();
            _s[i][j]->sample(10,10,1,1);
            this->insert(_s[i][j]);
            _s[i][j]->setCollapsed(true);
        }
    }
}


template<typename T>
inline void Blending_Spline_Surface<T>::parameter_partition(DVector<T>& _t,int n, T s, T e, bool isClosed) {

    const T tg = (e - s) / T(n-_d);
    _t.setDim(n + 2);

        for(int i = 0; i <= _d; ++i ){
        _t[i] = s;
        }
        for(int i =_d+1; i < n; ++i) {
            _t[i] = _t[i-1] + tg;
        }
        for(int i =n+1-_d; i <=n+1; ++i) {
            _t[i] = e;
        }


}


template<typename T>
int Blending_Spline_Surface<T>::find_i(T t,const DVector<T>& _t) const{
    int n = _t.getDim() -_d-1;

    for(int i = 1; i < n; i++) {
        if(t >= _t[i] && t < _t[i+1]) return i;
    }
    return n - 1;

}

template <typename T>
T Blending_Spline_Surface<T>::b_function(T t) const {
    return T(6)*std::pow(t,5) - T(15)*std::pow(t,4) + T(10)*std::pow(t,3);
}
template <typename T>
T Blending_Spline_Surface<T>::derivative_b_function(T t) const {
    return T(30)*std::pow(t,4) - T(60)*std::pow(t,3) + T(30)*std::pow(t,2);
}

template<typename T>
T Blending_Spline_Surface<T>::w(T t ,int i,const DVector<T>& _t) const{
    return (t - _t[i]) / (_t[i+1] - _t[i]);
}

template<typename T>
T Blending_Spline_Surface<T>::derivative_w(T t ,int i,const DVector<T>& _t) const{
    return 1/(_t[i+1]-_t[i]);
}
template<typename T>
T Blending_Spline_Surface<T>::basis_function(T t , int i,const DVector<T>& _t) const{
    T b=b_function(w(t,i,_t));
    return b;
}
template<typename T>
T Blending_Spline_Surface<T>::derivative_basis_function(T t , int i,const DVector<T>& _t)const{
    T b=derivative_b_function(w(t,i,_t))*derivative_w(t,i,_t);
    return b;
}

template <typename T>
inline void Blending_Spline_Surface<T>::eval(T u, T v, int d1, int d2, bool lu , bool lv  ) const {

    this->_p.setDim(d1+1,d2+1);

    int iu=find_i(u,_u);
    int iv=find_i(v,_v);


    auto _b_u=basis_function(u,iu,_u);
    auto _b_v=basis_function(v,iv,_v);
    auto _bd_u=derivative_basis_function(u,iu,_u);
    auto _bd_v=derivative_basis_function(v,iv,_v);


    HqMatrix<T,3> M00 = _s[iu-1][iv-1] ->getMatrix();
    HqMatrix<T,3> M01 = _s[iu-1] [iv]->getMatrix();
    HqMatrix<T,3> M10 = _s[iu][iv-1] ->getMatrix();
    HqMatrix<T,3> M11 = _s[iu][iv]->getMatrix();


    HqMatrix<T,3> A0=M00;
    HqMatrix<T,3> A1=M10-M00;
    HqMatrix<T,3> A2=M01-M00;
    HqMatrix<T,3> A3=M00-M10-M01+M11;
    auto P = _model_s->evaluateParent(u, v, 1, 1);
    auto b=A0+A1*_b_u+A2*_b_v+A3*_b_u*_b_v;
    auto bu=A1*_bd_u+A3*_bd_u*_b_v;
    auto bv=A2*_bd_v+A3*_bd_v*_b_u;


    this->_p[0][0] = b * P[0][0];

    this->_p[0][1] = bv * P[0][0] + b * P[0][1];

    this->_p[1][0] = bu * P[0][0] + b * P[1][0];

}

template<typename T>
inline void Blending_Spline_Surface<T>::localSimulate(double dt){
    this->sample(10, 10,1,1);
    this -> setEditDone(true);
}

template <typename T>
inline T Blending_Spline_Surface<T>::getStartPU() const {
    return _model_s->getParStartU();
}
template <typename T>
inline T Blending_Spline_Surface<T>::getStartPV() const {
    return _model_s->getParStartV();
}
template <typename T>
inline T Blending_Spline_Surface<T>::getEndPU() const {
    return _model_s->getParEndU();
}
template <typename T>
inline T Blending_Spline_Surface<T>::getEndPV() const {
    return _model_s->getParEndV();
}

template <typename T>
inline bool Blending_Spline_Surface<T>::isClosedU() const {

    return _model_s->isClosedU();
}
template <typename T>
inline bool Blending_Spline_Surface<T>::isClosedV() const {

    return _model_s->isClosedV();
}


}// namespace GMlib
#endif // BLENDING_SPLINE_SURFACE_H




