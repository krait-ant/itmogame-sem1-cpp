#ifndef HAMMURABI_SRC_FLAVOR_H_
#define HAMMURABI_SRC_FLAVOR_H_

#include <string>
#include <vector>

#include "game_modules.h"
#include "game_types.h"

namespace hammurabi {

FlavorData CollectFlavor(const std::vector<IFlavorProvider*>& modules);

class TextFlavorAdapter {
 public:
    static std::vector<std::string> ToLines(const FlavorData& data);
};

}  // namespace hammurabi

#endif  // HAMMURABI_SRC_FLAVOR_H_
