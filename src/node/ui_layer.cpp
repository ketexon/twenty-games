#include <scene.hpp>
#include <node/ui_layer.hpp>

void UILayer::notification(Notification what) {
	Base::notification(what);
	switch (what) {
		case Notification::PreDraw: {
			auto scene = this->scene.lock();
			if (scene->in_camera) {
				should_restore_camera = true;
				scene->end_camera();
			} else {
				should_restore_camera = false;
			}
			break;
		}
		case Notification::Draw: {
			if (should_restore_camera) {
				auto scene = this->scene.lock();
				scene->begin_camera();
			}
			break;
		}
	}
}
