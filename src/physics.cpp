#include <physics.hpp>
#include <raymath.h>
#include <iostream>
#include <vector>

static b2ShapeDef default_shape_def(const PhysicsNodeSettings& settings) {
	b2ShapeDef shape_def = b2DefaultShapeDef();

	shape_def.enableContactEvents = settings.enable_contact_events;
	shape_def.enableHitEvents = settings.enable_hit_events;
	shape_def.enableSensorEvents = settings.is_sensor || settings.enable_sensor_events;
	shape_def.isSensor = settings.is_sensor;
	shape_def.material.friction = settings.friction;
	shape_def.material.restitution = settings.restitution;

	shape_def.filter.categoryBits = settings.category;
	shape_def.filter.maskBits = settings.mask;

	return shape_def;
}

PhysicsWorld::PhysicsWorld(Vector2 gravity, float pixels_per_meter)
	: pixels_per_meter { pixels_per_meter }
{
	b2WorldDef world_def = b2DefaultWorldDef();
	world_def.gravity = b2Vec2{ gravity.x, gravity.y };
	world_def.userData = this;
	world_def.hitEventThreshold = 0.0f;

	id = b2CreateWorld(&world_def);
}

PhysicsWorld::~PhysicsWorld() {
	b2DestroyWorld(id);
}

PhysicsNode2D::PhysicsNode2D(
	const PhysicsWorld& world,
	float x, float y,
	PhysicsNodeSettings settings
)
	: settings { settings }
{
	float mpp = 1.0f / world.pixels_per_meter;

	b2BodyDef body_def = b2DefaultBodyDef();
	body_def.type = settings.type;
	body_def.position = b2Vec2{ x * mpp, y * mpp };
	body_def.userData = this;

	body_id = b2CreateBody(world.id, &body_def);
}

PhysicsNode2D::PhysicsNode2D(PhysicsNode2D&& other)
	: size { other.size }
	, body_id { other.body_id }
{
	other.body_id = b2_nullBodyId;
}

PhysicsNode2D& PhysicsNode2D::operator=(PhysicsNode2D&& other) {
	if (this != &other) {
		size = other.size;
		body_id = other.body_id;

		other.body_id = b2_nullBodyId;
	}
	return *this;
}

PhysicsNode2D::~PhysicsNode2D() {
	if (b2Body_IsValid(body_id)) {
		b2DestroyBody(body_id);
	}
}

Vector2 PhysicsNode2D::get_position() const {
	PhysicsWorld& world = *static_cast<PhysicsWorld*>(b2World_GetUserData(b2Body_GetWorld(body_id)));
	float ppm = world.pixels_per_meter;

	b2Vec2 position = b2Body_GetPosition(body_id);

	return Vector2{ position.x, position.y } * ppm;
}

void PhysicsNode2D::set_position(Vector2 pos) {
	PhysicsWorld& world = *static_cast<PhysicsWorld*>(b2World_GetUserData(b2Body_GetWorld(body_id)));
	float ppm = world.pixels_per_meter;

	b2Vec2 b2_position = b2Vec2{ pos.x, pos.y };
	b2_position = b2MulSV(1.0f / ppm, b2_position);

	b2Body_SetTransform(body_id, b2_position, b2Rot_identity);
}

Rectangle PhysicsNode2D::get_rect() const {
	Vector2 pos = get_position();
	return Rectangle{
		pos.x - size.x / 2,
		pos.y - size.y / 2,
		size.x,
		size.y
	};
}

PhysicsNodeRect2D::PhysicsNodeRect2D(
	const PhysicsWorld& world,
	float x, float y,
	float width, float height,
	float rounding,
	PhysicsNodeSettings settings,
	Color color
)
	: PhysicsNode2D(world, x, y, settings)
	, color { color }
	, rounding { rounding }
{
	add_shape(width, height);
}

PhysicsNodeRect2D::PhysicsNodeRect2D(
	const PhysicsWorld& world,
	Rectangle rect,
	float rounding,
	PhysicsNodeSettings settings,
	Color color
)
	: PhysicsNodeRect2D {
		world,
		rect.x + rect.width / 2, rect.y + rect.height / 2,
		rect.width, rect.height,
		rounding,
		settings,
		color
	}
{}

void PhysicsNodeRect2D::add_shape(float width, float height) {
	PhysicsWorld& world = *static_cast<PhysicsWorld*>(b2World_GetUserData(b2Body_GetWorld(body_id)));

	float width_m = world.px2m(width);
	float height_m = world.px2m(height);
	b2Polygon shape;
	if (FloatEquals(rounding, 0)) {
		shape = b2MakeBox(
			width_m / 2, height_m / 2
		);
	} else {
		shape = b2MakeRoundedBox(
			width_m / 2, height_m / 2,
			world.px2m(rounding)
		);
	}
	b2ShapeDef shape_def = default_shape_def(settings);
	shape_def.density = settings.mass / (width_m * height_m);
	b2ShapeId shape_id = b2CreatePolygonShape(body_id, &shape_def, &shape);

	size = Vector2{
		width,
		height
	};
}

void PhysicsNodeRect2D::set_size(Vector2 new_size) {
	Vector2 delta = new_size - size;
	float disp = Vector2LengthSqr(delta);
	if (FloatEquals(disp, 0.0f)) {
		return;
	}

	// destroy shape
	int n_shapes = b2Body_GetShapeCount(body_id);
	std::vector<b2ShapeId> shape_ids(n_shapes);
	n_shapes = b2Body_GetShapes(body_id, shape_ids.data(), n_shapes);
	for(int i = 0; i < n_shapes; ++i){
		b2ShapeId shape_id = shape_ids[i];
		b2DestroyShape(shape_id, false);
	}

	add_shape(new_size.x, new_size.y);
}

void PhysicsNodeRect2D::draw() {
	Rectangle rect = get_rect();
	if (FloatEquals(rounding, 0)) {
		DrawRectangleRec(rect, color);
	} else {
		DrawRectangleRounded(rect, rounding, 4, color);
	}
}

PhysicsNodeCircle2D::PhysicsNodeCircle2D(
	const PhysicsWorld& world,
	float x, float y,
	float radius, 
	PhysicsNodeSettings settings,
	Color color
)
	: PhysicsNode2D { world, x, y, settings }
	, color { color }
{
	float x_m = world.px2m(x);
	float y_m = world.px2m(y);
	float radius_m = world.px2m(radius);
	b2Circle circle {
		b2Vec2_zero,
		radius_m
	};
	b2ShapeDef shape_def = default_shape_def(settings);
	shape_def.density = settings.mass / (3.14159f * radius_m * radius_m);
	b2ShapeId shape_id = b2CreateCircleShape(
		body_id,
		&shape_def,
		&circle
	);

	size = Vector2{
		radius * 2,
		radius * 2
	};
}

void PhysicsNodeCircle2D::draw() {
	Rectangle rect = get_rect();
	DrawCircle(
		static_cast<int>(rect.x + rect.width / 2),
		static_cast<int>(rect.y + rect.height / 2),
		rect.width / 2,
		color
	);
}
