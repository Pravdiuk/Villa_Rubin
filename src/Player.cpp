#include "Player.h"
#include "Location.h"
#include <iostream>

Player::Player(Location* start) {
    if (start == nullptr) {
        std::cerr << "Chyba: Hrac byl inicializovan bez startovni lokace (nullptr).\n";
        m_currentLocation = nullptr;
    } else {
        m_currentLocation = start;
    }
}

Location* Player::currentLocation() const {
    return m_currentLocation;
}

bool Player::move(Direction dir) {
    if (m_currentLocation == nullptr) {
        return false;
    }

    Location* nextLocation = m_currentLocation->exit(dir);
    if (nextLocation == nullptr) {
        return false;
    }

    m_currentLocation = nextLocation;
    return true;
}
