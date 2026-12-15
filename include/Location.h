
#ifndef VILA_RUBIN_LOCATION_H
#define VILA_RUBIN_LOCATION_H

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

    std::string getName() const;
    std::string getDescription() const;

    void connect(Direction dir, Location* target);
    Location* getExit(Direction dir) const;
};


#endif //VILLA_RUBIN_LOCATION_H
