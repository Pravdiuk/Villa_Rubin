
#ifndef VILLA_RUBIN_LOCATION_H
#define VILLA_RUBIN_LOCATION_H

#include <string>
#include <array>
#include "Direction.h"

class Location {
private:
    std::string m_name;
    std::string m_description;
    std::array<Location* , 4> m_exits{};

public:
    Location(std::string name, std::string description);

    std::string name() const;
    std::string description() const;

    void connect(Direction dir, Location* target);
    Location* exit(Direction dir) const;
};


#endif //VILLA_RUBIN_LOCATION_H
