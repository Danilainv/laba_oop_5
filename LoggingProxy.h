#pragma once

#include <memory>
#include <string>

#include "ILogger.h"
#include "IlogFormatter.h"

#include "Loggers.h"
#include "Formatters.h"
#include "FormatterFactory.h"

#include "opOutPut.h"

class LoggingProxy : public ILogger {

private :

	std::unique_ptr<ILogger> curr_lgr;
	std::shared_ptr<ILogFormatter> curr_fmt;

	void appleFormatterToCurrLogger() {
		if (curr_fmt && curr_lgr) curr_lgr->setFormatter(curr_fmt);
	}

public : 

	LoggingProxy(std::unique_ptr<ILogger> logger = nullptr, std::shared_ptr<ILogFormatter> fmt = nullptr)
		: curr_lgr(std::move(logger)), curr_fmt(std::move(fmt))
	{
		appleFormatterToCurrLogger();
	}

	void log(const LogEvent& event) override {
		if (!curr_lgr) return;
		return curr_lgr->log(event);
	}
	
	template <typename T>
	void logObject(const LogEvent& base, const T& obj) {
		std::ostringstream os;
		os << obj;                        
		LogEvent e = base;
		if (!e.message.empty()) e.message += ' ';
		e.message += os.str();
		log(e);
	}

	void setFormatter(std::shared_ptr<ILogFormatter> fmt) override {
		curr_fmt = std::move(fmt);
		appleFormatterToCurrLogger();
	}

	void setLogger(std::unique_ptr<ILogger> lgr) {
		curr_lgr = std::move(lgr);
		appleFormatterToCurrLogger();
	}


	bool setLoggerFromString(const std::string& type, const std::string& arg = "") {
		
		if (type == "null") {
			setLogger(std::make_unique<NullLogger>());
			return true;
		}
		if (type == "console") {
			setLogger(std::make_unique<ConsoleLogger>());
			return true;
		}
		if (type == "file") {
			if (arg.empty()) return false;
			auto fl = std::make_unique<FileLogger>(arg);
			if (!fl->isOpen()) {                 // файл не открылся — не подменяем логгер
				return false;
			}
			setLogger(std::move(fl));
			return true;
		}
		return false;
	}

	bool setFormatterFromString(const std::string& type) {
		auto fmt = createFormatter(type);
		if (!fmt) return false;
		setFormatter(std::move(fmt));
		return true;
	}


};