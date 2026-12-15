#ifndef VILA_RUBIN_GAMELOOP_H
#define VILA_RUBIN_GAMELOOP_H
#include "CommandParser.h"
class World;
class Player;
class GameLoop {
private:
    World* m_world;
    Player* m_player;
    CommandParser m_parser;
    bool m_running;
public:
    GameLoop();
    ~GameLoop();
    GameLoop(const GameLoop&) = delete;
    GameLoop& operator=(const GameLoop&) = delete;
    void run();
    void showMenu() const;
    void handle(const ParsedCommand& command);
    void printLocation() const;
};
#endif // VILA_RUBIN_GAMELOOP_H