
#ifndef VILLA_RUBIN_LOCATION_H
#define VILLA_RUBIN_LOCATION_H

#include <string>
#include <map>
#include "Direction.h"

class Location {
private:
    std::string m_name;
    std::string m_description;
    std::map<Direction, Location*> m_exits;

public:
    Location(const std::string& name,
             const std::string& description);

    const std::string& name() const;
    const std::string& description() const;

    void setExit(Direction dir, Location* location);
    Location* exit(Direction dir) const;
};


#endif //VILLA_RUBIN_LOCATION_H
