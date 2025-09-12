#include "node_scene.hpp"
#include "palette.hpp"
#include "raylib.h"
#include <physics.hpp>
#include <iostream>

Color b2_color_to_raylib(b2HexColor color) {
	return Color{
		static_cast<unsigned char>((color & 0xFF0000) >> 16),
		static_cast<unsigned char>((color & 0x00FF00) >> 8),
		static_cast<unsigned char>((color & 0x0000FF)),
		255
	};
}

static void debug_draw_circle(
	b2Vec2 b2_center,
	float radius,
	b2HexColor b2_color,
	void* context
) {
	Vector2 center = Vector2{ b2_center.x, b2_center.y };
	Color color = b2_color_to_raylib(b2_color);

	DrawCircleLinesV(
		center,
		radius,
		color
	);
}

static void debug_draw_point(
	b2Vec2 b2_p,
	float size,
	b2HexColor b2_color,
	void* context
) {
	Vector2 p = Vector2{ b2_p.x, b2_p.y };
	Color color = b2_color_to_raylib(b2_color);

	DrawPixelV(
		p,
		color
	);
}

static void debug_draw_segment(
	b2Vec2 b2_p1,
	b2Vec2 b2_p2,
	b2HexColor b2_color,
	void* context
) {
	Vector2 p1 = Vector2{ b2_p1.x, b2_p1.y };
	Vector2 p2 = Vector2{ b2_p2.x, b2_p2.y };
	Color color = b2_color_to_raylib(b2_color);

	DrawLineV(
		p1,
		p2,
		color
	);
}

static void debug_draw_polygon(
	const b2Vec2* vertices,
	int vertexCount,
	b2HexColor b2_color,
	void* context
) {
	std::vector<Vector2> points(vertexCount);
	for (int i = 0; i < vertexCount; ++i) {
		points[i] = Vector2{ vertices[i].x, vertices[i].y };
	}
	points.push_back(points[0]);

	Color color = b2_color_to_raylib(b2_color);

	DrawLineStrip(
		points.data(),
		points.size(),
		color
	);
}

static void debug_draw_solid_polygon(
	b2Transform transform,
	const b2Vec2* vertices,
	int vertexCount,
	float radius,
	b2HexColor b2_color,
	void* context
) {
	std::vector<Vector2> points(vertexCount);
	for (int i = 0; i < vertexCount; ++i) {
		b2Vec2 v = b2TransformPoint(transform, vertices[i]);
		points[i] = Vector2{ v.x, v.y };
	}
	points.push_back(points[0]);

	Color color = b2_color_to_raylib(b2_color);
	color.a = 127;

	DrawTriangleStrip(
		points.data(),
		points.size(),
		color
	);
}

static void debug_draw_string(
	b2Vec2 b2_position,
	const char* s,
	b2HexColor b2_color,
	void* context
) {
	Vector2 position = Vector2{ b2_position.x, b2_position.y };
	Color color = b2_color_to_raylib(b2_color);

	PhysicsWorld* world = static_cast<PhysicsWorld*>(context);
	std::shared_ptr<NodeScene> node_scene = std::dynamic_pointer_cast<NodeScene>(world->scene.lock());


	std::shared_ptr<CameraNode> camera_ptr;
	if (node_scene) {
		camera_ptr = node_scene->camera.lock();
	}

	if (camera_ptr && node_scene) {
		position = camera_ptr->world_to_screen(Vector2{ b2_position.x, b2_position.y });
		node_scene->end_camera();
	}

	DrawText(
		s,
		static_cast<int>(position.x),
		static_cast<int>(position.y),
		1,
		THEME_COLOR_TEXT
	);

	if (camera_ptr && node_scene) {
		node_scene->begin_camera();
	}
}

static void debug_draw_solid_circle(
	b2Transform transform,
	float radius,
	b2HexColor b2_color,
	void* context
) {
	b2Vec2 b2_center = b2TransformPoint(transform, b2Vec2_zero);
	Vector2 center = Vector2{ b2_center.x, b2_center.y };
	Color color = b2_color_to_raylib(b2_color);

	DrawCircleV(
		center,
		radius,
		color
	);
}

static void debug_draw_solid_capsule(
	b2Vec2 b2_p1,
	b2Vec2 b2_p2,
	float radius,
	b2HexColor b2_color,
	void* context
) {
	Vector3 p1 = Vector3{ b2_p1.x, b2_p1.y, 0.0f };
	Vector3 p2 = Vector3{ b2_p2.x, b2_p2.y, 0.0f };
	Color color = b2_color_to_raylib(b2_color);

	DrawCapsule(
		p1,
		p2,
		radius,
		10,
		10,
		color
	);

}

static void debug_draw_transform(
	b2Transform transform,
	void* context
) {
}

PhysicsWorld::PhysicsWorld(Vector2 gravity, float pixels_per_meter)
	: pixels_per_meter { pixels_per_meter }
{
	b2WorldDef world_def = b2DefaultWorldDef();
	world_def.gravity = b2Vec2{ gravity.x, gravity.y };
	world_def.userData = this;
	world_def.hitEventThreshold = 0.0f;

	id = b2CreateWorld(&world_def);

	debug_draw_callbacks = b2DefaultDebugDraw();

	debug_draw_callbacks.context = this;
	debug_draw_callbacks.drawShapes = true;
	debug_draw_callbacks.drawBodyNames = true;
	debug_draw_callbacks.drawBounds = true;
	// debug_draw_callbacks.drawMass = true;
	debug_draw_callbacks.drawBounds = true;

	debug_draw_callbacks.useDrawingBounds = false;

	debug_draw_callbacks.DrawPointFcn = debug_draw_point;
	debug_draw_callbacks.DrawSegmentFcn = debug_draw_segment;
	debug_draw_callbacks.DrawCircleFcn = debug_draw_circle;
	debug_draw_callbacks.DrawPolygonFcn = debug_draw_polygon;
	debug_draw_callbacks.DrawSolidPolygonFcn = debug_draw_solid_polygon;
	debug_draw_callbacks.DrawStringFcn = debug_draw_string;
	debug_draw_callbacks.DrawSolidCapsuleFcn = debug_draw_solid_capsule;
	debug_draw_callbacks.DrawSolidCircleFcn = debug_draw_solid_circle;
	debug_draw_callbacks.DrawTransformFcn = debug_draw_transform;

}

PhysicsWorld::~PhysicsWorld() {
	b2DestroyWorld(id);
}

void PhysicsWorld::set_gravity(Vector2 gravity) const {
	b2World_SetGravity(id, b2Vec2{ gravity.x, gravity.y });
}

Vector2 PhysicsWorld::get_gravity() const {
	b2Vec2 gravity = b2World_GetGravity(id);
	return Vector2{ gravity.x, gravity.y };
}

void PhysicsWorld::debug_draw() {
	b2World_Draw(id, &debug_draw_callbacks);
}
