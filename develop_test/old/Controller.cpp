#include "controller.h"

//remove any remaining Collisions that contains this Ball
void ControllerSurface::removeCollisionBall(Ball* obj)
{
	int i;
	for(i = 0; i < _mycollisions.size(); i++)
		if (_mycollisions[i] == obj )
			_mycollisions.removeIndex(i--);
}

//remove any remaining Collisions that contains this PPlane
void ControllerSurface::removeCollisionPlane(PPlane* obj)
{
	int i;
	for(i = 0; i < _mycollisions.size(); i++)
		if (_mycollisions[i] == obj )
			_mycollisions.removeIndex(i--);
}