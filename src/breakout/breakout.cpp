#include "palette.hpp"
#include <iostream>
#include <raylib.h>
#include <algorithm>
#include <raymath.h>
#include <breakout/breakout.hpp>
#include <box2d/box2d.h>

PhysicsWorld::PhysicsWorld(Vector2 gravity, float pixels_per_meter)
	: pixels_per_meter { pixels_per_meter }
{
	b2WorldDef world_def = b2DefaultWorldDef();
	world_def.gravity = b2Vec2{ gravity.x, gravity.y };
	world_def.userData = this;

	id = b2CreateWorld(&world_def);
}

PhysicsWorld::~PhysicsWorld() {
	b2DestroyWorld(id);
}

BreakoutBlockNode::BreakoutBlockNode(
	const PhysicsWorld& world,
	float x, float y,
	float width, float height,
	Color color,
	int score
)
	: PhysicsNodeRect2D(world, x, y, width, height, 1.0f, b2_kinematicBody, color)
	, score { score }
{}

static b2BodyId make_body(b2WorldId world_id, Rectangle rect, b2BodyType type = b2_staticBody) {
	PhysicsWorld& world = *static_cast<PhysicsWorld*>(b2World_GetUserData(world_id));
	float ppm = world.pixels_per_meter;
	float mpp = 1.0f / ppm;

	b2BodyDef body_def = b2DefaultBodyDef();
	body_def.type = type;
	body_def.position = b2Vec2{ rect.x + rect.width / 2, rect.y + rect.height / 2 };
	body_def.position = b2MulSV(mpp, body_def.position);

	b2BodyId body_id = b2CreateBody(world_id, &body_def);

	b2Polygon polygon = b2MakeBox(rect.width / 2 * mpp, rect.height / 2 * mpp);

	b2ShapeDef shape_def = b2DefaultShapeDef();
	b2ShapeId shape_id = b2CreatePolygonShape(body_id, &shape_def, &polygon);

	b2Shape_SetRestitution(shape_id, 1.0f);
	b2Shape_SetFriction(shape_id, 0.0f);

	return body_id;
}

PhysicsNode2D::PhysicsNode2D(
	const PhysicsWorld& world,
	float x, float y,
	b2BodyType type
)
{
	float mpp = 1.0f / world.pixels_per_meter;

	b2BodyDef body_def = b2DefaultBodyDef();
	body_def.type = type;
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
		pos.x,
		pos.y,
		size.x,
		size.y
	};
}

PhysicsNodeRect2D::PhysicsNodeRect2D(
	const PhysicsWorld& world,
	float x, float y,
	float width, float height,
	float mass,
	b2BodyType type,
	Color color
)
	: PhysicsNode2D(world, x, y, type)
	, color { color }
{
	float mpp = 1.0f / world.pixels_per_meter;

	b2Polygon shape = b2MakeOffsetBox(
		width / 2 * mpp, height / 2 * mpp,
		b2MulSV(mpp, b2Vec2{ width / 2, height / 2 }),
		b2Rot_identity
	);
	b2ShapeDef shape_def = b2DefaultShapeDef();
	shape_def.enableHitEvents = true;
	shape_def.density = mass / (width * height * mpp * mpp);
	b2ShapeId shape_id = b2CreatePolygonShape(body_id, &shape_def, &shape);
	b2Shape_SetRestitution(shape_id, 1.0f);
	b2Shape_SetFriction(shape_id, 0.0f);

	size = Vector2{
		width,
		height
	};
}

void PhysicsNodeRect2D::draw() {
	Rectangle rect = get_rect();
	DrawRectangleRec(rect, color);
}

PhysicsNodeCircle2D::PhysicsNodeCircle2D(
	const PhysicsWorld& world,
	float x, float y,
	float radius, 
	float mass,
	b2BodyType type,
	Color color
)
	: PhysicsNode2D { world, x, y, type }
	, color { color }
{
	float mpp = 1.0f / world.pixels_per_meter;

	b2Circle circle {
		b2MulSV(mpp, b2Vec2 { x + radius, y + radius }),
		radius * mpp
	};
	b2ShapeDef shape_def = b2DefaultShapeDef();
	shape_def.enableHitEvents = true;
	shape_def.density = mass / (3.14159f * radius * radius * mpp * mpp);
	b2ShapeId shape_id = b2CreateCircleShape(
		body_id,
		&shape_def,
		&circle
	);
	b2Shape_SetRestitution(shape_id, 1.0f);
	b2Shape_SetFriction(shape_id, 0.0f);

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

Breakout::Breakout()
	: world { Vector2Zeros }
	, paddle_node { 
		world,
		0, 0,
		paddle_width, paddle_height,
		1.0f,
		b2_kinematicBody,
		THEME_COLOR_TEXT,
	}
	, ball_node { 
		world,
		0, 0,
		ball_radius,
		1.0f,
		b2_dynamicBody,
		THEME_COLOR_RED,
	}
{
	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();
	// add surrounding walls to world
	// top wall
	make_body(
		world.id,
		Rectangle{ 0, -10, static_cast<float>(screen_width), 10 }
	);
	// bottom wall
	make_body(
		world.id,
		Rectangle{ 0, static_cast<float>(screen_height), static_cast<float>(screen_width), 10 }
	);
	// left wall
	make_body(
		world.id,
		Rectangle{ -10, 0, 10, static_cast<float>(screen_height) }
	);
	// right wall
	make_body(
		world.id,
		Rectangle{ static_cast<float>(screen_width), 0, 10, static_cast<float>(screen_height) }
	);

	new_game();
}

SceneCommand Breakout::update() {
	update_paddle();
	update_ball();
	update_blocks();

	update_physics();

	draw();

	if (IsKeyPressed(KEY_Q)) {
		return SceneCommandPop{};
	}
	return {};
}

void Breakout::draw(){
	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	DrawText(std::to_string(score).c_str(), 5, 5, 20, THEME_COLOR_TEXT);

	paddle_node.draw();
	ball_node.draw();
	for (const auto& block : blocks) {
		block->draw();
	}
}

void Breakout::update_physics() {
	b2World_Step(world.id, GetFrameTime(), 1);

	b2ContactEvents contact_events = b2World_GetContactEvents(world.id);
	for (int i = 0; i < contact_events.hitCount; ++i) {
		const b2ContactHitEvent& hit_event = contact_events.hitEvents[i];
		b2ShapeId shape_id_a = hit_event.shapeIdA;
		b2ShapeId shape_id_b = hit_event.shapeIdB;

		b2BodyId body_a = b2Shape_GetBody(shape_id_a);
		b2BodyId body_b = b2Shape_GetBody(shape_id_b);

		PhysicsNode2D* node_a = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_a));
		PhysicsNode2D* node_b = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_b));
		if (node_a && node_b) {
			on_collision(*node_a, *node_b, hit_event);
		}
	}
}

void Breakout::on_collision(
	PhysicsNode2D& node_a, PhysicsNode2D& node_b,
	const b2ContactHitEvent& contact_hit_event
) {
	if (&node_b == &ball_node) {
		on_collision(node_b, node_a, contact_hit_event);
		return;
	}

	if(&node_a == &ball_node && &node_b == &paddle_node) {
		float ppm = world.pixels_per_meter;
		b2Vec2 contact_point_b2 = contact_hit_event.point;
		contact_point_b2 = b2MulSV(ppm, contact_point_b2);

		Vector2 contact_point { contact_point_b2.x, contact_point_b2.y };
		Vector2 paddle_pos = paddle_node.get_position(); 
		float paddle_center_x = paddle_pos.x + paddle_node.get_width() / 2;
		float offset = contact_point.x - paddle_center_x;
		float offset_percent = offset / (paddle_node.get_width() / 2);
		offset_percent = std::clamp(offset_percent, -1.0f, 1.0f);

		float impulse_angle = std::asin(offset_percent);

		float impulse_magnitude = std::lerp(
			impulse_magnitude_min,
			impulse_magnitude_max,
			std::abs(offset_percent)
		);

		b2Vec2 normal = contact_hit_event.normal;
		b2Vec2 impulse_dir = b2RotateVector(
			b2MakeRot(impulse_angle),
			normal
		);
		b2Vec2 impulse = b2MulSV(
			impulse_magnitude,
			impulse_dir
		);

		float mpp = 1.0f / world.pixels_per_meter;
		impulse = b2MulSV(mpp, impulse);

		b2Vec2 cur_vel = b2Body_GetLinearVelocity(ball_node.body_id);
		float cur_speed = b2Length(cur_vel);

		b2Body_ApplyLinearImpulseToCenter(
			ball_node.body_id,
			impulse,
			true
		);
	}

	BreakoutBlockNode* block_node_ptr = dynamic_cast<BreakoutBlockNode*>(&node_b);
	if (&node_a == &ball_node && block_node_ptr) {
		break_block(block_node_ptr);
	}
}

void Breakout::new_game() {
	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	Vector2 paddle_pos {
		screen_width / 2.0f - paddle_node.get_width() / 2,
		screen_height - paddle_node.get_height() - paddle_margin
	};
	paddle_node.set_position(paddle_pos);

	Vector2 ball_pos {
		paddle_pos.x + paddle_node.get_width() / 2 - ball_node.get_width() / 2,
		paddle_pos.y - ball_node.get_height() - ball_start_offset
	};
	ball_node.set_position(ball_pos);

	round_num = 0;
	// add blocks
	new_blocks(true);

	score = 0;
	started_game = false;
}

void Breakout::update_paddle() {
	int screen_width = GetScreenWidth();

	int input = 0;
	if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
		input = -1;
	} else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
		input = 1;
	}

	Vector2 paddle_pos = paddle_node.get_position();
	if (paddle_pos.x < 0) {
		paddle_pos.x = 0;
		paddle_node.set_position(paddle_pos);
		input = std::max(input, 0);
	} else if (paddle_pos.x + paddle_node.get_width() > screen_width) {
		paddle_pos.x = screen_width - paddle_node.get_width();
		paddle_node.set_position(paddle_pos);
		input = std::min(input, 0);
	}

	float mpp = 1.0f / world.pixels_per_meter;
	b2Body_SetLinearVelocity(
		paddle_node.body_id,
		b2MulSV(mpp, b2Vec2{ input * paddle_speed, 0 })
	);
}

void Breakout::update_blocks() {
	if(blocks_move_in_timer) {
		blocks_move_in_timer->update();
		if (blocks_move_in_timer->triggered) {
			// set the velocity of all blocks to 0
			for (auto& block : blocks) {
				b2Body_SetLinearVelocity(
					block->body_id,
					b2Vec2{ 0, 0 }
				);
			}

			blocks_move_in_timer = nullptr;
		}
	}
}

void Breakout::update_ball() {
	if (!started_game) {
		// move with the paddle
		Vector2 paddle_pos = paddle_node.get_position();
		Vector2 ball_pos = ball_node.get_position();
		ball_pos.x = paddle_pos.x + paddle_node.get_width() / 2 - ball_node.get_width() / 2;

		ball_node.set_position(ball_pos);

		if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
			float mpp = 1.0f / world.pixels_per_meter;

			started_game = true;
			int dir = GetRandomValue(0, 1) * 2 - 1;
			b2Vec2 velocity = b2Vec2{
				dir * ball_start_speed / std::sqrt(2.0f),
				-ball_start_speed / std::sqrt(2.0f)
			};
			velocity = b2MulSV(mpp, velocity);
			b2Body_SetLinearVelocity(
				ball_node.body_id,
				velocity
			);
		}
	}

	if (started_game){
		// clamp speed
		b2Vec2 cur_vel = b2Body_GetLinearVelocity(ball_node.body_id);
		float min_component_vel_m = ball_min_component_value / world.pixels_per_meter;
		float max_component_vel_m = ball_max_component_value / world.pixels_per_meter;

		b2Vec2 new_vel = b2Vec2{
			cur_vel.x,
			cur_vel.y
		};

		new_vel = b2Clamp(
			new_vel,
			b2Vec2{ -max_component_vel_m, -max_component_vel_m },
			b2Vec2{ max_component_vel_m, max_component_vel_m }
		);

		if (std::abs(new_vel.x) < min_component_vel_m) {
			new_vel.x = (new_vel.x < 0 ? -1 : 1) * min_component_vel_m;
		}
		if (std::abs(new_vel.y) < min_component_vel_m) {
			new_vel.y = (new_vel.y < 0 ? -1 : 1) * min_component_vel_m;
		}

		float dist = b2Distance(cur_vel, new_vel);
		if (!FloatEquals(dist, 0.0f)) {
			b2Body_SetLinearVelocity(
				ball_node.body_id,
				new_vel
			);
		}
	}
}

void Breakout::new_blocks(bool instant) {
	int screen_width = GetScreenWidth();

	float block_width = (screen_width - block_margin * 2 + block_gap) / blocks_per_row - block_gap;
	float offset_top = block_margin_top;
	float total_height = block_height * num_rows + block_gap * (num_rows - 1);
	b2Vec2 velocity = b2Vec2{
		0,
		(total_height + block_margin_top)
		/ blocks_move_in_time
		/ world.pixels_per_meter
	};
	if (!instant) {
		// start offscreen
		offset_top = -total_height;
	}
	int base_score = base_block_score * std::pow(score_mult_per_round, round_num);
	for (int row = 0; row < num_rows; ++row) {
		float offset_left = block_margin;
		Color color = block_colors[row % (sizeof(block_colors) / sizeof(Color))];
		int score = base_score * std::pow(score_mult_per_row, num_rows - row - 1);

		for(int block_i = 0; block_i < blocks_per_row; ++block_i) {
			std::unique_ptr<BreakoutBlockNode> breakout_block = std::make_unique<BreakoutBlockNode>(
				world,
				offset_left,
				offset_top,
				block_width,
				block_height,
				color,
				score
			);
			if (!instant) {
				b2Body_SetLinearVelocity(
					breakout_block->body_id,
					velocity
				);
			}

			blocks.push_back(std::move(breakout_block));

			offset_left += block_width + block_gap;
		}
		offset_top += block_height + block_gap;
	}

	if(!instant) {
		blocks_move_in_timer = std::make_unique<Timer>(blocks_move_in_time);
	} else {
		blocks_move_in_timer = nullptr;
	}

	++round_num;
}

void Breakout::break_block(BreakoutBlockNode* block) {
	score += block->score;
	blocks.erase(
		std::remove_if(
			blocks.begin(),
			blocks.end(),
			[&](const std::unique_ptr<BreakoutBlockNode>& b) { return b.get() == block; }
		),
		blocks.end()
	);

	if (blocks.empty()){
		new_blocks(false);
	}
}
