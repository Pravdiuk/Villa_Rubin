//
// Created by dima on 07.12.2026.
//

#ifndef VILA_RUBIN_PLAYER_H
#define VILA_RUBIN_PLAYER_H

#include "Direction.h"

class Location;

class Player {
private:
    Location* m_currentLocation;
    Player(Location* start);
public:
    static Player* create(Location* start);
    ~Player() = default;

    Location* getCurrentLocation() const;
    bool move(Direction dir);
};

#endif // VILA_RUBIN_PLAYER_H
