#pragma once
#include "ILogFormatter.h"

class TextFormatter : public ILogFormatter {
public:

	std::string format(const LogEvent& event) const override {
        std::ostringstream os;
        os << '[' << event.time << "] ["
            << event.level << "] ["
            << event.source << "] "
            << event.message;
        return os.str();
	}

};

class JsonFormatter : public ILogFormatter {

private:
    static std::string escape(const std::string s) {
        std::ostringstream os;
        os << std::hex << std::uppercase << std::setfill('0');
        for (unsigned char c : s) {
            switch (c) {
            case '"':  os << "\""; break;
            case '\\': os << "\\\\"; break;
            case '\n': os << "\\n";  break;
            case '\r': os << "\\r";  break;
            case '\t': os << "\\t";  break;
            case '\b': os << "\\b";  break;
            case '\f': os << "\\f";  break;
            default:
                if (c < 0x20) {
                    os << "\\u" << std::setw(4) << static_cast<int>(c);
                }
                else {
                    os << static_cast<char>(c);
                }
            }
        }
        return os.str();
    }

    static std::string tsToIso(const std::string s) {
        // "YYYY-MM-DD HH:MM:SS" -> "YYYY-MM-DDTHH:MM:SS"
        std::string out = s;
        auto pos = out.find(' ');
        if (pos != std::string::npos) out[pos] = 'T';
        return out;
    }

public:

    std::string format(const LogEvent& event) const override {
        std::ostringstream os;
        os  << "{\"timestamp\":\"" << escape(tsToIso(event.time)) << "\","
            << "\"level\":\"" << escape(event.level) << "\","
            << "\"source\":\"" << escape(event.source) << "\","
            << "\"message\":\"" << escape(event.message) << "\"}";
        return os.str();
    }



};


class CsvFormatter : public ILogFormatter {

private:

    static std::string sanitize(const std::string s) {
        std::string out;
        out.reserve(s.size());
        for (char c : s) {
            if (c == ';' || c == '\n' || c == '\r') out.push_back(' ');
            else out.push_back(c);
        }
        return out;
    }

public:

    std::string format(const LogEvent& event) const override {
        std::ostringstream os;
        os  << sanitize(event.time) << ";"
            << sanitize(event.level) << ";"
            << sanitize(event.source) << ";"
            << sanitize(event.message);
        return os.str();
    }


};

