#include <node/timer.hpp>

Timer::Timer(float duration, bool start_immediately)
	: duration(duration)
{
	if (start_immediately) {
		start();
	}
}

Timer::Timer()
	: Timer(0.0f, false)
{}

void Timer::notification(Notification what) {
	Base::notification(what);
	if(what != Notification::Update) {
		return;
	}

	if(triggered && !just_triggered) {
		return;
	}
	double cur_time = GetTime();

	if (cur_time - start_time >= duration) {
		if (!triggered) {
			triggered = true;
			just_triggered = true;
		} else {
			just_triggered = false;
		}
	}
}

void Timer::start() {
	start_time = GetTime();
	started = true;
}
