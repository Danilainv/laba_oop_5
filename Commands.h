#pragma once
#include "Command.h"
#include "GameFacade.h"
#include <string>


class CreateUnitCommand : public Command {

    std::string type_;
    int x_, y_;

public:

    CreateUnitCommand(const std::string& type, int x, int y)
        : type_(type), x_(x), y_(y) {
    }

    CommandResult execute(GameFacade& facade) override {
        return facade.createUnit(type_, x_, y_);
    }

    std::string name() const override { return "create unit"; }

};

class BuildCommand : public Command {

    std::string type_;
    int x_, y_;

public:

    BuildCommand(const std::string& type, int x, int y)
        : type_(type), x_(x), y_(y) {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.build(type_, x_, y_);

    }

    std::string name() const override { return "build"; }

};

class ResearchCommand : public Command {

    std::string type_;

public:

    ResearchCommand(const std::string& type)
        : type_(type) {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.research(type_);

    }

    std::string name() const override { return "research"; }

};


class MoveUnitCommand : public Command {

    int id_;
    int x_, y_;

public:

    MoveUnitCommand(int id, int x, int y)
        : id_(id), x_(x), y_(y) {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.moveUnit(id_, x_, y_);

    }

    std::string name() const override { return "Move unit"; }

};


class AttackCommand : public Command {

    int attacker_id_;
    int target_id_;

public:

    AttackCommand(int attacker_id, int target_id)
        : attacker_id_(attacker_id), target_id_(target_id){
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.attackUnit(attacker_id_, target_id_);

    }

    std::string name() const override { return "Attack unit"; }

};


class HealCommand : public Command {

    int healer_id_;
    int target_id_;

public:

    HealCommand(int healer_id, int target_id)
        : healer_id_(healer_id), target_id_(target_id) {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.healUnit(healer_id_, target_id_);;

    }

    std::string name() const override { return "Heal unit"; }

};


class HexCommand : public Command {

    int hexer_id_;
    int target_id_;

public:

    HexCommand(int hexer_id, int target_id)
        : hexer_id_(hexer_id), target_id_(target_id) {
    }

    CommandResult execute(GameFacade& facade) override {

         return facade.hexUnit(hexer_id_, target_id_);
        

    }

    std::string name() const override { return "Hex unit"; }

};


class InteractWithObjectCommand : public Command {

    int id_;

public:

    InteractWithObjectCommand(int id)
        : id_(id) {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.interactWithObject(id_);
        

    }

    std::string name() const override { return "interact with object"; }

};


class UnitInfoCommand : public Command {

    int id_;

public:

    UnitInfoCommand(int id)
        : id_(id) {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.unitInfo(id_);

    }

    std::string name() const override { return "unit info"; }

};


class BaseInfoCommand : public Command {


public:

    BaseInfoCommand() {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.baseInfo();

    }

    std::string name() const override { return "base info"; }

};


class FieldViewCommand : public Command {


public:

    FieldViewCommand() {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.fieldView();

    }

    std::string name() const override { return "field view"; }

};

class SetLoggerCommand : public Command {

    std::string type_;
    std::string path_;

public:

    SetLoggerCommand(std::string tp, std::string pt ) : type_(tp), path_(pt){
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.setLogger(type_, path_);

    }

    std::string name() const override { return "set logger"; }

};

class SetFormatCommand : public Command {

    std::string type_;

public:

    SetFormatCommand(std::string tp) : type_(tp) {
    }

    CommandResult execute(GameFacade& facade) override {

        return facade.setFormat(type_);

    }

    std::string name() const override { return "set format"; }

};


class HelpCommand : public Command {


public:

    HelpCommand() {
    }

    CommandResult execute(GameFacade& facade) override {
        std::string s = 
                "  create unit <type> at <x>,<y>\n"
				"  move unit <id> to <x>,<y>\n"
				"  attack unit <id> target <id>\n"
				"  heal unit <id> target <id> \n"
				"  hex unit <id> target <id>  \n"
				"  interact with object <id> \n"
				"  unit info <id>  \n"
				"  build <type> at <x>,<y>  \n"
				"  research <name>  \n"
				"  base info \n"
				"  field view \n"
				"  help     \n"
                "  quit / exit   \n";
        return {true, s};

    }

    std::string name() const override { return "help"; }

};

class UnknownCommand : public Command {


public:

    UnknownCommand() {
    }

    CommandResult execute(GameFacade& facade) override {

        return { false, "Unknown command\n" };

    }

    std::string name() const override { return "unknown command"; }

};

class SaveGameCommand : public Command {

    std::string fileName;

public:

    SaveGameCommand(std::string fn) : fileName(fn) {}

    CommandResult execute(GameFacade& facade) override {

        return facade.saveGame(fileName);

    }

    std::string name() const override { return "save game"; }

};

class LoadGameCommand : public Command {

    std::string fileName;

public:

    LoadGameCommand(std::string fn) : fileName(fn) {}

    CommandResult execute(GameFacade& facade) override {

        return facade.loadGame(fileName);

    }

    std::string name() const override { return "load game"; }

};