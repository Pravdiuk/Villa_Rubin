

#include "Location.h"
Location::Location(const std::string& name,
                   const std::string& description)
    : m_name(name), m_description(description) {
}
const std::string& Location::name() const {
    return m_name;
}

const std::string& Location::description() const {
    return m_description;
}

void Location::setExit(Direction dir, Location* location) {
    m_exits[dir] = location;
}

Location* Location::exit(Direction dir) const {
    auto it = m_exits.find(dir);

    if (it != m_exits.end()) {
        return it->second;
    }

    return nullptr;
}
