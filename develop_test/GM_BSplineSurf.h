
//*************************************************************************************
// GM_BSplineCurve.h: interface for the BSplineCurve classes.
//*************************************************************************************
#ifndef GM_BSPLINESURF_H_
#define GM_BSPLINESURF_H_
//#include "sisl.h"

#include "GM_PSurf.h"

namespace GM_lib{

template <class T, int n>
class BSplineSurf: public PSurf<T,n>
{
	GLuint				__display_list;
	bool				__ctrl_poly;

	void init();

	void _eval(T u, T v, int d1, int d2);

	int  _sum(int i, int j) { int r=0; for(j+=i+1; j>1; j--) r+=j; return r-=i; }

	void sjoenBerg(int i, int j, T& u, T& v);

	int  ind(int j, int d1, int d2);

	void localDisplay();

protected:
//	SISLSurf* surf;

	Array<DMatrix<Point<T,n> > >_c;
	Array<T>					_u;
	Array<T>					_v;

	int							_d1;
	int							_d2;

	T _st_p_u()		{ return _u[0]; }
	T _end_p_u()	{ return _u[_u.size()-1]; }
	T _st_p_v()		{ return _v[0]; }
	T _end_p_v()	{ return _v[_v.size()-1]; }

 public:
	BSplineSurf(const DMatrix<Point<T,n> >& c, const Array<T>& u, const Array<T>& v, int d1, int d2);
	BSplineSurf(const BSplineSurf<T,n>& c);
#if defined(IOSTREAMH) || defined(__IOSTREAM_H) || defined(_IOSTREAM_)
	BSplineSurf(istream& in);
#endif

	virtual
	~BSplineSurf() {}

//	bool testEval(T u, T v);
//	void testEval2(int nr);

	void estimateClpPar(const Point<T,n>& p, T& u, T& v);

	void displayCtrlPolygon() { __ctrl_poly = !__ctrl_poly; }

//	PSurf<T,n>* split(T t) { return NULL;}

	char* identity() { return "BSPLINE-SURF";}
};


} // end namespace GM_lib


#include <GM_DMatrix.h>
using namespace GM_lib;

template <class T, int n>
inline
BSplineSurf<T,n>::BSplineSurf(const DMatrix<Point<T,n> >& c, const Array<T>& u, const Array<T>& v, int d1,int d2):PSurf<T,n>() 
{
	_c.setSize((d1+1)*(d2+1));
	_c[0]=c; 
	_u=u; 
	_v=v; 
	_d1=d1; 
	_d2=d2;
	__ctrl_poly=false;
	init();
}

template <class T, int n>
inline	
BSplineSurf<T,n>::BSplineSurf(const BSplineSurf<T,n>& c):PSurf<T,n>(c)
{ 
	_c=c._c; 
	_u=c._u; 
	_v=c._v; 
	_d1=c._d1; 
	_d2=c._d2;
	__ctrl_poly=false;
}


#if defined(IOSTREAMH) || defined(__IOSTREAM_H) || defined(_IOSTREAM_)
template <class T, int n>
inline	
BSplineSurf<T,n>::BSplineSurf(istream& in):PSurf<T,n>()
{
	GL_Color			amb;
	GL_Color			dif;
	GL_Color			spc;
	float				shininess=4;
	GLuint				texname;

	int n1,n2;
	in >> n1;
	if(n1)
	{
		char file[100];
		Texture texture;
		in >> file;
		//glGenTextures(1,&texname);
		texname = texture.LoadGLSphereMap(file);
	}
	in >> __sam1 >> __sam2;
	in >> amb >> dif >> spc;
	in >> _d1 >> _d2 >> n1 >> n2;
	_u.setStreamMode(false);
	_v.setStreamMode(false);
	_u.setSize(n1+_d1+1);
	_v.setSize(n2+_d2+1);
	in >> _u >> _v;
	_c.setSize((_d1+1)*(_d2+1));
	_c[0].setdim(n1,n2);
	in >> _c[0];
	__ctrl_poly=false;
	__material.set(amb,dif,spc,shininess,texname);
	cout << _c[0];
	init();
}
#endif


template <class T, int n>
void BSplineSurf<T,n>::init()
{
	int i,j,k,nn1=_c[0].dim1(),nn2=_c[0].dim2();
	int i1,j1;

	for(j=0; j<=_d2; j++)
	{
		if(j!=0)
		{
			k = j*(_d1+1);
			_c[k].setdim(nn1,nn2-j);
			for(i1=0; i1<nn1; i1++)
				for(j1=0;j1<nn2-j;j1++) 
					_c[k][i1][j1] = ((_d2+1-j)/(_v[j1+_d2+1]-_v[j1+j]))*(_c[k-_d1-1][i1][j1+1]-_c[k-_d1-1][i1][j1]);
		}
		for(i=1; i<=_d1; i++)
		{
			k = i+j*(_d1+1);
			_c[k].setdim(nn1-i,nn2-j);
			for(i1=0; i1<nn1-i; i1++)
				for(j1=0;j1<nn2-j;j1++)
					_c[k][i1][j1] = ((_d1+1-i)/(_u[i1+_d1+1]-_u[i1+i]))*(_c[k-1][i1+1][j1]-_c[k-1][i1][j1]);
		}
	}

	resetPlot(__sam1,__sam2);

	__display_list = glGenLists(1);
	glNewList(__display_list, GL_COMPILE); 
		__material.glSetInverse();
		for(i=0;i<_c[0].dim1()-1;i++)	
			for(j=0;j<_c[0].dim2()-1;j++) 
			{ 
				glBegin(GL_LINES);
					glPoint(_c[0][i][j]);
					glPoint(_c[0][i+1][j]);
					glPoint(_c[0][i][j+1]);
					glPoint(_c[0][i][j]);
				glEnd();
			}
		glBegin(GL_LINE_STRIP);
			for(i=0;i<_c[0].dim1();i++)	
				glPoint(_c[0][i][_c[0].dim2()-1]);
		glEnd();
		glBegin(GL_LINE_STRIP);
			for(j=0;j<_c[0].dim2();j++) 
				glPoint(_c[0][_c[0].dim1()-1][j]);
		glEnd();
	glEndList();

/*
	Array<Point<T,n> > cc;
	for(j=0;j<_c[0].dim2();j++) 
		for(i=0;i<_c[0].dim1();i++)	
			cc += _c[0][i][j];
	surf = newSurf(_c[0].dim1(),_c[0].dim2(),_d1+1,_d2+1,&(_u[0]),&(_v[0]),&(cc[0][0]) ,1,3,1);*/
}


template <class T, int n>
inline
void BSplineSurf<T,n>::sjoenBerg(int i, int j, T& u, T& v)
{
	int k1=i+_d1, k2=j+_d2;
	for(u=T(0),i++; i<=k1;i++) u += _u[i];
	for(v=T(0),j++; j<=k2;j++) v += _v[j];
	u /= _d1;
	v /= _d2;
}


template <class T, int n>
inline
int BSplineSurf<T,n>::ind(int j, int d1, int d2)
{
	if(d2<d1)	d2 = 0;
	else		d2 -= j;
	if(d2>d1)	return d1;
	else		return d2;	
}

template <class T, int n>
void BSplineSurf<T,n>::_eval(T u, T v, int d1,int d2)
{
	if(d1<=__d1 && d2<=__d2 && u==__u && v==__v) return;
	__u=u;
	__v=v;
	__d1=d1;
	__d2=d2;

	static DMatrix<T> bu(10,10);
	static DMatrix<T> bv(10,10);
	if(_d1 > bu.dim1()) bu.setdim(_d1,_d1);
	if(_d2 > bv.dim1()) bv.setdim(_d2,_d2);

	int i,j,i1,j1,s,s1,s2,nn1=_c[0].dim1(),nn2=_c[0].dim2();
	Array<T> w;
	w.setSize(_d1>d2?d1:d2);

	for(s=_d1; s<nn1; s++) if(_u[s+1] > u) break;
	if(s==nn1) s--; 
	s1=s+1;
	for(s=_d2; s<nn2; s++) if(_v[s+1] > v) break;
	if(s==nn2) s--; 
	s2=s+1;

	bu[0][0] = T(1.0);
	for(i=1; i<=_d1; i++)
	{
		j1 = s1-i;
		for(j=0;j<i;j++) w[j]=(u-_u[j1+j])/(_u[s1+j]-_u[j1+j]);
		i1= i-1;
		bu[i][0] = (1-w[0])*bu[i-1][0];
		for(j=1;j<i;j++) bu[i][j] = w[j-1]*bu[i1][j-1]+(1-w[j])*bu[i1][j];
		bu[i][i] = w[i1]*bu[i1][i1];
	}
	bv[0][0] = T(1.0);
	for(i=1; i<=_d2; i++)
	{
		j1 = s2-i;
		for(j=0;j<i;j++) w[j]=(v-_v[j1+j])/(_v[s2+j]-_v[j1+j]);
		i1= i-1;
		bv[i][0] = (1-w[0])*bv[i1][0];
		for(j=1;j<i;j++) bv[i][j] = w[j-1]*bv[i1][j-1]+(1-w[j])*bv[i1][j];
		bv[i][i] = w[i1]*bv[i1][i1];
	}

	__p.setSize(d1*(d2+1));
	
	for(j=0; j<=d2; j++)
		for(i=0; i<=ind(j,d1,d2); i++)
		{
			nn2 = i+j*(_d1+1);
			nn1 = _sum(i,j);
			__p[nn1] = Point<T,n>(0.0);
			for(i1=0;i1<=_d1-i;i1++)
				for(j1=0; j1<=_d2-j; j1++) 
					__p[nn1] += _c[nn2][s1-_d1+i1-1][s2-_d2+j1-1]*(bu[_d1-i][i1]*bv[_d2-j][j1]);
		}

	if(d1>0 && d2>0 && n==3) __n = Vector3D<T>(__p[1])^__p[2];
}


template <class T, int n>
void BSplineSurf<T,n>::localDisplay()
{
	if(__ctrl_poly) glCallList(__display_list);
	PSurf<T,n>::localDisplay();
}


template <class T, int n>

void BSplineSurf<T,n>::estimateClpPar(const Point<T,n>& q, T& u, T& v)
{
	int i,j,im=0,jm=0;
	Point<T,n> p= _present.inverse2()*q;
	T d=(p-_c[0][0][0]).length(),dh;
	for(i=0;i<_c[0].dim1();i++)
		for(j=0;j<_c[0].dim2();j++)
		{
			dh =(p-_c[0][i][j]).length();
			if(dh < d ||(i==0 && j==0))
			{
				d = dh;
				im = i;
				jm = j;
			}
		}
	sjoenBerg(im,jm,u,v);
}
/*
template <class T, int n>
bool BSplineSurf<T,n>::testEval(T u, T v)
{
	_eval(u,v, 3,3);
	T pv[2];
	int stat,lk1=0,lk2=0;
	pv[0]=u;
	pv[1]=v;
	Point<T,n> derive[20];
	Vector<T,n> nor;
	s1421(surf,3,pv,&lk1,&lk2,&(derive[0][0]),&(nor[0]),&stat);
	for(int i=0; i<10 ;i++)
		for(int j=0; j<3; j++) if(fabs(derive[i][j])< 1e-14) derive[i][j]=0;
	cout << " pos: " <<  __p[0] << "\t sisl: " << derive[0] << endl;
	cout << "  du: " <<  __p[1] << "\t sisl: " << derive[1] << endl;
	cout << "  dv: " <<  __p[4] << "\t sisl: " << derive[2] << endl;
	cout << " duu: " <<  __p[2] << "\t sisl: " << derive[3] << endl;
	cout << " duv: " <<  __p[5] << "\t sisl: " << derive[4] << endl;
	cout << " dvv: " <<  __p[7] << "\t sisl: " << derive[5] << endl;
	cout << " duuu: " <<  __p[3] << "\t sisl: " << derive[6] << endl;
	cout << " duuv: " <<  __p[6] << "\t sisl: " << derive[7] << endl;
	cout << " duvv: " <<  __p[8] << "\t sisl: " << derive[8] << endl;
	cout << " dvvv: " <<  __p[9] << "\t sisl: " << derive[9] << endl;

	return true;
}


template <class T, int n>
void BSplineSurf<T,n>::testEval2(int nr)
{
	int i,j;
	T u,v;
	double pv[2];
	int stat,lk1=0,lk2=0;
	Point<T,n> derive[20];
	Vector<T,n> nor;
	double t1,t2;
	Tid t;
	t.set();
	for(i=0; i<= nr; i++)
	{
		u = startPar_u() +i*deltaPar_u()/nr;
		for(j=0; j<= nr; j++)
		{
			v = startPar_v() +j*deltaPar_v()/nr;
			_eval(u,v, 2,2);
		}
	}
	t1=t.sec();
	t.set();
	for(i=0; i<= nr; i++)
	{
		pv[0] = startPar_u() +i*deltaPar_u()/nr;
		for(j=0; j<= nr; j++)
		{
			pv[1] = startPar_v() +j*deltaPar_v()/nr;
			s1421(surf,2,pv,&lk1,&lk2,&(derive[0][0]),&(nor[0]),&stat);
		}
	}
	t2=t.sec();

	cout << " t1: " <<  t1 << endl;
	cout << " t2: " <<  t2 << endl;
}
*/
#endif   /* GM_BSPLINESURF_H_ */