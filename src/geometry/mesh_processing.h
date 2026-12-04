#pragma once
#include "mesh.h"

class MeshProcessing
{
public:
    static Mesh laplacian_smoothing(const Mesh& mesh, double tau);
    static Mesh add_noise(const Mesh& mesh, double amplitude);
private:

};