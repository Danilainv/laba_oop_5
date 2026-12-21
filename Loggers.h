#pragma once
#include "ILogger.h"
#include <iostream>
#include <fstream>
#include <memory>


class NullLogger : public ILogger {
public:

	void log(const LogEvent&) override {

	}

	void setFormatter(std::shared_ptr<ILogFormatter>) override {

	}

};


class ConsoleLogger : public ILogger {

	std::shared_ptr<ILogFormatter> formatter_;

public:

	ConsoleLogger(std::shared_ptr<ILogFormatter> fmt = nullptr) : formatter_(std::move(fmt)) {}

	void log(const LogEvent& event) override {
		if (formatter_) {
			std::cout << formatter_->format(event) << "\n";
		}
		else {
			std::cout << "[" << event.time << "] [" << event.level << "] [" << event.source << "] " << event.message << "\n";
		}
		if (!std::cout.good()) {
			std::cerr << "ConsoleLogger: stream error\n";
		}
	}

	void setFormatter(std::shared_ptr<ILogFormatter> fmt) override {
		formatter_ = std::move(fmt);
	}

};


class FileLogger : public ILogger {

	std::shared_ptr<ILogFormatter> formatter_;
	std::ofstream out_;
	std::string path_;

public:

	FileLogger(const std::string& path, std::shared_ptr<ILogFormatter> fmt = nullptr) : path_(path), formatter_(std::move(fmt)) {
		out_.open(path_, std::ios::out | std::ios::app);
		if (!out_.is_open()) {
			std::cerr << "FileLogger error: cannot open file " << path_ << "\n";
		}
	}

	~FileLogger() override = default;

	FileLogger(const FileLogger&) = delete;
	FileLogger& operator=(const FileLogger&) = delete;

	FileLogger(FileLogger&&) noexcept = default;
	FileLogger& operator=(FileLogger&&) noexcept = default;

	void log(const LogEvent& event) override {
		if (!out_.is_open()) {
			return;
		}
		if (formatter_) {
			out_ << formatter_->format(event) << "\n";
		}
		else {
			out_ << "[" << event.time << "] [" << event.level << "] [" << event.source << "] " << event.message << "\n";
		}

		if (!out_.good()) {
			std::cerr << "Filelogger error: fail write to file " << path_ << "\n";
			out_.clear();
		}
	}

	void setFormatter(std::shared_ptr<ILogFormatter> fmt) override {
		formatter_ = std::move(fmt);
	}

	bool isOpen() const { return out_.is_open(); }

};