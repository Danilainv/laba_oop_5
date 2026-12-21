#pragma once
#include <fstream>
#include <string>
#include "Serialization.h" 

class FileValidator {

public : 
	static constexpr const char* SIGNATURE = "GAME_SAVE_V1";
	static constexpr int VERSION = 1;


	inline static bool validateSignature(std::istream& is) {
		std::string sig;
		if (!std::getline(is, sig)) return false;
		if (!sig.empty() && sig.back() == '\r') sig.pop_back();
		return sig == SIGNATURE;
	}

	inline static bool validateVersion(std::istream& is, int expected = VERSION) {
		std::string line;
		if (!std::getline(is, line)) return false;
		if (!line.empty() && line.back() == '\r') line.pop_back();
		try {
			return std::stoi(line) == expected;
		}
		catch (...) {
			return false;
		}
	}	


	inline static bool validateChecksum(std::istream& is, const std::string& body) {
		std::string line;
		if (!std::getline(is, line)) return false;
		if (!line.empty() && line.back() == '\r') line.pop_back();
		try {
			unsigned int stored = static_cast<unsigned int>(std::stoul(line, nullptr, 16));
			return stored == crc32(body);
		}
		catch (...) {
			return false;
		}
	}


	inline static bool validateAndRead(const std::string& filename, std::string& outBody, std::string& err) {

		std::ifstream in(filename, std::ios::binary);
		if (!in.is_open()) { err = "cannot open file"; return false; }

		if (!validateSignature(in)) { err = "bad signature"; return false; }
		if (!validateVersion(in)) { err = "bad version"; return false; }

		std::string crcline;
		
		if (!std::getline(in, crcline)) { err = "miss checksum"; return false; }
		if (!crcline.empty() && crcline.back() == '\r') crcline.pop_back();

		std::ostringstream body;
		body << in.rdbuf();
		outBody = body.str();

		try {
			unsigned int stored = static_cast<unsigned int>(std::stoul(crcline, nullptr, 16));
			if (stored != crc32(outBody)) { err = "checksum bad"; return false; }
		}
		catch (...) {
			err = "bad checksum format";
			return false;
		}

		return true;

	}

};


