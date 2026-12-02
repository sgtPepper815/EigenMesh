#pragma once
#include "mesh.h"

class MeshProcessing
{
public:
    static Mesh laplacian_smoothing(const Mesh& mesh, double tau);
private:

};