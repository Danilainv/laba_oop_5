#pragma once

class MoveSpeed {

	int max_ms_;
	int cur_ms_;

public:

	MoveSpeed(int max_ms = 1)
		:max_ms_(max_ms), cur_ms_(max_ms) {
		if (this->max_ms_ < 1) this->max_ms_ = 1;
		if (this->cur_ms_ < 1) this->cur_ms_ = 1;
	}

	int maxMs() const {
		return max_ms_;
	}

	int curMs() const {
		return cur_ms_;
	}

	void wasteCurMs(int dist) {
		cur_ms_ -= dist;
		if (cur_ms_ < 0) cur_ms_ = 0;
	}

	void setMaxMs(int ms) {
		max_ms_ = ms;
	}

	void setCurMs(int ms) {
		cur_ms_ = ms;
	}

};