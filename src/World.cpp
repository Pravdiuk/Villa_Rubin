
#include "World.h"

World::World() : m_startIndex(-1) {

}

World::~World() {
    for (int i = 0; i < getLocationCount(); i++) {
        delete m_locations.at(i);
    }
}

void World::loadMap() {
    if (!m_locations.empty()) {
        return;
    }
    m_locations.reserve(3);
    Location* hall = new Location("Hala", "Vstupni hala vily.");
    m_locations.push_back(hall);

    Location* library = new Location("Knihovna", "Mistnost plna knih.");
    m_locations.push_back(library);

    Location* kitchen = new Location("Kuchyne", "Stara kuchyne.");
    m_locations.push_back(kitchen);

    hall->connect(Direction::North, library);
    library->connect(Direction::South, hall);
    hall->connect(Direction::East, kitchen);
    kitchen->connect(Direction::West, hall);
    m_startIndex = 0;
}


Location* World::getStartLocation() const {
    if (m_startIndex < 0 || m_startIndex >= getLocationCount()) {
        return nullptr;

    }
    return m_locations.at(m_startIndex);
}

Location* World::findLocation(const std::string& name) const {
    for (Location* location : m_locations) {
        if (location-> getName() == name) {
            return location;

        }
    }
    return nullptr;

}
int World::getLocationCount() const{
    return static_cast<int>(m_locations.size());
}
