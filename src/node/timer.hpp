#pragma once

#include <node/node.hpp>

class Timer : public Node {
	REGISTER_CLASS(Timer, Node)
public:
	Timer();
	Timer(float duration, bool start_immediately = true);

	void notification(Notification what) override;

	void start();

	constexpr void reset()
	{
		started = false;
		triggered = false;
		just_triggered = false;
	}

	bool started = false;
	bool triggered = false;
	bool just_triggered = false;
	double start_time;
	float duration;
};
