#pragma once
#include "spring.h"
#include "Node.h"
#include <stdio.h>
#include <math.h>
#include <vector>
#include <algorithm>

using namespace std;

class mass_cloth
{
public:

	vector<Node *> nodes;
	vector<mass_spring *> spring;
	vector<Node*> faces;

	int			size_x, size_y, size_z; 
	double		dx, dy, dz; 
	double		structural_coef;
	double		shear_coef;
	double		bending_coef;
	int			iteration_n;
	int			drawMode;
	

	mass_cloth()
	{ 	 
	}
	~mass_cloth()
	{ 
		for (int i = 0; i < nodes.size(); i++){ delete nodes[i]; }
		for (int i = 0; i < spring.size(); i++){ delete spring[i]; }
		nodes.clear();
		spring.clear();
		faces.clear();
	}
	enum DrawModeEnum{
		DRAW_MASS_NODES,
		DRAW_SPRINGS,
		DRAW_FACES
	};
 
public:
	void init()
	{
		//Basic Implements 1. Init Nodes and Shear and Structural Springs
		//Init nodes
		for (int i = 0; i < size_y; i++) 
		{
			for (int j = 0; j < size_x; j++) 
			{
				Node *xp = new Node(vec3(j * dx - 25.0, i * dy + 10.0, i * dz+ 10.0));
				if(i == 0) xp->isFixed = true;
				nodes.push_back(xp);
			}
		}
		//Init structual springs 
		for (int i = 0; i < size_y; i++) 
		{//horizontal
			for (int j = 0; j < size_x - 1; j++) 
			{
				mass_spring* sp = new mass_spring(nodes[i * size_x + j], nodes[i * size_x + j + 1]);
				sp->spring_coef = structural_coef;
				spring.push_back(sp);
			}
		}
		for (int i = 0; i < size_y - 1; i++) 
		{//vertical
			for (int j = 0; j < size_x; j++) 
			{
				mass_spring* sp = new mass_spring(nodes[i * size_x + j], nodes[(i + 1) * size_x + j]);
				sp->spring_coef = structural_coef;
				spring.push_back(sp);
			}
		}
		//Init shear springs
		for (int i = 0; i < size_y - 1; i++) 
		{
			for (int j = 0; j < size_x - 1; j++) 
			{
				mass_spring* sp = new mass_spring(nodes[i * size_x + j], nodes[(i + 1) * size_x + j + 1]);
				sp->spring_coef = shear_coef;
				spring.push_back(sp);
			}
		}
		for (int i = 1; i < size_y; i++) 
		{
			for (int j = 0; j < size_x - 1; j++) 
			{
				mass_spring* sp = new mass_spring(nodes[i * size_x + j], nodes[(i - 1) * size_x + j + 1]);
				sp->spring_coef = shear_coef;
				spring.push_back(sp);
			}
		}

		//Additional Implements 1. Init Bending Spring
		for (int i = 0; i < size_y - 2; i++) 
		{
			for (int j = 0; j < size_x; j++) 
			{
				mass_spring* sp = new mass_spring(nodes[i * size_x + j], nodes[(i + 2) * size_x + j]);
				sp->spring_coef = bending_coef;
				spring.push_back(sp);
			}
		}
		for (int i = 0; i < size_y - 2; i++) 
		{
			for (int j = 0; j < size_x - 2; j++) 
			{
				mass_spring* sp = new mass_spring(nodes[i * size_x + j], nodes[i * size_x + j + 2]);
				sp->spring_coef = bending_coef;
				spring.push_back(sp);
			}
		}

		//Basic Implements 3-1. Generate Faces
		for (int i = 0; i < size_y - 1; i++) 
		{
			for (int j = 0; j < size_x - 1; j++) 
			{
				//face1
				faces.push_back(nodes[i * size_x + j]);
				faces.push_back(nodes[(i + 1) * size_x + j + 1]);
				faces.push_back(nodes[i * size_x + j + 1]);
				//face2
				faces.push_back(nodes[i * size_x + j]);
				faces.push_back(nodes[(i + 1) * size_x + j]);
				faces.push_back(nodes[(i + 1) * size_x + j + 1]);
			}
		}
		//Additional Implements 4-2. Initialize Texture Coordinates	

	}
	
	void computeNormal()
	{
		for (int i = 0; i < nodes.size(); i++) {
			nodes[i]->normal = vec3(0, 0, 0);
		}
		//Basic Implements 3-2. Compute Vertex Normal
		for(int i = 0; i < faces.size(); i += 3)
		{
			vec3 n1 = faces[i + 1]->position - faces[i]->position;
			vec3 n2 = faces[i + 2]->position - faces[i]->position;
			vec3 face_norm = n1.Cross(n2);
			face_norm.Normalize();
			faces[i]->normal += face_norm;
			faces[i + 1]->normal += face_norm;
			faces[i + 2]->normal += face_norm;
		}
		for (int i = 0; i < nodes.size(); i++) 
		{
			nodes[i]->normal.Normalize();
		}
	}
	
	void add_force(vec3 additional_force)
	{		 
		for (int i = 0; i < nodes.size(); i++)
		{
			nodes[i]->add_force(additional_force);
		}
	}

	void compute_force(double dt, vec3 gravity)
	{
		for (int i = 0; i < nodes.size(); i++)
		{
			nodes[i]->add_force(gravity * nodes[i]->mass);
		}
		/* Compute Force for all springs */
		for (int i = 0; i < spring.size(); i++)
		{
			spring[i]->internal_force(dt); 
		}
	}

	void integrate(double dt)
	{
		/* integrate Nodes*/
		for (int i = 0; i < nodes.size(); i++)
		{
			nodes[i]->integrate(dt);
		}
	}
	
	void collision_response(vec3 ground, vec3 sphere, float radius)
	{
		//Basic Implements 4. Collision Check with ground
		//Additional Implements 3. Collision Check with Mesh Object
		vec3 groundNormal = vec3(0.0, 1.0, 0.0);
		
		for(int i = 0; i < nodes.size(); i++)
		{	
			vec3 nodePosition = nodes[i]->position;
			vec3 nodeVelocity = nodes[i]->velocity;
			vec3 sphereNormal = nodes[i]->position - sphere;

			if ((nodePosition - ground).dot(groundNormal) < 0 && groundNormal.dot(nodeVelocity) < 0)
			{
				nodes[i]->velocity = nodeVelocity - 2 * ((groundNormal.dot(nodeVelocity)) * groundNormal);

			}
			//Additional Implements 2. Collision Check with Sphere
			 if (sphereNormal.length() <= radius && sphereNormal.dot(nodeVelocity) < 0)
			 {
			 	nodes[i]->velocity = (-1.5 * nodeVelocity);
			 }

		}

	}

	void mesh_collision()
	{
		
	}

	void draw();
};