

#ifndef VILLA_RUBIN_WORLD_H
#define VILLA_RUBIN_WORLD_H
#include "Location.h"
#include <string>
#include <vector>


class World {
private:
    std::vector<Location*> m_locations;
    int m_startIndex;
public:
    World();
    ~World();

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    void loadMap();
    Location* startLocation() const;
    Location* findLocation(const std::string& name) const;
    int locationCount() const;


};


#endif //VILLA_RUBIN_WORLD_H
