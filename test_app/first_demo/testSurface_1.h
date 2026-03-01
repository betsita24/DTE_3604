#ifndef TESTSURFACE_1_H
#define TESTSURFACE_1_H


// gmlib
#include <parametrics/surfaces/gmptrianguloidtrefoil.h>
#include <parametrics/curves/gmpbutterfly.h>
#include <parametrics/curves/gmpchrysanthemumcurve.h>
#include <parametrics/curves/gmplogspiral.h>


class TestSurface_1 : public GMlib::PTrianguloidTrefoil<float> {
public:
  using PTrianguloidTrefoil::PTrianguloidTrefoil;

  ~TestSurface_1() override {}


  void test02() {
      curve1 = new GMlib::PButterfly<float>(10);
      t   = curve1->getParStart();
      GMlib::DVector<GMlib::Vector<float,3>> ev = curve1->evaluateParent(float(t),1);
      p1 = ev[0];
      v1 = ev[1];
      this->translateGlobal(p1);

      curve2 = new GMlib::PLogSpiral<float>();
      curve2->translate(GMlib::Vector<float,3>(10,8,-9));
      GMlib::SceneObject::setSurroundingSphere(GMlib::Sphere<float,3>({0,0,0},10));
  }


protected:

  void sim1( double t ) {
      GMlib::Point<float,3>   pos = (*curve1)(t);
      GMlib::Vector<float,3>    v = pos-p1;
      p1 = pos;
      this->translateGlobal(v);
  }

  void sim2( double dt ) {
    GMlib::Vector<float,3> d = p2-p1;
    double dl = d.getLength();
    double min_dist {0};
    if(speed_1 >= dl)
      min_dist = 2*dl/(speed_1+speed_2);

    speed_1 +=  (dt*(speed_2-speed_1)/min_dist);
  }


  void localSimulate(double dt) override {
      teller++;
      t += 0.5*dt;
      switch(type) {
      case 0:
          if(t>curve1->getParEnd()) {
              std::cout << "antall kall pa en hel runde=" << teller << std::endl;
              t -= curve1->getParDelta();
              GMlib::DVector<GMlib::Vector<float,3>> ev = curve1->evaluateParent(float(t),1);
              p1 = ev[0];
              v1 = ev[1];
              speed_1 = v1.getLength();
              v1.normalize();

              ev = curve2->evaluateParent(curve2->getParStart(),1);
              p2 = ev[0];
              v2 = ev[1];
              speed_2 = v2.getLength();
              v2.normalize();

              t      = 0;
              teller = 0;
              type++;
          } else
              sim1(t);
          break;
      case 1:
          if(t > end_2) {
              std::cout << "neste ledd" << std::endl;
              type++;
          } else
              sim2(t);
          break;
      default:
          std::cout << "ikke implementert-." << std::endl;
          type = 0;
          break;
      }

      SceneObject::localSimulate(dt);
  }


  GMlib::PCurve<float,3>* curve1;
  GMlib::PCurve<float,3>* curve2;
  GMlib::Point<float,3>   p1, p2, p_prev;
  GMlib::Vector<float,3>  v1, v2;

private:
  int       teller {0};
  int       type {0};
  double    speed_1, speed_2;
  double    t;
  double    end_2;
}; // END class TestSurface_1


#endif // TESTSURFACE_1_H
