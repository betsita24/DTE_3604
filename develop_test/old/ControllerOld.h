#pragma once


template <class T, int n>
class Collision
{
private:
        Ball<T,n>			*_ball1,  *pball2;
        PPlane<T>			*_plane;
        T				_x;
        int				_type;	//1 - ball with ball , 2 - ball with plane.
public:
        Collision(Ball<T,n>* ball, PPlane<T,n>* plane, T x) { _ball1 = ball; _ball2 =  NULL; _plane = plane; _x = x; _type = 2;}
        Collision(Ball<T,n>* ball, Ball<T,n>* ball1, T x)   { _ball1 = ball; _ball2 = ball1; _plane =  NULL; _x = x; _type = 1;}

public:
        bool operator< (const Collision& c) const { return _x < c._x; }
        bool operator> (const Collision& c) const { return c._x < _x; }
	bool operator== ( const Collision& c) const;
        bool operator== ( const Ball<T,n>* b) const;
        bool operator== ( const PPlane<T,n>* p) const;

};

//This operator is used to make sure the object ball1 or ball2 only occurs once in the collision list.
template <class T,int n>
bool Collision<T,n>::operator== ( const Collision& c) const
{
	if (_type == 1)
	{
                if (c._type == 1) return ( (_ball1 == c._ball1) || (_ball1 == c._ball2) || (_ball2 == c._ball1) || (_ball2 == c._ball2) );
                else return ( (_ball1 == c._ball1) || (_ball2 == c._ball1) );
	}
	else
	{
                if (c._type == 1) return ( (c._ball1 == c._ball1) || (c._ball2 == c._ball1) );
                else return ( (_ball1 == c._ball1) );
	}
}

template <class T,int n>
bool Collision<T,n>::operator== ( const Ball<T,n>* b) const
{
	if (_type == 1)
                return ( (_ball1 == b) || (_ball2 == b));
	else
                return (_ball1 == b);
}

template <class T,int n>
bool Collision<T,n>::operator== ( const PPlane<T,n>* p) const
{
        return (_plane == p);
}

class ControllerSurface: public virtual DisplayObject
{
        Array< Ball<T,n>* >		_myballs;
	Array< PPlane<T,n>* >		_myplanes;
	Array< Collision<T,n>* >	_mycollisions;

protected:
	void removeCollisionBall(Ball* obj);
	void removeCollisionPlane(Plane* obj);

//THE CONTROLLER PART
public:
/* 
	Overloaded operators that will intercept calls to insert and remove if the object is
	of type Ball or PPlane. Ther objects will be sendt directly trough to the displayoject
	and NOT be a part of the Coltrollers methods.
*/
        void insert(Ball* obj){ DisplayObject::insert(obj); _myballs.insert(obj); }
        void remove(Ball* obj){ DisplayObject::remove(obj); removeCollisionBall(obj); _myballs.remove(obj); }

        void insert(PPlane* obj){ DisplayObject::insert(obj); _myplanes.insert(obj); }
        void remove(PPlane* obj){ DisplayObject::remove(obj); removeCollisionPlane(obj); _myplanes.remove(obj); }

};
