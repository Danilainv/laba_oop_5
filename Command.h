#pragma once

#include <string>

class GameFacade;

struct CommandResult {

	bool success = false;
	std::string message;

};


class Command {

public: 

	virtual ~Command() = default;
	virtual CommandResult execute(GameFacade& facade) = 0;
	virtual std::string name() const = 0;

};