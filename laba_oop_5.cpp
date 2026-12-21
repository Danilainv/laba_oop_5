#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

#include "GameField.h"
#include "Base.h"
#include "GameFacade.h"
#include "Commands.h"
#include "CommandHendler.h"

#include "LogEvent.h"
#include "Loggers.h"
#include "FormatterFactory.h"
#include "Formatters.h"

#include "LoggingProxy.h"

void setup_handlers(GameFacade& facade) {
    auto h1 = std::make_unique<CreateUnitHendler>();
    auto h2 = std::make_unique<MoveUnitHendler>();
    auto h3 = std::make_unique<AttackHendler>();
    auto h4 = std::make_unique<HealHendler>();
    auto h5 = std::make_unique<HexHendler>();
    auto h6 = std::make_unique<BuildHendler>();
    auto h7 = std::make_unique<ResearchHendler>();
    auto h8 = std::make_unique<InteractWithObjectHendler>();
    auto h9 = std::make_unique<UnitInfoHendler>();
    auto h10 = std::make_unique<BaseInfoHendler>();
    auto h11 = std::make_unique<FieldViewHendler>();
    auto h12 = std::make_unique<HelpHendler>();
    auto h13 = std::make_unique<SetLoggerHendler>();
    auto h14 = std::make_unique<SetFormatHendler>();
    auto h15 = std::make_unique<SaveGameHendler>();
    auto h16 = std::make_unique<LoadGameHendler>();
    auto h100 = std::make_unique<UnknownCommandHendler>();


    h16->setNext(std::move(h100));
    h15->setNext(std::move(h16));
    h14->setNext(std::move(h15));
    h13->setNext(std::move(h14));
    h12->setNext(std::move(h13));
    h11->setNext(std::move(h12));
    h10->setNext(std::move(h11));
    h9->setNext(std::move(h10));
    h8->setNext(std::move(h9));
    h7->setNext(std::move(h8));
    h6->setNext(std::move(h7));
    h5->setNext(std::move(h6));
    h4->setNext(std::move(h5));
    h3->setNext(std::move(h4));
    h2->setNext(std::move(h3));
    h1->setNext(std::move(h2));

    facade.setHandler(std::move(h1));
}

void run_commands(GameFacade& facade, const std::vector<std::string>& commands) {
    for (const auto& cmd : commands) {
        CommandResult r = facade.processInput(cmd);
        if (!r.message.empty()) {
            if (r.success) std::cout << r.message << "\n";
            else           std::cerr << r.message << "\n";
        }
    }
}

void scenarii_1() {

    GameField field(10, 10, 10);
    field.addBase(std::make_unique<Base>(500, 20, 3, 100, 50, 10), 0, 0);

    auto logger = std::make_shared<LoggingProxy>(
        std::make_unique<ConsoleLogger>(),
        std::make_shared<TextFormatter>());
    GameFacade facade(field, logger);
    setup_handlers(facade);

    run_commands(facade, {
        "set logger console",
        "set format text",
        "create unit Knight at 1,1",
        "create unit LightArcher at 2,1",
        "attack unit 0 target 1",
        "attack unit 0 target 1",
        "attack unit 0 target 1",
        "attack unit 0 target 1",
        "attack unit 0 target 1",
        "attack unit 0 target 1",
        "attack unit 0 target 1",
        "move unit 0 to 1,2",
        "save game game1.sav"
        });


}


void scenarii_2() {

    GameField field(10, 10, 10);
    field.addBase(std::make_unique<Base>(500, 20, 3, 100, 50, 10), 0, 0);
    auto logger = std::make_shared<LoggingProxy>(
        std::make_unique<ConsoleLogger>(),
        std::make_shared<TextFormatter>());
    GameFacade facade(field, logger);
    setup_handlers(facade);

    run_commands(facade, {
        "set logger console",
        "set format text",
        "load game game1.sav",
        "unit info 0",
        "unit info 1",
        "base info",
        "field view"
        });

}


void scenarii_3() {

    {
        std::ifstream in("game1.sav", std::ios::binary);
        if (!in.is_open()) {
            std::cerr << "game1.sav not found — run scenario 1 first.\n";
            return;
        }
        std::string content((std::istreambuf_iterator<char>(in)),
            std::istreambuf_iterator<char>());
        in.close();

        auto pos = content.find("\"hp\":");
        if (pos != std::string::npos && pos + 5 < content.size()) {
            char& c = content[pos + 5];
            c = (c == '9') ? '8' : '9';
        }

        std::ofstream out("game1_corrupted.sav", std::ios::binary | std::ios::trunc);
        out.write(content.data(), content.size());
    }

    GameField field(10, 10, 10);
    field.addBase(std::make_unique<Base>(500, 20, 3, 100, 50, 10), 0, 0);
    auto logger = std::make_shared<LoggingProxy>(
        std::make_unique<ConsoleLogger>(),
        std::make_shared<TextFormatter>());
    GameFacade facade(field, logger);
    setup_handlers(facade);

    run_commands(facade, {
        "set logger console",
        "set format text",
        "create unit Priest at 5,5",      
        "load game game1_corrupted.sav",   
        "unit info 0"                     
        });

}


void scenarii_4() {

    GameField field(10, 10, 10);
    field.addBase(std::make_unique<Base>(500, 20, 3, 100, 50, 10), 0, 0);
    auto logger = std::make_shared<LoggingProxy>(
        std::make_unique<ConsoleLogger>(),
        std::make_shared<TextFormatter>());
    GameFacade facade(field, logger);
    setup_handlers(facade);
    
    run_commands(facade, {
        "set logger console",
        "set format text",
        "create unit Knight at 1,1",
        "create unit Warlock at 3,3",
        "create unit HeavyArcher at 2,1",
        "attack unit 1 target 2",
        "attack unit 1 target 2",
        "hex unit 1 target 2",
        "unit info 2"
        });

    field.NextTurn();

    run_commands(facade, {
        "save game mid.sav",
        "attack unit 1 target 2",
        "attack unit 1 target 2",
        "unit info 2",        
        "load game mid.sav",    
        "unit info 2"           
        });

}


int main() {

    std::cout << "Choose scenarii\n 1.Save game\n 2.Load game\n 3.Broken save file\n 4.Save in combat\n";
    int a = 0;
    std::cin >> a;
    switch (a) {
    case 1: scenarii_1(); break;
    case 2: scenarii_2(); break;
    case 3: scenarii_3(); break;
    case 4: scenarii_4(); break;
    }

}

