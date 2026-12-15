

#include "Location.h"
#include <iostream>
Location::Location(std::string name, std::string description) : m_name(name), m_description(description) {
    if (m_name.empty()) {
        m_name = "neznamy";
        std::cerr << "Chyba: Prazdny nazev lokace.\n";
    }
}
std::string Location::getName() const {
    return m_name;
}

std::string Location::getDescription() const {
    return m_description;
}

void Location::connect(Direction dir, Location* target) {
    if (target == nullptr) {
        std::cerr << "Chyba: Cilova lokace je nullptr.\n";
        return;
    }
    m_exits.at(static_cast<int>(dir)) = target;
}

Location* Location::getExit(Direction dir) const {
    return m_exits.at(static_cast<int>(dir));
}
