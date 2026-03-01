#ifndef GM_PARAMETRICS_CURVES_BLENDING_SPLINE_H
#define GM_PARAMETRICS_CURVES_BLENDING_SPLINE_H

#include <parametrics/gmpcurve.h>
#include <parametrics/curves/gmpsubcurve.h>
#include <cmath>
#include <algorithm>
namespace GMlib {

template <typename T>
class Blending_Spline_Curve : public PCurve<T,3> {
    GM_SCENEOBJECT(Blending_Spline_Curve)

public:
    Blending_Spline_Curve(PCurve<T,3>* model, int n);

protected:
    void eval(T t, int d, bool left) const override;
    T getStartP() const override;
    T getEndP() const override;
    bool isClosed() const override;
    void localSimulate(double dt) override;


private:
    int _d=1;
    double time=0.0;
    DVector<T> _t;
    DVector<PSubCurve<T>*> _c;
    PCurve<T,3>* _model;
    int n_sub_curves;
    T b_function(T t) const;
    T w(T t ,int i) const;
    int find_i(T t) const;
    DVector<T> bofw (T t ,int i) const;
    std::vector<GMlib::Vector<T,3>> _prev_tr;
    std::vector<T> _prev_ang;
    void make_knot_vector();

};

template<typename T>
inline Blending_Spline_Curve<T>::Blending_Spline_Curve(PCurve<T,3>* model, int n)
    : PCurve<T,3>(20,0,0), _model(model), n_sub_curves(n+1) {

    make_knot_vector();
    _c.setDim(n_sub_curves);
    for(int i = 0; i < n_sub_curves-1; ++i) {
        _c[i] = new PSubCurve<T>(_model,_t[i], _t[i+2],_t[i+1]);
        _c[i]->toggleDefaultVisualizer();
        _c[i]->sample(100,0);
        this->insert(_c[i]);
        _c[i]->setCollapsed(true);

    }
    _c[n_sub_curves-1]=_c[0];

    _prev_tr.assign(n_sub_curves, GMlib::Vector<T,3>(T(0),T(0),T(0)));
    _prev_ang.assign(n_sub_curves, T(0));


}

template<typename T>
inline void Blending_Spline_Curve<T>::make_knot_vector() {
    const T ds = _model->getParStart();
    const T de = _model->getParEnd();
    const T tg = (de - ds) / T(n_sub_curves-_d);

    _t.setDim(n_sub_curves + 2);
    for(int i = -_d; i < n_sub_curves; ++i) {
        _t[i+1] = ds + T(i) * tg;
    }
    _t[n_sub_curves + 1] = _t[n_sub_curves]+tg;

}
template <typename T>
void Blending_Spline_Curve<T>::eval(T t, int d, bool left) const {
    int i=find_i(t);
    this->_p.setDim(1);
    auto _b=bofw(t,i);

    DVector<Vector<T,3>> _c0 = _c[i-1] -> evaluateParent(t,0);
    DVector<Vector<T,3>> _c1=_c[i] -> evaluateParent(t,0);
    this->_p[0]=_b[0]*_c0[0]+_b[1]*_c1[0];
}
template <typename T>
void Blending_Spline_Curve<T>::localSimulate(double dt) {
    time += dt;

    const T phase = T(time) * T(1.5);

    GMlib::Vector<T,3> tr_new(
        T(0.4) * std::sin(phase),
        T(0.4) * std::cos(phase),
        T(0)
        );

    const T ang_new = T(0.005) * std::sin(phase * T(0.007));

    const GMlib::Vector<T,3> _tr = tr_new - _prev_tr[0];
    const T _ang = ang_new - _prev_ang[0];

    for(int i = 0; i < n_sub_curves-1 ; ++i) {
        _c[i]->translate(_tr);
        _c[i]->rotate(Angle(_ang), GMlib::Vector<T,3>(T(0), T(0), T(1)));
    }

    _prev_tr[0]  = tr_new;
    _prev_ang[0] = ang_new;

    this->sample(100, 0);
    this->setEditDone(true);


}

template <typename T>
inline T Blending_Spline_Curve<T>::getStartP() const {
    return _model->getParStart();
}

template <typename T>
inline T Blending_Spline_Curve<T>::getEndP() const {
    return _model->getParEnd();
}

template <typename T>
inline bool Blending_Spline_Curve<T>::isClosed() const {

    return _model->isClosed();
}

template <typename T>
inline T Blending_Spline_Curve<T>::b_function(T t) const {
    return T(6)*std::pow(t,5) - T(15)*std::pow(t,4) + T(10)*std::pow(t,3);
}

template<typename T>
int Blending_Spline_Curve<T>::find_i(T t) const{

    for(int i = 1; i <n_sub_curves; i++){
        if(t >= _t[i] && t < _t[i+1]) return i;
    }
    return n_sub_curves-1;

}

template<typename T>
T Blending_Spline_Curve<T>::w(T t ,int i) const{
    T w_t=(t-_t[i])/(_t[i+1]-_t[i]);
    return w_t;
}
template<typename T>
DVector<T> Blending_Spline_Curve<T>::bofw(T t , int i) const{
    DVector<T> b(2);
    b[0]=1-b_function(w(t,i));
    b[1]=b_function(w(t,i));
    return b;
}


} // namespace GMlib

#endif // GM_PARAMETRICS_CURVES_BLENDING_SPLINE_H





