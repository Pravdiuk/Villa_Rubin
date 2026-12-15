#include "GameLoop.h"
#include "Location.h"
#include "Player.h"
#include "World.h"
#include <iostream>
#include <string>
GameLoop::GameLoop()
    : m_world(new World()),
      m_player(nullptr),
      m_running(true) {
    m_world->loadMap();

    m_player = Player::create(m_world->getStartLocation());
    if (m_player == nullptr) {
        std::cerr << "Chyba: svet nema startovni lokaci, hra nemuze bezet.\n";
        m_running = false;
    }
}
GameLoop::~GameLoop() {
    delete m_player;
    delete m_world;
    m_player = nullptr;
    m_world = nullptr;
}
void GameLoop::showMenu() const {
    std::cout << "--- Vila Rubin ===\n";
    std::cout << "Dostupne prikazy:\n";
    std::cout << "  jdi <sever|jih|vychod|zapad> - presun do jine lokace\n";
    std::cout << "  rozhledni se                 - vypise aktualni lokaci\n";
    std::cout << "  napoveda                     - zobrazi toto menu\n";
    std::cout << "  konec                        - ukonci hru\n";
    printLocation();
}
void GameLoop::printLocation() const {
    if (m_player == nullptr) {
        return;
    }
    Location* current = m_player->getCurrentLocation();
    if (current == nullptr) {
        std::cout << "\nAktualni lokace neni k dispozici.\n";
        return;
    }
    std::cout << "\n" << current->getName() << "\n";
    std::cout << current->getDescription() << "\n";
}

void GameLoop::handle(const ParsedCommand& command) {
    if (command.type == CommandType::Move) {
        if (m_player != nullptr && m_player->move(command.direction)) {
            printLocation();
        } else {
            std::cout << "Tudy nejde.\n";
        }
        return;
    }
    if (command.type == CommandType::Look) {
        printLocation();
        return;
    }
    if (command.type == CommandType::Help) {
        showMenu();
        return;
    }
    if (command.type == CommandType::Quit) {
        m_running = false;
        return;
    }
    std::cout << "Nerozumim.\n";
}
void GameLoop::run() {
    showMenu();
    std::string line;
    while (m_running) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        ParsedCommand command = m_parser.parse(line);
        handle(command);
    }
}
