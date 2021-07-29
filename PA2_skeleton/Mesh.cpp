#include "Mesh.h"

using namespace std;

void Mesh::LoadMesh(string filename)
{
    ifstream file(filename);
    string line;
    if (!file.is_open())
    {
        cout << "failed to open!" << endl;
    }
    else
    {    //read the first letter of each line, if "v", get x,y,z; if "f", get the index of each vertex
        while (getline(file, line))
        {
            if (line.substr(0, 1) == "#")
                continue;
            else if (line.substr(0, 1) == "v")
            {
                float x, y, z;
                istringstream s(line.substr(2));
                s >> x;
                s >> y;
                s >> z;
                vertex v;
                v.position = vec3(x, y, z);
                mvertices.push_back(v);
            }
            else if (line.substr(0, 1) == "f")
            {
                int i, j, k;
                istringstream fs(line.substr(2));
                fs >> i;
                fs >> j;
                fs >> k;
                face f;
                f.vertex0 = i - 1;
                f.vertex1 = j - 1;
                f.vertex2 = k - 1;
                mfaces.push_back(f);
            }
        }
    }
    file.close();
}

void Mesh::FindNeighborFaces()
{
    for(int i = 0; i < mvertices.size(); i++)
    {
        for(int j = 0; j < mfaces.size(); j++)
        {
            if(mfaces[j].vertex0 == i || mfaces[j].vertex1 == i || mfaces[j].vertex2 == i)
            {
                mvertices[i].neighborFaces.push_back(j);
            }
        }
    }
}

void Mesh::ComputeFaceNormal()
{
    for(int i = 0; i < mfaces.size(); i++)
    {
        vec3 n1 = mvertices[mfaces[i].vertex1].position - mvertices[mfaces[i].vertex0].position;
        vec3 n2 = mvertices[mfaces[i].vertex2].position - mvertices[mfaces[i].vertex0].position;
        vec3 fnormal = n1.Cross(n2);
        fnormal.Normalize();
        mfaces[i].normal = fnormal;
    }
}

void Mesh::ComputeVertexNormal()
{
    for(int i = 0; i < mvertices.size(); i++)
    {
        vec3 vnormal;
        for(int j = 0; j < mvertices[i].neighborFaces.size(); j++)
        {
            vec3 n = mfaces[mvertices[i].neighborFaces[j]].normal;
            vnormal += n;
        }
        vnormal.Normalize();
        mvertices[i].normal = vnormal;
    }
}


void Mesh::DrawMesh()
{
    glColor3f(0.95, 0.95, 0.25);
    for(int i = 0; i < mfaces.size(); i++)
    {
        glBegin(GL_TRIANGLES);
        int v0 = mfaces[i].vertex0;
        int v1 = mfaces[i].vertex1;
        int v2 = mfaces[i].vertex2;
        glNormal3f(mvertices[v0].normal.x, mvertices[v0].normal.y, mvertices[v0].normal.z);
        glVertex3f(mvertices[v0].position.x, mvertices[v0].position.y, mvertices[v0].position.z);
		glNormal3f(mvertices[v1].normal.x, mvertices[v1].normal.y, mvertices[v1].normal.z);
        glVertex3f(mvertices[v1].position.x, mvertices[v1].position.y, mvertices[v1].position.z);
        glNormal3f(mvertices[v2].normal.x, mvertices[v2].normal.y, mvertices[v2].normal.z);
        glVertex3f(mvertices[v2].position.x, mvertices[v2].position.y, mvertices[v2].position.z);
        glEnd();
    }
}