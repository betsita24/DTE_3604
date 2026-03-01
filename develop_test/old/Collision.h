// GM_Collision.h: interface for the Collision classes.
//*************************************************************************************
#ifndef GM_COLLISION_H_
#define GM_COLLISION_H_

#include "GM_Ball.h"
#include "GM_PPlane.h"

namespace GM_lib{

template <class T>
struct C_d				// Collision detected object
{
	T	dx,r;
	int	i,j;
        int     type;	// 1 - ball-ball
                        // 2 - ball-plane

	C_d() {}
	C_d(T d, T rr, int ii, int jj, int tp) { dx=d; r=rr; i=ii; j=jj; type=tp; }
	C_d(const C_d<T>& c) { dx=c.dx; r=c.r; i=c.i; j=c.j; type=c.type; }

	C_d<T>& operator=(const C_d<T>& p) { dx=p.dx; r=p.r; i=p.i; j=p.j; type=p.type; return *this;}
	bool operator<(const C_d& c) const { return dx < c.dx; }
	bool operator>(const C_d& c) const { return c.dx < dx; } 
	bool operator==(const C_d& c) 
	{ 
		if(type == 1)
		{
			if(c.type == 1)		return (c.i==i || c.i==j || c.j==i || c.j==j); 
			else				return (c.i==i || c.i==j); 
		}
		else // type == 2
		{
			if(c.type == 1)		return (c.i==i || c.j==i); 
			else				return  c.i==i; 
		}
	}
};

template <class T, int n>
struct C_o			// Collision data object
{
        Ball<T,n>*              _b;
        Point<T,n>              _p;	// position
        Vector<T,n>             _ds;	// delta from old-pos to pos
        Vector<T,n>             _v;	// speed
        Vector<T,n>             _dv;	// delta from old-speed to speed
        Vector<T,n>             _rot;	// rotation axe
        Angle                   _ang;	// rotation angle
        bool                    _bb;	// request done?
        T                       _dx;	// part of time left
};

template <class T, int n>
class CollisionController		// Collision handler object
{
        PSurf<T,n>*		_surf;
	Array<PPlane<T,n>*>	_plane;

	Array<Ball<T,n>*>	_b;
        Array<Point<T,n> >	_p;	// position
	Array<Vector<T,n> >	_ds;	// delta from old-pos to pos
        Array<Vector<T,n> >	_v;	// speed
	Array<Vector<T,n> >	_dv;	// delta from old-speed to speed
	Array<Vector<T,n> >	_rot;	// rotation axe
	Array<Angle >		_ang;	// rotation angle
        Array<bool>		_bb;	// request done?
        Array<T>		_dx;	// part of time left

	Array<C_d<T> >		_cd;	// Collision object not treated.

        int count;			// counting requests

	T dx1(const Point<T,n>& p1,   const Point<T,n>& p2, 
		  const Vector<T,n>& ds1, const Vector<T,n>& ds2, T r, T dx1=T(1), T dx2=T(1));

	T dx2(const Point<T,n>& p,     const Vector<T,n>& no, 
		  const Point<T,n>& pos,   const Vector<T,n>& ds, T r, T dx=T(1));

	void bbCollision(int i, int j, T r, T dx, T dt);
	void bpCollision(int i, int j, T r, T dx, T dt);

	void _computeBB(int i, int j);
	void _computeAllBP(int i, int j=-1);
	void _makeUniqueness(int);
	void _findCollPos(int i, T dx, Point<T,n>&  p, Vector<T,n>& v);

	
	void testEnergi();

public:
	CollisionController(PSurf<T,n>* surf): _b() { _surf=surf; count=0; _cd.setSorted(); }

	virtual
	~CollisionController() {}

	void eval(Ball<T,n>* one, const Point<T,n>& p, const Vector<T,n>& ds, 
							  const Vector<T,n>& v, const Vector<T,n>& dv,
							  const Vector<T,n>& rot, Angle ang, T dt);

	void insert(Ball<T,n>* one);
	void remove(Ball<T,n>* one);

	void insert(PPlane<T,n>* one);
	void remove(PPlane<T,n>* one);

};


} // end namespace GM_lib


using namespace GM_lib;

template <class T, int n>
void CollisionController<T,n>::insert(Ball<T,n>* one)
{
	one->setCollision(this);
	_b.insert(one);
	_p.setSize(_b.size());
	_ds.setSize(_b.size());
	_v.setSize(_b.size());
	_dv.setSize(_b.size());
	_rot.setSize(_b.size());
	_ang.setSize(_b.size());
	_bb.setSize(_b.size());
	_dx.setSize(_b.size());
	_bb.initialize(false);
}


template <class T, int n>
void CollisionController<T,n>::remove(Ball<T,n>* one)
{
	int i = _b.index(one);
	if(i >=0)
	{
		_b.removeIndex(i);
		_p.removeIndex(i);
		_ds.removeIndex(i);
		_v.removeIndex(i);
		_dv.removeIndex(i);
		_rot.removeIndex(i);
		_ang.removeIndex(i);
		_bb.removeIndex(i);
		_dx.removeIndex(i);
		_bb.removeIndex(i);
		one->removeCollision();
	}
}


template <class T, int n>
void CollisionController<T,n>::insert(PPlane<T,n>* one)
{
	_plane.insert(one);
}


template <class T, int n>
void CollisionController<T,n>::remove(PPlane<T,n>* one)
{
	int i = _b.index(one);
	if(i >=0)
	{
		_plane.removeIndex(i);
	}
}



template <class T, int n>
inline
T CollisionController<T,n>::dx1(const Point<T,n>& p1,   const Point<T,n>& p2,
					  const Vector<T,n>& ds1, const Vector<T,n>& ds2, T r, T dx1, T dx2)
{
	Vector<T,n> b,a = p1-p2;
	if(dx1 == T(1))
	{
		if(dx2 == T(1))			b = ds1 - ds2;
		else					b = ds1 - ds2/dx2;
	} else if(dx2 == T(1))		b = ds1/dx1 - ds2;
	else						b = ds1/dx1 - ds2/dx2;
	
	T ab = a*b, aa=a*a, bb=b*b;
	T x1 = ab*ab-bb*(aa-r*r);
	if(x1<=T(0))						return T(0);

	x1 = (ab+sqrt(x1))/bb;

	if(x1 > T(0) && x1 <= min(dx1,dx2))	return x1;
	else 								return T(0);
}


template <class T, int n>
inline
T CollisionController<T,n>::dx2(const Point<T,n>& p,    const Vector<T,n>& no,
					  const Point<T,n>& pos,  const Vector<T,n>& ds, T r, T dx)
{
	T a = (pos-p)*no, b = (ds*no);
	T c = a-b;

	if(c >= r && a < r)			// Kollisjon!!
	{if(T(dx*(a-r)/b) == T(0)) cout << " NULLSTILLING-1\n"; return dx*(a-r)/b;}
	else if(c <= -r && a > -r)	// Kollisjon!!
		{if(T(dx*(a+r)/b) == T(0)) cout << " NULLSTILLING-2\n"; return dx*(a+r)/b;}
	else						// Ikke kollisjon!!
		return  T(0);
}


template <class T, int n>
inline
void CollisionController<T,n>::_computeBB(int i, int j)
{
		T r		= _b[i]->radius() + _b[j]->radius();
		T dx	= dx1(_p[i], _p[j], _ds[i], _ds[j], r, _dx[i], _dx[j]);
		if(dx > T(0))						// Collision detected!!!!								
			_cd   += C_d<T>(dx,r,i,j,1);
}


template <class T, int n>
inline
void CollisionController<T,n>::_computeAllBP(int i, int k)
{
	T dx, r = _b[i]->radius();	
	for(int j=0; j< _plane.size(); j++)		// Ball-Plane
		if(j != k)
		{
			dx	= dx2(_plane[j]->position(), _plane[j]->normal(), _p[i], _ds[i], r, _dx[i]);
			if(dx > T(0))						// Collision detected!!!!							
				_cd   += C_d<T>(dx,r,i,j,2);
		}
}


template <class T, int n>
inline
void CollisionController<T,n>::_makeUniqueness(int k)
{
	int i,j;

	for(i=0; i<_cd.size(); i++)
		for(j=i+1; j<_cd.size(); j++)
			if(_cd[i]==_cd[j]) 
			{
				_cd.removeIndex(i);		
				i--; 
				break;
			}
}


template <class T, int n>
inline
void CollisionController<T,n>::_findCollPos(int i, T dx, Point<T,n>&  pi, Vector<T,n>& vi)
{
	// Beregner ny posisjon,hastighet,rotasjon umiddelbart før kollisjonen for et objekt
	T			dx_ = dx/_dx[i];
	Vector<T,n> d	= (T(1)-dx_)*_ds[i];
	Angle		ang = -(d.length())/_b[i]->radius();
	pi = _p[i]-dx_*_ds[i];	
	vi = _v[i]-dx_*_dv[i];
	_b[i]->corr(vi,(-dx_)*_ds[i],_v[i]);
	_b[i]->move(d,vi,_rot[i],ang);	//Flytt objektene til kollisjonposisjonen.
	_dx[i] = dx;
}

template <class T, int n>
void CollisionController<T,n>::eval(Ball<T,n>* one, const Point<T,n>& p, const Vector<T,n>& ds, 
										  const Vector<T,n>& v, const Vector<T,n>& dv,
										  const Vector<T,n>& rot, Angle ang, T dt)
{
	int i,j;

	for(i=0; i< _b.size(); i++)
		if(_b[i] == one)
		{
			_bb[i]  = true;
			_p[i]   = p;
			_ds[i]  = ds;
			_v[i]   = v;
			_dv[i]  = dv;
			_rot[i] = rot;
			_ang[i] = ang;
			_dx[i]	= T(1);
			count++;
		}
	if(count<_b.size()) return;

	for(i=0; i< _b.size(); i++) _bb[i]=false;
	count = 0;
	_cd.resetSize();	
	
	// All new positions are calculated, and we are ready to look for collision
	for(i=0; i< _b.size(); i++)
	{
		for(j=i+1; j< _b.size(); j++)
			_computeBB(i, j);
		_computeAllBP(i);
	}

	if(_cd.size()>0)							// Treating collision
	{												
		_makeUniqueness(1);

		for(i=_cd.size()-1; i>=0; i=_cd.size()-1)
		{
			C_d<T> c = _cd[i];
			_cd.removeIndex(i);
			if(c.type==1)
				bbCollision(c.i, c.j, c.r, c.dx, c.dx*dt);
			else if(c.type==2)
				bpCollision(c.i, c.j, c.r, c.dx, c.dx*dt);
		}
	}

	for(i=0; i< _b.size(); i++)
		_b[i]->move(_ds[i],_v[i],_rot[i],_ang[i]);

//	testEnergi();
}



template <class T, int n>
void CollisionController<T,n>::bbCollision(int i, int j, T r, T dx, T dt)
{
	// Beregner ny posisjon,hastighet,rotasjon umiddelbart før kollisjonen for hvert objekt
	Point<T,n>  pi,pj;
	Vector<T,n> vi,vj;
	_findCollPos(i, dx, pi, vi);
	_findCollPos(j, dx, pj, vj);

	// Beregner ny hastighet umiddelbart etter kollisjonen for hvert objekt
	UnitVector<T,n> d = pi-pj;
//	T d_len=d.length(); d /= d_len;
//	T m1  = _b[i]->a1;
//	T m2  = _b[j]->a1;
//	T m3  = _b[i]->a2*_b[j]->a3;
//	T m4  = _b[j]->a2*_b[i]->a3;
	T m1  = _b[i]->_mass/_b[i]->k;
	T m2  = _b[j]->_mass/_b[j]->k;
	T m3  = 2*m2;
	T m4  = 2*m1;
		// Dekomponere hastighetene med hensyn på avstandsvektoren
	T ad1 = (vi*d);//r;
	T ad2 = (vj*d);//r;
		// bruke loven for elastiske støt for komponenten normalt på avstandsvektoren
	T vd1 = ((m1-m2)*ad1+m3*ad2)/(m1+m2);
	T vd2 = ((m2-m1)*ad2+m4*ad1)/(m1+m2);
	vi +=  ((vd1-ad1))*d; // Ny hastighet for objekt i.
	vj +=  ((vd2-ad2))*d; // Ny hastighet for objekt j.
/*	if(fabs(r-d_len)> 1e-10)
	{
		cout << "feil:" << r-d_len << "r:" << r << " dist=" << d_len << endl;
	}*/
	// finn ny pos etc.
	_b[i]->findNext(pi, vi, dt, _ds[i], _v[i], _rot[i], _ang[i]);
	_p[i]  = pi + _ds[i];
	_dv[i] = _v[i] - vi;
	_b[j]->findNext(pj, vj, dt, _ds[j], _v[j], _rot[j], _ang[j]);
	_p[j]  = pj + _ds[j];
	_dv[j] = _v[j] - vj;

	// Finne kollisjon etter koreksjon av retning og hastighet.
	int k;
	for(k=0; k< _b.size(); k++)
		if(k != i && k != j)
			_computeBB(i, k);
	_computeAllBP(i);
	for(k=0; k< _b.size(); k++)
		if(k != i && k != j)
			_computeBB(j, k);
	_computeAllBP(j);
	_makeUniqueness(2);
}


template <class T, int n>
void CollisionController<T,n>::bpCollision(int i, int j, T r, T dx, T dt)
{
	// Beregner ny posisjon,hastighet,rotasjon umiddelbart før kollisjonen for ballen
	Point<T,n>  pi;
	Vector<T,n> vi;
	_findCollPos(i, dx, pi, vi);
	// Beregner ny hastighet umiddelbart etter kollisjonen for ballen
	Vector<T,n> no =_plane[j]->normal();
	vi -= (2*(vi*no))*no;

	// finn ny pos etc.
	_b[i]->findNext(pi, vi, dt, _ds[i], _v[i], _rot[i], _ang[i]);
	_p[i]  = pi + _ds[i];	
	_dv[i] = _v[i] - vi;

	// Finne kollisjon etter koreksjon av retning og hastighet.
	for(int k=0; k< _b.size(); k++)
		if(k != i)
			_computeBB(i, k);
	_computeAllBP(i, j);
	_makeUniqueness(3);
}


template <class T, int n>
void CollisionController<T,n>::testEnergi()
{
	static int count=0;

	if(count==0)
	{
		T eg=0;
		for(int i=0;i<_b.size();i++) eg += (_b[i]->_mass*(-9.81*_p[i][2])+ (_b[i]->_mass/_b[i]->k)*(_v[i]*_v[i]));
		cout << "Samla energi=" << eg << endl;
	}
	count ++;
	if(count == 1000) count = 0;
}


#endif   /* GM_COLLISION_H_ */
