#include "Player.h"
#include "Location.h"


Player* Player::create(Location* start) {
    if (start == nullptr) {
        return nullptr; 
    }
    return new Player(start);
}

Player::Player(Location* start)
    : m_currentLocation(start) {
}

Location* Player::getCurrentLocation() const {
    return m_currentLocation;
}
bool Player::move(Direction dir) {
    Location* next = m_currentLocation->getExit(dir);
    if (next == nullptr) {
        return false; // východ ve směru neexistuje, hráč zůstává
    }
    m_currentLocation = next;
    return true;
}
