#pragma once

#include "mesh.h"

class MeshCreator
{
public:
	static Mesh create_cube();
    static Mesh create_sphere(double radius, int stacks, int slices);
private:

};