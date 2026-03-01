#ifndef GM_PARAMETRICS_CURVES_SUBDIVISION_CURVE_H
#define GM_PARAMETRICS_CURVES_SUBDIVISION_CURVE_H

#include <parametrics/gmpcurve.h>
#include <cmath>

namespace GMlib {

template <typename T>
class MY_SUBDIVISION_CURVE : public PCurve<T,3> {
    GM_SCENEOBJECT(MY_SUBDIVISION_CURVE)

public:
    MY_SUBDIVISION_CURVE(DVector<Vector<T,3>>& p,int k,int d);
    void sample( int m, int d ) override;


protected:
    void eval(T t, int d, bool left) const override;
    T getStartP() const override;
    T getEndP() const override;

private:
    void LaneRiesenfeldClosed();
    int doublePart(std::vector<DVector<Vector<T,3>>>& p,int n);
    void smoothPartClosed(std::vector<DVector<Vector<T,3>>>& p,int n);
    DVector<Vector<T,3>> _p;
    int _k;
    int _d;
};

template<typename T>
MY_SUBDIVISION_CURVE<T>::MY_SUBDIVISION_CURVE(DVector<Vector<T,3>>& p,int k, int d):PCurve<T,3>(20,0,0),_p(p),_k(k),_d(d){}
template <typename T>
void MY_SUBDIVISION_CURVE<T>::sample( int m, int d ) {
    this->_visu.resize(1);
    LaneRiesenfeldClosed();

    this->computeSurroundingSphere(this->_visu[0].sample_val, this->_visu[0].sur_sphere);

    this->setEditDone();
}

template<typename T>
inline void MY_SUBDIVISION_CURVE<T>::LaneRiesenfeldClosed(){
    int n=_p.getDim();
    int m=std::pow(2,_k)*n+1;
    std::vector<DVector<Vector<T,3>>>& m_points=this->_visu[0].sample_val;
    m_points.resize(m);
    for(int i = 0; i < m; ++i) m_points[i].setDim(1);

    for(int i=0;i<n;i++){
        m_points[i][0]=_p[i];
    }
    m_points[n++][0]=_p[0];

    for(int i=0;i<_k;i++){
        n=doublePart(m_points,n);
        smoothPartClosed(m_points,n);
    }

}
template <typename T>
int MY_SUBDIVISION_CURVE<T>::doublePart(std::vector<DVector<Vector<T,3>>>& p,int n){
    for(int i=n-1;i>0;i--){
        p[2*i][0]=p[i][0];
        p[2*i-1][0]=0.5*(p[i][0]+p[i-1][0]);
    }
    return 2*n-1;
}
template <typename T>
void MY_SUBDIVISION_CURVE<T>::smoothPartClosed(std::vector<DVector<Vector<T,3>>>& p,int n){
    for(int j=1;j<_d;j++){
        for(int i=0;i<n-1;i++){
            p[i][0]=0.5*(p[i][0]+p[i+1][0]);
        }
        p[n-1][0]=p[0][0];
    }
}



template <typename T>
void MY_SUBDIVISION_CURVE<T>::eval(T t, int d, bool left) const{}
template <typename T>
T MY_SUBDIVISION_CURVE<T>::getStartP()const {return T(0);}
template <typename T>
T MY_SUBDIVISION_CURVE<T>::getEndP() const{return T(1);}
} // namespace GMlib

#endif // MY_SUBDIVISION_CURVE_H
