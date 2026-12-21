#pragma once
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

class LogEvent {

public:

	std::string time;
	std::string level;
	std::string source;
	std::string message;



	static std::string getCurrentTime() {
		auto now = std::chrono::system_clock::now();
		std::time_t t = std::chrono::system_clock::to_time_t(now);

		std::tm tm_buf{};
#if defined(_WIN32)
		localtime_s(&tm_buf, &t);          // безопасная версия под MSVC
#else
		localtime_r(&t, &tm_buf);          // POSIX
#endif

		std::ostringstream os;
		os << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
		return os.str();
	}

	LogEvent() = default;

	LogEvent(std::string ts, std::string lvl, std::string src, std::string msg)
		: time(std::move(ts)), level(std::move(lvl)),
		source(std::move(src)), message(std::move(msg)) {
	}

};