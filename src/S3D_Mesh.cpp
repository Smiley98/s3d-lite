
static void S3D_LoadMeshPar(S3D_Mesh* mesh, par_shapes_mesh* par)
{
	mesh->indices.resize((size_t)par->ntriangles * 3);
	mesh->positions.resize((size_t)par->npoints);
	mesh->normals.resize((size_t)par->npoints);
	mesh->tcoords.resize((size_t)par->npoints);

	memcpy(mesh->indices.data(), par->triangles, sizeof(uint16_t) * par->ntriangles * 3);
	memcpy(mesh->positions.data(), par->points, sizeof(Vector3) * par->npoints);
	memcpy(mesh->normals.data(), par->normals, sizeof(Vector3) * par->npoints);
	memcpy(mesh->tcoords.data(), par->tcoords, sizeof(Vector2) * par->npoints);
}

void S3D_LoadMeshPlane(S3D_Mesh* mesh)
{
	par_shapes_mesh* par = par_shapes_create_plane(1, 1);
	par_shapes_translate(par, -0.5f, -0.5f, 0.0f);
	S3D_LoadMeshPar(mesh, par);
	par_shapes_free_mesh(par);
}

void S3D_LoadMeshSphere(S3D_Mesh* mesh)
{
	par_shapes_mesh* par = par_shapes_create_parametric_sphere(8, 8);
	S3D_LoadMeshPar(mesh, par);
	par_shapes_free_mesh(par);
}

void S3D_UnloadMesh(S3D_Mesh* mesh)
{
	mesh->indices.clear();
	mesh->positions.clear();
	mesh->normals.clear();
	mesh->tcoords.clear();
}
