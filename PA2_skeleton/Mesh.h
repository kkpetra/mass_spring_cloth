#pragma once
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "vector.h"
#include "vertex.h"
#include "face.h"
#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glu.h>

using namespace std;

class Mesh
{
public:
    vector<vertex> mvertices;
    vector<face> mfaces;
    
public:
    void        LoadMesh(string filename);
    void        FindNeighborFaces();
    void        ComputeFaceNormal();
    void        ComputeVertexNormal();
    void        DrawMesh();
};

