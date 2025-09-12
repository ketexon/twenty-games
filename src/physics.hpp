#pragma once

#include <raylib.h>
#include <box2d/box2d.h>
#include <scene.hpp>
#include <node.hpp>
#include <concepts>
#include <memory>

struct PhysicsWorld {
	PhysicsWorld(Vector2 gravity = {0, -10.0f}, float pixels_per_meter = 1.0f);

	PhysicsWorld(const PhysicsWorld&) = delete;
	PhysicsWorld& operator=(const PhysicsWorld&) = delete;

	~PhysicsWorld();

	float pixels_per_meter = 1.0f;
	b2WorldId id;

	constexpr float px2m(float px) const {
		return px / pixels_per_meter;
	}

	constexpr float m2px(float m) const {
		return m * pixels_per_meter;
	}

	constexpr b2Vec2 px2m(b2Vec2 px) const {
		return b2Vec2 {
			px2m(px.x),
			px2m(px.y)
		};
	}

	constexpr b2Vec2 m2px(b2Vec2 m) const {
		return b2Vec2 {
			m2px(m.x),
			m2px(m.y)
		};
	}

	Vector2 get_gravity() const;
	void set_gravity(Vector2 gravity) const;

	void debug_draw();

	std::weak_ptr<Scene> scene;
private:
	b2DebugDraw debug_draw_callbacks;
};

template<typename T>
concept PhysicsCategory = requires(T t){
	{ static_cast<uint64_t>(t) } -> std::same_as<uint64_t>;
};

struct PhysicsNodeSettings {	
	b2BodyType type = b2_dynamicBody;
	float mass = 1.0f;
	float restitution = 1.0f;
	float friction = 0.0f;

	bool enable_contact_events = true;
	bool enable_hit_events = true;
	bool enable_sensor_events = true;
	bool is_sensor = false;

	uint64_t category = B2_DEFAULT_CATEGORY_BITS;
	uint64_t mask = B2_DEFAULT_MASK_BITS;

	constexpr static PhysicsNodeSettings dynamic_body(float mass) {
		return PhysicsNodeSettings{
			b2_dynamicBody,
			mass,
		};
	}

	constexpr static PhysicsNodeSettings kinematic_body() {
		return PhysicsNodeSettings{
			b2_kinematicBody,
		};
	}

	constexpr static PhysicsNodeSettings static_body() {
		return PhysicsNodeSettings{
			b2_staticBody,
		};
	}

	constexpr static PhysicsNodeSettings sensor() {
		return PhysicsNodeSettings::kinematic_body().as_sensor();
	}

	constexpr PhysicsNodeSettings& as_sensor() {
		is_sensor = true;
		return *this;
	}

	template<PhysicsCategory T>
	constexpr PhysicsNodeSettings& with_category(T category) {
		uint64_t category_u64 = static_cast<uint64_t>(category);
		this->category = category_u64;
		return *this;
	}

	template<PhysicsCategory T>
	constexpr PhysicsNodeSettings& filter_out(T category_mask) {
		uint64_t category_mask_u64 = static_cast<uint64_t>(category_mask);
		this->mask &= ~category_mask_u64;
		return *this;
	}
};

struct PhysicsNode2D : public Node {
	PhysicsNode2D(const PhysicsWorld& world, float x, float y, PhysicsNodeSettings settings = {});
	~PhysicsNode2D() override;

	PhysicsNode2D(const PhysicsNode2D&) = delete;
	PhysicsNode2D& operator=(const PhysicsNode2D&) = delete;

	PhysicsNode2D(PhysicsNode2D&&);
	PhysicsNode2D& operator=(PhysicsNode2D&&);

	inline Vector2 get_size() const {
		return size;
	}

	inline float get_width() const {
		return size.x;
	}

	inline float get_height() const {
		return size.y;
	}

	Vector2 get_position() const;
	void set_position(Vector2 pos);

	Rectangle get_rect() const;

	PhysicsNodeSettings settings;
	Vector2 size;
	b2BodyId body_id;
};

struct PhysicsNodeRect2D : public PhysicsNode2D {
	PhysicsNodeRect2D(const PhysicsWorld& world, float x, float y, float width, float height, float rounding, PhysicsNodeSettings settings, Color color = {});
	PhysicsNodeRect2D(const PhysicsWorld& world, Rectangle rect, float rounding, PhysicsNodeSettings settings, Color color = {});

	void draw() override;

	void set_size(Vector2 new_size);

	Color color;
	float rounding = 0.0f;

private:
	void add_shape(float width, float height);
};

struct PhysicsNodeCircle2D : public PhysicsNode2D {
	PhysicsNodeCircle2D(const PhysicsWorld& world, float x, float y, float radius, PhysicsNodeSettings settings, Color color);

	void draw() override;

	Color color;
};
