#ifndef VILA\_RUBIN\_COMMAND\_PARSER\_H
#define VILA\_RUBIN\_COMMAND\_PARSER\_H

#include "Direction.h"

#include <string>

enum class CommandType {
    Move,
    Look,
    Help,
    Quit,
    Unknown
};

struct ParsedCommand {
    CommandType type = CommandType::Unknown;
    Direction direction = Direction::North;
};

class CommandParser {
    public:
    ParsedCommand parse(const std::string& line) const;
};

#endif // VILA_RUBIN_COMMAND_PARSER_H
