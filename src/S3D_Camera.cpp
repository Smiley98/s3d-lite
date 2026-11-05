
inline Matrix S3D_CameraRotationMatrix(S3D_Camera camera)
{
	Matrix rotation = QuaternionToMatrix(QuaternionFromEuler(camera.pitch * DEG2RAD, camera.yaw * DEG2RAD, 0.0f));
	return rotation;
}

inline Matrix S3D_CameraViewMatrix(S3D_Camera camera)
{
	Matrix mat_cam = S3D_CameraRotationMatrix(camera) * MatrixTranslate(camera.position.x, camera.position.y, camera.position.z);
	Matrix mat_view = MatrixInvert(mat_cam);
	return mat_view;
}

void S3D_CameraUpdate(S3D_Camera* camera)
{
	static bool camera_enabled_prev = false;
	static bool camera_enabled_curr = true;

	camera_enabled_curr = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
	if (camera_enabled_curr != camera_enabled_prev)
	{
		if (camera_enabled_curr)
			DisableCursor();
		else
			EnableCursor();
	}
	camera_enabled_prev = camera_enabled_curr;

	if (camera_enabled_curr)
	{
		float dt = GetFrameTime();

		Vector2 mouse_delta = GetMouseDelta();
		camera->yaw += mouse_delta.x * camera->speed_angular * dt;
		camera->pitch += mouse_delta.y * camera->speed_angular * dt;
		
		Matrix rotation = S3D_CameraRotationMatrix(*camera);
		Vector3 local_x = { rotation.m0, rotation.m1, rotation.m2 };
		Vector3 local_y = { rotation.m4, rotation.m5, rotation.m6 };
		Vector3 local_z = { rotation.m8, rotation.m9, rotation.m10 };

		if (IsKeyDown(KEY_W)) camera->position -= local_z * camera->speed_linear * dt;
		if (IsKeyDown(KEY_S)) camera->position += local_z * camera->speed_linear * dt;
		if (IsKeyDown(KEY_A)) camera->position -= local_x * camera->speed_linear * dt;
		if (IsKeyDown(KEY_D)) camera->position += local_x * camera->speed_linear * dt;
		if (IsKeyDown(KEY_LEFT_SHIFT)) camera->position -= local_y * camera->speed_linear * dt;
		if (IsKeyDown(KEY_SPACE)) camera->position += local_y * camera->speed_linear * dt;
	}
}
