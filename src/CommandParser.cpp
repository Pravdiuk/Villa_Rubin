#include "CommandParser.h"
#include <sstream>
namespace
{

    bool parseDirection(const std::string &word, Direction &outDirection)
    {
        if (word == "sever")
        {
            outDirection = Direction::North;
            return true;
        }
        if (word == "jih")
        {
            outDirection = Direction::South;
            return true;
        }
        if (word == "vychod")
        {
            outDirection = Direction::East;
            return true;
        }
        if (word == "zapad")
        {
            outDirection = Direction::West;
            return true;
        }
        return false;
    }
}

ParsedCommand CommandParser::parse(const std::string &line) const
{
    std::istringstream iss(line);
    std::string firstWord;
    iss >> firstWord;
    ParsedCommand result;
    if (firstWord == "jdi")
    {
        std::string dirWord;
        iss >> dirWord;
        Direction dir = Direction::North;
        if (parseDirection(dirWord, dir))
        {
            result.type = CommandType::Move;
            result.direction = dir;
        }
        return result;
    }
    if (firstWord == "rozhledni")
    {
        std::string secondWord;
        iss >> secondWord;
        if (secondWord == "se")
        {
            result.type = CommandType::Look;
        }
        return result;
    }
    if (firstWord == "napoveda")
    {
        result.type = CommandType::Help;
        return result;
    }
    if (firstWord == "konec")
    {
        result.type = CommandType::Quit;
        return result;
    }
    return result;
}
