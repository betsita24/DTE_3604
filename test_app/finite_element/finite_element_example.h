#ifndef FINITE_ELEMENT_EXAMPLE_H
#define FINITE_ELEMENT_EXAMPLE_H


#include "FEMobject.h"

// gmlib
#include <core/utils/gmrandom.h>
#include <core/utils/gmtimer.h>

//**********************************************************************
//**********************************************************************
//*****         FEM-programmering, trommeskinn under trykk         *****
//****       To eksempler, regulære og ikke regulære elementer      ****
//**********************************************************************
//**********************************************************************

void setupFEMregular(GMlib::ArrayLX< GMlib::TSVertex<float> >& pt, int n, int m, float radius);
void setupFEMrandom(GMlib::ArrayLX< GMlib::TSVertex<float> >& pt, int k, float radius);



void FEMprogramming(Scenario* scenario, int reg_sector, int reg_radial, int rand_boundary, float radius)
{
    GMlib::ArrayLX< GMlib::TSVertex<float> > pt1;
    setupFEMregular(pt1,reg_sector,reg_radial,radius);    // Regulær punktgenerering
    auto tf1 = new GMlib::FEMobject<float>(pt1);
    tf1->prepareComputation();
    tf1->uppdateHight(0.2f);
    tf1->computeNormals();
    tf1->setMaterial(GMlib::GMmaterial::copper());
    tf1->toggleDefaultVisualizer(false);
    tf1->setHight(0.5);
    tf1->setSpeed(0.5);
    scenario->scene()->insert(tf1);

    GMlib::ArrayLX< GMlib::TSVertex<float> > pt2;
    setupFEMrandom(pt2,rand_boundary,radius);             // Random punktgenerering
    auto tf2 = new GMlib::FEMobject<float>(pt2);
    tf2->prepareComputation();
    tf2->uppdateHight(0.2f);
    tf2->computeNormals();
    tf2->setMaterial(GMlib::GMmaterial::brass());
    tf2->translate(GMlib::Vector<float,3>(2.1*radius,0,0));
    tf2->toggleDefaultVisualizer(false);
    tf2->setHight(0.5);
    tf2->setSpeed(0.5);
    scenario->scene()->insert(tf2);
}





bool isOK(GMlib::ArrayLX<GMlib::TSVertex<float> >& pt, int k, GMlib::Point<float,2>& pnt, float d)
{
    for(int i=0; i< k; i++)
    {
        auto v = pnt-pt[i].getParameter();
        if(v*v < d) return false;
    }
    return true;
}



void setupFEMregular(GMlib::ArrayLX< GMlib::TSVertex<float> >& pt, int n, int m, float radius)
{
    // Regular punktgenerering
    //****************************************
    // n is number of angel slices
    // m is number of slices along the radius

    pt.setSize(1+n*(m*(m+1))/2);
    pt[0].setPos(GMlib::Point<float,2>(0,0));

    for(int j=0, k=1; j<m; j++)
        for(int i=0; i<n*(j+1); i++)
        {
            GMlib::Angle a = i*M_2PI/(n*(j+1));
            GMlib::SqMatrix<float,2> mt(a, GMlib::Vector<float,2>(1,0), GMlib::Vector<float,2>(0,1));
            pt[k++].setPos(mt*GMlib::Point<float,2>(float(j+1)/m*radius,0));
        }
    std::cout << "Regular-> Number of points generated: " << pt.getSize() << std::endl;
}




void setupFEMrandom(GMlib::ArrayLX< GMlib::TSVertex<float> >& pt, int k, float radius)
{
    // Random point generation
    //*********************************************
    // k - is number of points at boundary
    // n - is number of internal points

    // Find the number of internal point based on area of equilateral triangles
    //   with lenght of edges equal to the edges on the boundary
    // This is based on the formulas:
    //   t = total area/triangle area, t = number of triangles
    //   and t = 2n+k-2, n = internal points, k = boundary points

    double spk = sin(M_PI/k);
    int    n   = int(1.5 + (sqrt(3.0)-3.0*spk)/(6.0*spk)*k);
    pt.setSize(n+k);

    // We make the boundary as a regular polygon,
    GMlib::Angle a = M_2PI/k;
    GMlib::SqMatrix<float,2> mt(a, GMlib::Vector<float,2>(1,0), GMlib::Vector<float,2>(0,1));
    pt[0].setPos(GMlib::Point<float,2>(radius,0));
    for(int i=1; i<k; i++) pt[i].setPos(mt*(pt[i-1].getParameter()));

    // The radius of the inscribed circle in the polygon
    float radius_inner = float(std::cos(M_PI/k))*radius;

    // The square of the minimal distent between the points,
    //   the distance is set to about 3/4 of the length of the boundary edges
    float min_dist     = float(0.9*std::pow(3.0/4* 2*spk*double(radius),2));

    // Prepare to compute the random internal points
    GMlib::Random<float>  rand(-radius,radius);
    GMlib::Point<float,2> pnt;

    for(int i=0; i<n; i++)
    {
        do{
            do{
                pnt[0]=rand.get();
                pnt[1]=rand.get();
            }while(pnt.getLength() > radius_inner);
        }while(!isOK(pt, k+i, pnt, min_dist));
        pt[k+i].setPos(pnt);
    }
    std::cout << "Random-> Number of points generated: " << pt.getSize() << std::endl;
}





#endif // FINITE_ELEMENT_EXAMPLE_H
